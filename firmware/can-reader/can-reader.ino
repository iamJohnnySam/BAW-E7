// BAW E7 CAN reader for an original ESP32 and a 3.3 V SN65HVD230 transceiver.
//
// Without the jumper (GPIO23 to GND) the CAN controller runs in listen-only mode: it can't send
// anything, not even the acknowledge bit. With the jumper, it can also send the reads in rules.h.
//
// It speaks enough ELM327 over USB (115200 baud) for the dashboard. Extra commands:
//   STATUS        mode, speed and error counters
//   LISTEN10      listen for 10 seconds (1-60), then list every address heard and which bytes changed
//   ATMA          print raw frames until a key is sent
//   SPEED500      bus speed: 500, 250 or 125 kbit/s
//
// Written for the Arduino ESP32 core 3.x, which has the driver/twai.h interface used here.
#include <Arduino.h>
#include "driver/twai.h"
#include "rules.h"

const gpio_num_t CAN_TX = GPIO_NUM_21, CAN_RX = GPIO_NUM_22;  // quiet at startup, unlike GPIO5
const int JUMPER = 23;                                        // to GND = requests allowed
const uint32_t REPLY_MS = 200, PENDING_MS = 5000, GAP_MS = 20;

bool running = false, canSend = false;
int kbps = 500;
uint32_t header = 0x7DF, flowHeader = 0, onlyId = 0, filterId = 0, filterMask = 0, lastSend = 0;
char line[64];
size_t lineLen = 0;

// One slot per 11-bit address, for LISTEN.
struct Heard { uint32_t count; uint8_t len, last[8], changed; };
Heard heard[2048];

void stopCan() {
  if (!running) return;
  twai_stop();
  twai_driver_uninstall();
  running = false;
}

bool startCan() {
  stopCan();
  canSend = digitalRead(JUMPER) == LOW;
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX, CAN_RX, TWAI_MODE_LISTEN_ONLY);
  if (canSend) g.mode = TWAI_MODE_NORMAL;
  g.rx_queue_len = 128;
  g.tx_queue_len = canSend ? 4 : 0;
  twai_timing_config_t t500 = TWAI_TIMING_CONFIG_500KBITS();
  twai_timing_config_t t250 = TWAI_TIMING_CONFIG_250KBITS();
  twai_timing_config_t t125 = TWAI_TIMING_CONFIG_125KBITS();
  twai_timing_config_t *t = kbps == 125 ? &t125 : kbps == 250 ? &t250 : &t500;
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install(&g, t, &f) != ESP_OK) return false;
  if (twai_start() != ESP_OK) { twai_driver_uninstall(); return false; }
  return running = true;
}

// Follows the jumper if it was moved, and recovers after the controller has shut itself off.
bool ensureCan() {
  twai_status_info_t s;
  bool healthy = running && twai_get_status_info(&s) == ESP_OK && s.state == TWAI_STATE_RUNNING;
  if (healthy && canSend == (digitalRead(JUMPER) == LOW)) return true;
  return startCan();
}

void resetSettings() {
  header = 0x7DF;
  flowHeader = onlyId = filterId = filterMask = 0;
}

void printFrame(const twai_message_t &m, int bytes) {
  Serial.printf(m.extd ? "%08lX" : "%03lX", (unsigned long)m.identifier);
  for (int i = 0; i < bytes; i++) Serial.printf(" %02X", m.data[i]);
  Serial.print("\r");
}

bool wanted(const twai_message_t &m) {
  if (m.extd || m.rtr || m.data_length_code == 0) return false;
  if (onlyId) return m.identifier == onlyId;
  if (filterMask) return (m.identifier & filterMask) == (filterId & filterMask);
  return m.identifier >= 0x700;
}

// Every frame this board sends goes through here. Single shot: it never repeats on its own.
bool sendFrame(uint32_t id, const uint8_t *data, size_t n) {
  if (!canSend || digitalRead(JUMPER) != LOW || !mayUseAddress(id) || n > 8) return false;
  twai_message_t m = {};
  m.identifier = id;
  m.data_length_code = 8;
  m.ss = 1;
  memcpy(m.data, data, n);
  for (int attempt = 0; attempt < 3; attempt++) {
    twai_status_info_t before, now;
    if (twai_get_status_info(&before) != ESP_OK) return false;
    if (twai_transmit(&m, pdMS_TO_TICKS(20)) != ESP_OK) return false;
    uint32_t start = millis();
    do { delay(1); if (twai_get_status_info(&now) != ESP_OK) return false; } while (now.msgs_to_tx && millis() - start < 25);
    if (now.msgs_to_tx) { twai_clear_transmit_queue(); return false; }
    if (now.tx_failed_count == before.tx_failed_count && now.arb_lost_count == before.arb_lost_count) return true;
  }
  return false;
}

void request(const uint8_t *data, size_t n) {
  if (!mayRequest(data, n)) { Serial.print("BLOCKED: not a permitted read\r"); return; }
  if (!ensureCan()) { Serial.print("CAN ERROR\r"); return; }
  if (!canSend) { Serial.print("LISTEN ONLY: fit the jumper to send requests\r"); return; }
  while (millis() - lastSend < GAP_MS) delay(1);

  twai_clear_receive_queue();
  uint8_t out[8] = {(uint8_t)n};
  memcpy(out + 1, data, n);
  bool sent = sendFrame(header, out, n + 1);
  lastSend = millis();
  if (!sent) { Serial.print("CAN ERROR\r"); return; }

  const bool oneModule = header != 0x7DF;
  int left = 0;            // bytes still to come of a long reply from the module we asked
  bool any = false;
  uint32_t deadline = millis() + REPLY_MS, limit = millis() + PENDING_MS + 2000;
  while ((int32_t)(deadline - millis()) > 0 && (int32_t)(limit - millis()) > 0) {
    twai_message_t m;
    if (twai_receive(&m, pdMS_TO_TICKS(5)) != ESP_OK || !wanted(m)) continue;
    const int kind = m.data[0] >> 4, size = m.data[0] & 15, dlc = m.data_length_code;
    any = true;
    // Only replies to our own request extend the wait. Other traffic must not keep it open.
    const uint8_t service = kind == 1 && dlc > 2 ? m.data[2] : dlc > 1 ? m.data[1] : 0;
    if (kind == 2 ? left > 0 : (service == data[0] + 0x40 || service == 0x7F)) deadline = millis() + REPLY_MS;

    if (kind == 0) {                                        // whole reply in one frame
      printFrame(m, min(dlc, size + 1));
      if (size >= 3 && dlc >= 4 && m.data[1] == 0x7F && m.data[2] == data[0] && m.data[3] == 0x78) deadline = millis() + PENDING_MS;  // "wait"
      else if (oneModule && size >= 1 && dlc >= 2 && (m.data[1] == data[0] + 0x40 || m.data[1] == 0x7F)) break;
    } else {
      printFrame(m, dlc);
      if (kind == 1 && dlc == 8) {                          // first part of a long reply: ask for the rest
        left = (size << 8 | m.data[1]) - 6;
        const uint8_t go[8] = {0x30, 0x00, 0x00};
        sendFrame(flowHeader ? flowHeader : m.identifier - 8, go, 8);
      } else if (kind == 2 && left > 0) {
        left -= dlc - 1;
        if (left <= 0 && oneModule) break;
      }
    }
  }
  if (!any) Serial.print("NO DATA\r");
}

void listenRaw() {
  if (!ensureCan()) { Serial.print("CAN ERROR\r"); return; }
  twai_clear_receive_queue();
  while (!Serial.available()) {
    twai_message_t m;
    if (twai_receive(&m, pdMS_TO_TICKS(10)) == ESP_OK && !m.rtr) printFrame(m, min((int)m.data_length_code, 8));
  }
  while (Serial.available()) Serial.read();
  Serial.print("STOPPED\r");
}

void listenSummary(uint32_t seconds) {
  if (!ensureCan()) { Serial.print("CAN ERROR\r"); return; }
  memset(heard, 0, sizeof heard);
  twai_clear_receive_queue();
  uint32_t total = 0, longIds = 0;
  const uint32_t start = millis();
  while (millis() - start < seconds * 1000) {
    twai_message_t m;
    if (twai_receive(&m, pdMS_TO_TICKS(10)) != ESP_OK) continue;
    total++;
    if (m.extd) { longIds++; continue; }
    if (m.rtr) continue;
    Heard &h = heard[m.identifier & 0x7FF];
    const uint8_t n = min((int)m.data_length_code, 8);
    if (h.count) for (int i = 0; i < n; i++) if (h.last[i] != m.data[i]) h.changed |= 1 << i;
    memcpy(h.last, m.data, n);
    h.len = n;
    h.count++;
  }
  twai_status_info_t s = {};
  twai_get_status_info(&s);
  Serial.printf("FRAMES %lu, 29-BIT %lu, MISSED %lu, BUS ERRORS %lu\r", (unsigned long)total, (unsigned long)longIds,
                (unsigned long)(s.rx_missed_count + s.rx_overrun_count), (unsigned long)s.bus_error_count);
  for (int id = 0; id < 2048; id++) {
    const Heard &h = heard[id];
    if (!h.count) continue;
    Serial.printf("%03X x%lu:", id, (unsigned long)h.count);
    for (int i = 0; i < h.len; i++) Serial.printf(" %02X%s", h.last[i], h.changed & (1 << i) ? "*" : "");  // * = this byte changed
    Serial.print("\r");
  }
}

void status() {
  const bool ok = ensureCan();
  twai_status_info_t s = {};
  if (ok) twai_get_status_info(&s);
  Serial.printf("MODE %s, %d KBIT/S, CAN %s\r", canSend ? "READ REQUESTS" : "LISTEN ONLY", kbps, ok ? "RUNNING" : "ERROR");
  Serial.printf("WAITING %lu, MISSED %lu, BUS ERRORS %lu, SEND FAILURES %lu\r", (unsigned long)s.msgs_to_rx,
                (unsigned long)(s.rx_missed_count + s.rx_overrun_count), (unsigned long)s.bus_error_count, (unsigned long)s.tx_failed_count);
}

// Reads exactly `digits` hex characters, and nothing after them.
bool hexValue(const char *s, int digits, uint32_t &out) {
  if ((int)strlen(s) != digits) return false;
  out = 0;
  for (; *s; s++) {
    if (!isxdigit((unsigned char)*s)) return false;
    out = out << 4 | (isdigit((unsigned char)*s) ? *s - '0' : *s - 'A' + 10);
  }
  return true;
}

bool startsWith(const char *s, const char *prefix) { return strncmp(s, prefix, strlen(prefix)) == 0; }

void handle(char *c) {
  uint32_t v;
  const char *done = "OK\r";
  if (!strcmp(c, "ATZ") || !strcmp(c, "ATI")) {
    if (c[2] == 'Z') resetSettings();
    Serial.print("ELM327 compatible, BAW E7 CAN reader\r");
  }
  else if (!strcmp(c, "ATD")) { resetSettings(); Serial.print(done); }
  else if (!strcmp(c, "ATDP")) Serial.printf("ISO 15765-4 (CAN 11/%d)\r", kbps);
  else if (!strcmp(c, "ATAR")) { onlyId = filterId = filterMask = 0; Serial.print(done); }
  else if (!strcmp(c, "ATMA")) listenRaw();
  else if (startsWith(c, "ATSH")) { if (hexValue(c + 4, 3, v) && mayUseAddress(v)) { header = v; Serial.print(done); } else Serial.print("?\r"); }
  else if (startsWith(c, "ATFCSH")) { if (hexValue(c + 6, 3, v) && mayUseAddress(v)) { flowHeader = v; Serial.print(done); } else Serial.print("?\r"); }
  else if (startsWith(c, "ATCRA")) { if (hexValue(c + 5, 3, v)) { onlyId = v; Serial.print(done); } else Serial.print("?\r"); }
  else if (startsWith(c, "ATCF")) { if (hexValue(c + 4, 3, v)) { filterId = v; Serial.print(done); } else Serial.print("?\r"); }
  else if (startsWith(c, "ATCM")) { if (hexValue(c + 4, 3, v)) { filterMask = v; Serial.print(done); } else Serial.print("?\r"); }
  // Accepted for compatibility: this board already works this way.
  else if (!strcmp(c, "ATE0") || !strcmp(c, "ATL0") || !strcmp(c, "ATS1") || !strcmp(c, "ATH1") || !strcmp(c, "ATSP0") ||
           !strcmp(c, "ATSP6") || !strcmp(c, "ATFCSD300000") || !strcmp(c, "ATFCSM1")) Serial.print(done);
  else if (!strcmp(c, "STATUS")) status();
  else if (startsWith(c, "LISTEN")) { const int s = atoi(c + 6); if (s >= 1 && s <= 60) listenSummary(s); else Serial.print("?\r"); }
  else if (startsWith(c, "SPEED")) {
    const int k = atoi(c + 5);
    if (k == 500 || k == 250 || k == 125) { kbps = k; Serial.print(startCan() ? done : "CAN ERROR\r"); } else Serial.print("?\r");
  }
  else {
    const size_t n = strlen(c);
    uint8_t data[7];
    if (n == 0 || n % 2 || n / 2 > sizeof data) { Serial.print("?\r"); return; }
    for (size_t i = 0; i < n; i += 2) {
      const char pair[3] = {c[i], c[i + 1], 0};
      if (!hexValue(pair, 2, v)) { Serial.print("?\r"); return; }
      data[i / 2] = v;
    }
    request(data, n / 2);
  }
}

void setup() {
  pinMode(JUMPER, INPUT_PULLUP);
  Serial.setTxBufferSize(4096);
  Serial.begin(115200);
  delay(50);
  startCan();
  Serial.print("\r\rELM327 compatible, BAW E7 CAN reader\r");
  status();
  Serial.print("\r>");
}

void loop() {
  while (Serial.available()) {
    const char ch = Serial.read();
    if (ch == '\r') {
      line[lineLen] = 0;
      if (lineLen) handle(line);
      lineLen = 0;
      Serial.print("\r>");
    } else if (ch > ' ' && ch < 127) {
      if (lineLen < sizeof line - 1) line[lineLen++] = toupper((unsigned char)ch);
    }
  }
}

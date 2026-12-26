## Why the OBD2 port reads zero: research and leads

Research done on 2026-12-25 after the [first OBD2 connection](field-notes.md), where all 17 listed mode 01 readings came back as raw zero. This file collects the likely reasons, what owners of similar cars have found, and a test plan. Everything here is **unverified on the E7** until someone measures it. Move confirmed results into [obd2-and-diagnostics.md](obd2-and-diagnostics.md) and [field-notes.md](field-notes.md).

---

### Short answer

The zeros are most likely **not** a fault in the dashboard, the recorder or the car. The module answering on `7E8` seems to carry a **placeholder ("stub") OBD-II service**: it lists standard readings but has no real signals behind them. The real data (pack voltage, SoC, cells, temperatures) almost certainly sits in two other places:

1. **Manufacturer UDS data identifiers** (service `0x22`) in each ECU, the VCU, BMS, MCU and OBC. You get them by asking each module directly, which the cheap clone could not do.
2. **Broadcast CAN frames on the car's internal buses**, which the OBD port does not seem to pass through.

Getting there needs a better adapter first, then working out which module is which, then finding the data identifiers.

---

### Evidence from our own capture

| Observation | What it points to |
|---|---|
| PID `42` (control module voltage) read **0 V** while the adapter measured **13.5 V** on pin 16 | A real implementation reports roughly the 12 V system voltage whatever the drive state. Zero here is the strongest sign of a placeholder. |
| `0100` (supported PIDs 01–20) came back **empty**, but the car still answers 01, 04, 05, 0C and 0D | The ELM327 datasheet says mode 01 PID 00 must be supported by all vehicles. An empty first block plus unlisted answers looks like a generic template, not a deliberate design. |
| The listed set includes fuel tank level (`2F`), engine coolant temperature (`67`), engine run time (`7F`), accelerator pedal D/E (`49`/`4A`), hybrid battery remaining life (`5B`), hybrid/EV system data (`9A`) and transmission actual gear (`A4`) | A template made for hybrids or engines. Several of these make no sense on a single-speed BEV. `AA` isn't in the public service 01 table at all. |
| Modes `03`, `07` and `0A` (standard fault codes) are **rejected** | Fault codes on this car live in UDS (`0x19`), not in emissions OBD. |
| UDS TesterPresent is answered from `77A`, `7B9` and `7E8` | There are real diagnostic servers on the bus. That's the way in. |
| An 8-second `ATMA` listen caught **nothing** | The port probably sits on a diagnostic-only bus behind a gateway (likely the VCU), so you can't just sniff it passively. The clone is unreliable, so confirm this with a better adapter. |

Why a carmaker would ship a stub: emissions OBD exists for emissions inspections, and a battery EV has no emissions. CSS Electronics notes that more and more EVs don't answer OBD2 requests at all, because OBD2 isn't strictly required for them. In China, the authorities get live EV data through the **GB/T 32960** telematics standard instead. The T-BOX sends pack electrical data, pack temperatures, motor data, extreme values (highest/lowest cell) and alarms to a government platform at least every 30 s. So BAW has no regulatory reason to fill in mode 01, and it does have to get all of that battery data to the T-BOX over the internal CAN.

### Other explanations, ranked

1. **Placeholder OBD service (most likely).** See the table above.
2. **The car wasn't READY.** The power state wasn't recorded. Some VCUs zero their outputs until the high-voltage contactors close. The PID 42 result argues against this as the whole story, but it costs nothing to rule out (Test 1 below).
3. **Adapter artefacts.** The clone ignored `ATSH` and `ATCRA` and mixed up multi-frame replies. It probably didn't cause the zeros, since single-frame zeros are hard to mis-parse, but it is what blocks every next step.
4. **Wrong bus at the port.** Some EVs put several CAN buses on the OBD socket. The Nissan Leaf has Car-CAN on pins 6/14, EV-CAN on 12/13 and AV-CAN on 3/11, and a normal reader only uses 6/14. If the E7's socket has extra pins fitted, the battery bus may be there (Test 2).

---

### What we know about the car's family (useful for searching)

- **The E7 appears in China as the "BAW L7H".** CarNewsChina lists an unreleased BAW L7H at exactly the E7's size: 3,475 × 1,585 × 1,575 mm, 2,240 mm wheelbase, 30 kW PMSM, 100 km/h, 165/60 R14 tyres, LFP cells from Henan Penghui.
- **The E6 matches the "BAW L2H",** which IT之家 describes as a rebadged BAW Yuanbao (元宝) with an **18.72 kWh** LFP pack and a 25 kW motor. That's the same pack energy as the E7, so the two very likely share a BMS and much of the electronics.
- The Yuanbao (北汽制造 元宝) was BAW's rival to the Wuling Hongguang Mini EV and the Chery QQ Ice Cream. Chinese owner forums for 元宝, 家宝 and L7H are the most likely place for someone to have already found the data identifiers.
- No public OBD or CAN decode for the Yuanbao, L2H or L7H turned up in this search, in English or Chinese. We may be first.

### What owners of similar cars report

- **Other Chinese EVs show the same pattern.** A Changan Deepal S07 owner reports Car Scanner showing battery power and consumption while SoC stays at 0 %. Owners of the Seres 3 and the BYD Dolphin Mini report that ABRP can't find an SoC reading over OBD, and an OBDLink CX on a Dolphin Surf connected fine but every custom PID returned NO DATA. Data appears only once someone maps the right manufacturer PIDs for that model.
- **Nissan Leaf, the best-documented case:** newer cars put a gateway between the OBD port and the raw CAN, don't answer standard OBD2, and give SoC through a UDS-style service (`0x21`). The reply is multi-frame, so the tester has to send flow-control frames. A Leaf owner only got data after setting up the ELM's `ATFCSH`/`ATFCSD`/`ATFCSM` flow-control commands.
- **MG ZS EV community:** they keep two separate spreadsheets. One covers diagnostic queries through the OBD port. The other covers internal CAN broadcasts, which need a breakout lead spliced into the internal buses. The E7 will probably need the same split.
- **Sniffing a professional scan tool** is a proven shortcut. Put a logger on the port while a pro tool reads live data, then replay its requests.

---

### Test plan

Read-only throughout. Car parked with the handbrake on, plug in and unplug only with the car OFF, and send requests slowly. **Never** send `0x2E` (write), `0x31` (routines), `0x11` (reset), `0x14` (clear faults), `0x27` (security access) or `0x2F` (actuator control).

#### Test 1: rule out the power state (free, uses the current recorder)

**Result, 2026-12-26:** done for driving. Everything stayed at zero for 48 minutes, including speed, motor speed and PID 42. Mode 01 is a placeholder, so go on to Test 3. Charging hasn't been tried.

Run `recorder/record-drive.ps1` in three states (it asks which one and saves it): (a) ON but not READY, (b) READY and parked, (c) charging. Then do a short drive. If PID 42 ever shows about 12–14 V, or 0D/0C move while driving, the service is real and only gated by the power state. If everything stays zero, treat it as a placeholder and stop spending time on mode 01.

#### Test 2: look at the OBD socket (free)

Photograph the socket face, or look with a torch. Standard diagnostic CAN uses pins 6 and 14, with 4/5 ground and 16 for +12 V. If **other pins have metal contacts** (for example 3/11, 1/9 or 12/13), there may be a second bus. Note which pins, then test them with a CAN tool set to listen-only.

#### Test 3: get a proper adapter

The v1.5 "V2.1" clone can't address modules one at a time. The Linux `can327` driver documentation notes that clones may claim any version and lack several functions. Options:

| Adapter | Why |
|---|---|
| **OBDLink MX+ / EX** (STN chip) | Applies `ATSH`/`ATCRA` properly, handles flow control and supports raw CAN monitoring. Works with Car Scanner. |
| **Vgate vLinker MC+/FS** | Cheaper, used widely by EV owners with Car Scanner and ABRP. |
| **MeatPi WiCAN Pro** (ESP32) | ELM327 mode for apps, plus slcan/SocketCAN for SavvyCAN and raw CAN monitoring, and native Home Assistant/MQTT publishing. That fits the plan to publish the car's data to Tower once the car reaches the home network. |
| **USB CAN adapter** (CANable, or a PEAK/Kvaser if one is to hand) + SavvyCAN or python-can | Best for UDS discovery and DID scanning from a laptop (Tests 5 and 6). |

Also try the **Car Scanner ELM OBD2** app. Its connection profiles cover many EVs, and a generic Chinese-EV or BAIC profile might return something.

#### Test 4: identify the three modules (needs a proper adapter)

The dashboard's *Read modules* button does this test, and refuses to run if the adapter ignores addresses. By hand:

Many carmakers set response ID = request ID + 8, so the likely request IDs are **`772` → `77A`**, **`7B1` → `7B9`** and **`7E0` → `7E8`**. This is unverified: if a request gets no answer, the pairing is different (see Test 5). For each pair, using an ELM327/STN terminal:

```
ATZ
ATE0
ATL0
ATS1
ATH1
ATSP6            ; ISO 15765-4 CAN, 11-bit, 500 kbit/s
ATSH7E0          ; send to this module only
ATCRA7E8         ; listen to its reply only
ATFCSH7E0        ; flow control for multi-frame replies
ATFCSD300000
ATFCSM1
3E00             ; TesterPresent: expect 7E8 02 7E 00
22F187           ; spare part number
22F18A           ; system supplier
22F197           ; system name (often "VCU", "BMS"...)
22F195           ; supplier software version
1902FF           ; read fault codes by status mask (read only)
ATZ              ; reset the adapter before switching modules
```

Repeat with `772`/`77A` and `7B1`/`7B9`. Leave out `22F190` (VIN) and `22F18C` (ECU serial number): both identify the car, so they must never go into this repository. A `1902FF` reply finally gives this car's real fault codes, which standard mode 03 can't read.

#### Test 5: find the modules that didn't answer (USB CAN adapter)

The BMS, MCU and OBC may not answer a functional TesterPresent, or may sit behind the gateway. Caring Caribou's `uds discovery` scans arbitration IDs for ECUs that answer UDS and prints the request/response pairs. Run it with a long delay between messages (`-d 0.05` or more).

#### Test 6: find the live-data DIDs (USB CAN adapter)

For each module found, Caring Caribou's `uds dump_dids` reads a range of data identifiers and prints their values. Scan in pieces (for example 0x0100–0x01FF, then 0x1000–0x1FFF, then 0xD000–0xDFFF, then 0xF000–0xF0FF) rather than the default 0x0000–0xFFFF in one go. **Exclude 0xF190 and 0xF18C** from anything saved or shared. Do the scan twice, at two clearly different states (SoC far apart, or parked against charging), then diff the two dumps. Bytes that move with SoC, pack voltage or the cluster's kW reading are the ones to decode. Use the sanity ranges in [obd2-and-diagnostics.md](obd2-and-diagnostics.md): pack voltage about 95–139 V, cells 2.5–3.65 V, 38 cells.

#### Test 7: sniff a professional tool (best return, if a tool can be borrowed)

If a garage has a Launch X431, Autel or similar with **BAW / 北汽制造** coverage, or Browns can be persuaded to connect BAW's own tool, put a Y-splitter on the OBD port and log the CAN traffic while the tool shows **battery live data**. The requests the tool sends are the BMS DIDs. Replay them read-only from our own adapter.

#### Test 8: tap the internal CAN (last resort, more invasive)

If the port is gatewayed, broadcast frames with SoC, pack voltage and current must still reach the **cluster** (it shows SoC and kW). They would also reach a **T-BOX** if one is fitted (for GB/T 32960 reporting), but on export cars that isn't confirmed: the owner fuse map lists a T-BOX on fuse E5, while the official manual never mentions a T-BOX, telematics or a connected app. A listen-only tap at the T-BOX or cluster connector (CAN-H/CAN-L, with the adapter set to silent mode so it never sends an ACK) would show them. Correlate frames with the cluster as in assumption 5 of [obd2-and-diagnostics.md](obd2-and-diagnostics.md). Only do this on 12 V low-voltage wiring, never near orange HV cables, and be aware that splicing wiring can affect the warranty.

---

### Open questions for the owner

- What power state was the car in during the first capture: READY, ON but not READY, or charging?
- Which OBD socket pins have contacts fitted?
- Is a better adapter (OBDLink, vLinker or WiCAN Pro) or a USB CAN adapter available?
- Is there a local garage with a pro scan tool that covers BAW, or a contact at Browns EV service?
- Is sending read-only UDS requests (`0x22`, `0x19`, `0x3E`) acceptable, given the "read only, no writes" rule in this repository?

---

### Sources

- Our own capture: [field-notes.md](field-notes.md), 2026-12-25
- [Wikipedia: OBD-II PIDs](https://en.wikipedia.org/wiki/OBD-II_PIDs), service 01 PID definitions
- [ELM327 datasheet (Elm Electronics)](https://www.elmelectronics.com/wp-content/uploads/2016/07/ELM327DSF.pdf), mode 01 PID 00
- [CSS Electronics: Nissan Leaf SoC via UDS](https://www.csselectronics.com/pages/nissan-leaf-can-bus-obd2-soc-state-of-charge), gateway, no OBD2, flow control, safety advice
- [Leaf OBD tutorial: three CAN buses on the OBD socket](https://leaf-obd.readthedocs.io/en/latest/tutorial/elm327.html)
- [My Nissan Leaf forum: ELM327 flow-control commands](https://mynissanleaf.com/threads/my-nissan-leaf-2021-obd2-elm327-bluetooth-adventure.35042)
- [MG ZS EV reverse-engineering spreadsheets](https://www.mgevs.com/threads/zs-ev-reverse-engineering-can-and-obd-spreadsheets.1998/)
- [CarNewsChina: BAW L7H](https://data.carnewschina.com/database/beijing-automobile-works-baw/l7h/2025/29562)
- [IT之家: BAW L2H (rebadged Yuanbao, 18.72 kWh)](https://www.ithome.com/0/832/937.htm)
- [CarNewsChina: BAW Yuanbao launch](https://carnewschina.com/2022/06/30/baw-yuanbao-electric-mini-car-launched-in-china-starts-at-5060-usd/)
- [GB/T 32960.3 draft (gov.cn)](https://www.gov.cn/xinwen/2016-05/26/5077043/files/10d6dcbcc8804df08774063d7dfaba0c.doc), telematics data categories and reporting period
- ABRP reports: [Deepal S07](https://abrp.featurebase.app/p/deepal-s07-13), [Seres 3](https://abrp.featurebase.app/p/request-for-developer-access-and-obd-pid-contribution-for-seres), [BYD Dolphin Mini](https://abrp.featurebase.app/p/byd-dolphin-mini-39-kwh), [BYD Dolphin Surf](https://abrp.featurebase.app/p/byd-dolphin-surf-2026-comfort-432-kwh-obdlink-cx-connects)
- [Linux can327 driver: ELM327 clone limitations](https://docs.kernel.org/6.12/networking/device_drivers/can/can327.html)
- [Caring Caribou UDS module](https://github.com/CaringCaribou/caringcaribou/blob/master/documentation/uds.md)
- [WiCAN firmware](https://github.com/meatpiHQ/wican-fw) and [WiCAN Pro](https://www.crowdsupply.com/meatpi-electronics/wican-pro)
- [CSS Electronics: sniffing a scan tool](https://gist.ly/youtube-summarizer/reverse-engineering-car-can-bus-with-css-electronics)
- [OBDCheck BLE guide: Car Scanner EV profiles](https://m.media-amazon.com/images/I/A1S3xDlSAnL.pdf)

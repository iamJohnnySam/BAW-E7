# CAN reader for the BAW E7

An ESP32 that can listen to the car's CAN network and read one module at a time, which cheap ELM327 clones can't do reliably.

> **Status: runs on an ESP32, not tried on a car yet.** On 2026-12-26 it was built, loaded and tested over USB without the CAN module: it starts in listen-only mode and refuses every forbidden request tried. Listening to a real network, the jumper and sending requests are all untested.

## Parts

| Part | Notes |
|---|---|
| ESP32 development board | The original ESP32, with a USB port |
| SN65HVD230 CAN module | The 3.3 V type. Not TJA1050 or MCP2551, which are 5 V parts |
| OBD2 16-pin plug with open wires | Check each wire with a multimeter. Don't trust the colours |

**Remove the 120 Ω resistor from the CAN module.** It is the small part marked **121** next to CANH and CANL. The car's network should already have its own. Leave the one marked 103.

## Wiring

Prefer pictures? Download and open [`wiring.html`](wiring.html) for a step-by-step guide.

| From | To |
|---|---|
| ESP32 3V3 | Module 3V3 |
| ESP32 GND | Module GND **and** OBD pin 5 |
| ESP32 GPIO21 | Module CTX |
| ESP32 GPIO22 | Module CRX |
| Module CANH | OBD pin 6 |
| Module CANL | OBD pin 14 |
| ESP32 GPIO23 | Nothing (listen only), or GND (allow read requests) |
| OBD pin 16 | **Nothing.** It is 12 V and always live. Insulate it, and every other unused wire, separately |

Power the ESP32 from the laptop's USB port. Plug in and unplug with the car **off**.

## Safety

- **Listen only by default.** Without the GPIO23 jumper, the CAN controller is in a mode that can't send anything.
- **Reads only.** With the jumper fitted it accepts live data, fault-code lists, "are you there?" and read-by-identifier requests. Writes, resets, clearing faults, security access and actuator tests are refused by the board itself. The rules are in [`can-reader/rules.h`](can-reader/rules.h).
- **No VIN or serial number.** The standard requests for them are refused. A raw recording could still contain them, so check it before sharing.
- **Only while parked.** Don't send requests while driving.

## Commands

Serial port at 115200 baud. It speaks enough ELM327 for the [dashboard](../dashboard/index.html), plus:

| Command | What it does |
|---|---|
| `STATUS` | Mode, speed and error counters |
| `LISTEN10` | Listens for 10 seconds (1 to 60), then lists every address heard. `*` marks bytes that changed |
| `ATMA` | Prints raw frames until you send a key. On a busy network some will be missed |
| `SPEED500` | Sets the bus speed: 500, 250 or 125 kbit/s |

It can't measure the 12 V voltage.

## Building

Open `can-reader/can-reader.ino` with the Arduino ESP32 core, version **3.x** (built with 3.3.13), and choose *ESP32 Dev Module*.

If loading fails with "Failed to connect", the board doesn't enter programming mode by itself: hold **BOOT**, press and release **EN**, and keep holding BOOT for a few seconds. If it connects and then breaks off, use 115200 baud.

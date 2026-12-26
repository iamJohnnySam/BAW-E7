# CAN reader for the BAW E7

An ESP32 that can listen to the car's CAN network and read one module at a time, which cheap ELM327 clones can't do reliably.

> **Status: not built or tested yet.** The code has never been compiled or connected to a car. The rules for what it may send have been tested on a computer. Don't use it on a car until this note is gone.

## Parts

| Part | Notes |
|---|---|
| ESP32 development board | The original ESP32, with a USB port |
| SN65HVD230 CAN module | The 3.3 V type. Not TJA1050 or MCP2551, which are 5 V parts |
| OBD2 16-pin plug with open wires | Check each wire with a multimeter. Don't trust the colours |

**Remove the 120 Ω resistor from the CAN module.** It is the small part marked **121** next to CANH and CANL. The car's network should already have its own. Leave the one marked 103.

## Wiring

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

Open `can-reader/can-reader.ino` with the Arduino ESP32 core, version **3.x**, and choose *ESP32 Dev Module*.

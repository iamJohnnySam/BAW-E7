## OBD2 & Diagnostics

What we know so far that matters when plugging a reader into the E7. Facts from the official manual or the owner fuse map are marked as such; everything marked **unverified** is a working assumption to confirm with a real adapter, then move to [field-notes.md](field-notes.md).

### The port

- **Location:** under the driver-side dashboard (the right side on Sri Lankan RHD cars). *(manual)*
- **Power:** fuse **B6 · 10 A**, shared with the reading light. Adapter dead and the reading light out as well? Check B6 first. *(owner fuse map)*
- **What BAW uses it for:** the dealer reads the VIN and the fault codes with BAW's own diagnostic tool. *(manual)*

### What the port answers

Measured on one E7 on 2026-12-25 with a cheap Bluetooth ELM327 clone (reports v1.5). The car's power state was not recorded. Details in [field-notes.md](field-notes.md).

- **Protocol:** ISO 15765-4 CAN, 11-bit, 500 kbit/s. *(measured)*
- **Standard OBD-II (mode 01):** one module answers, from `7E8`. It lists 17 PIDs (21, 2F, 30, 31, 41, 42, 46, 49, 4A, 4D, 4E, 5B, 67, 7F, 9A, A4, AA), but every one returned **raw zero**. It also answers 01, 04, 05, 0C (motor speed) and 0D (vehicle speed) without listing them, and 1C. **All of them stayed at zero through a 48-minute drive on 2026-12-26**, speed included, so treat mode 01 on this car as a placeholder. PID 42 (module voltage) reads 0 V while the adapter measures 13.5 V.
- **Standard fault codes (modes 03, 07, 0A):** rejected as "service not supported". A generic code reader will not read this car's faults.
- **UDS:** supported. Modules answer TesterPresent (`3E 00`) from `77A`, `7B9` and `7E8`. Which module is which, and their request IDs, are **unverified**. If the common "response = request + 8" rule holds, the request IDs are `772`, `7B1` and `7E0`.

**Why everything reads zero:** the `7E8` module appears to carry only a placeholder OBD-II service. Speed reading zero on a moving car, and PID 42 reading 0 V while pin 16 measured 13.5 V, are the evidence. The real data is probably in manufacturer UDS identifiers (`0x22`) and on internal CAN. Evidence, similar cars and a step-by-step test plan are in [obd2-zeros-research.md](obd2-zeros-research.md).

The [live dashboard](../dashboard/index.html) reads all of this from a browser. The [drive recorder](../recorder/record-drive.ps1) logs it to a file.

### Modules on the bus

These names come from the fuse map, so each one has its own supply and probably its own CAN node:

| Module | What it does |
|---|---|
| VCU | Vehicle control unit: drive modes, the speed cap, power limiting |
| BMS | Battery management for the 38-cell LFP pack |
| MCU | Motor controller (inverter) |
| 3-in-1 unit | On-board charger + DC/DC + power distribution (OBC, DC/DC, PDU) |
| BCM | Body control: locks, lights, alarm |
| ABS / EBD | Brakes |
| EPS | Electric power steering |
| T-BOX | Telematics box |
| Cluster / IVI | 5-inch cluster and 9-inch head unit ("dual screen") |

The cluster shows its own **ERRxxx** codes (listed in [cluster-warning-lights-and-fault-codes.md](cluster-warning-lights-and-fault-codes.md)). **ERR103** is a CAN bus failure, so a misbehaving adapter on the bus could, in principle, raise it. **(unverified)**

### Sanity ranges for decoding live data

When a PID or CAN frame is decoded, its values should land inside these ranges. If they don't, the scaling is wrong.

| Signal | Expected range | Basis |
|---|---|---|
| Pack voltage | ~95–139 V, 121.6 V nominal | 38 cells × 2.5–3.65 V LFP *(derived from the manual's 38 × 3.2 V)*. The OBC output range of 65–144 V agrees |
| Cell voltage | 2.5–3.65 V, ~3.2–3.35 V for most of the SoC range | LFP chemistry. Service limit: cells **≤ 10 mV apart** *(manual)* |
| Pack capacity | 154 Ah, 18.72 kWh | *(manual)* |
| SoC | 0–100 %. Power reduced below ~10 %, A/C blocked below 20 %, no regen above 95 % | *(manual)* |
| Motor speed | 0–7,600 rpm | *(manual)* |
| Motor power | −regen … +30 kW peak, 15 kW rated | *(manual)*. The cluster shows instant kW, + for drive and − for regen |
| Motor temperature | over-temperature warning at **150 °C** | *(manual)* |
| 12 V system | 14.0 ± 0.3 V while READY or charging (DC/DC), 12.6–13.8 V healthy at rest, < 12 V needs service | *(manual + owner guide)* |
| Charging power | ≤ 3.3 kW AC, ≤ 15 A input | *(manual)* |
| Vehicle speed | 0–100 km/h. ECO caps at ~80 km/h indicated | *(manual)* |

### Assumptions to test first (all unverified)

1. Do the standard mode 01 PIDs ever return anything but zero while **charging**? They don't while parked or driving.
2. Which request ID reaches each module on its own? This needs an adapter that really applies `ATSH` and `ATCRA`.
3. Is the bus at the port **raw CAN** (passive sniffing works) or behind a **gateway** that only answers diagnostic requests? An 8-second listen (`ATMA`) with the clone captured nothing, but that adapter is not reliable enough to settle it.
4. Which ECUs answer **UDS (0x22 ReadDataByIdentifier)**, and on which request/response IDs?
5. Can the cluster's SoC and kW readings be matched to frames by watching them change together, for example while charging or while regen-braking?

### Practical cautions

- **Restart a clone after using filters.** On the clone tested, `ATAR` did not clear `ATCF`, `ATCM` or `ATCRA`, and later readings dropped out until `ATZ`.
- **Check that the adapter really applies headers.** The clone tested replied `OK` to `ATSH` and `ATCRA` but ignored both: the same modules answered whatever address was set, and multi-frame replies from different modules came back mixed together. Use an adapter with full ELM327 or STN support for per-module reads.
- The 12 V battery is only charged while the car is **READY or charging**, and only above ~20 % SoC. An adapter left plugged in with the car off can flatten it, and a flat 12 V battery means the car won't unlock or go READY. Unplug the adapter, or use one with auto-sleep.
- Plug in or unplug only with the car **OFF**.
- Read only. Never send writes, resets or actuator tests to the VCU, BMS or MCU, and never clear BMS faults: that can affect the warranty and safety.

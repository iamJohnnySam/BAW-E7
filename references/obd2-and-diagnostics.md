## OBD2 & Diagnostics

What we know so far that matters when plugging a reader into the E7. Facts from the official manual or the owner fuse map are marked as such; everything marked **unverified** is a working assumption to confirm with a real adapter, then move to [field-notes.md](field-notes.md).

### The port

- **Location:** under the driver-side dashboard (the right side on Sri Lankan RHD cars). *(manual)*
- **Power:** fuse **B6 · 10 A**, shared with the reading light. Adapter dead and the reading light out as well? Check B6 first. *(owner fuse map)*
- **What BAW uses it for:** the dealer reads the VIN and the fault codes with BAW's own diagnostic tool. *(manual)*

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

1. Does the port answer standard **SAE J1979 (OBD-II mode 01)** at all? Many Chinese city EVs expose only a few generic PIDs, or none. Try a generic ELM327 scan before anything clever.
2. Which **protocol and bit-rate**? Expect ISO 15765-4 CAN, 11-bit, 500 kbit/s, but confirm it.
3. Is the bus at the port **raw CAN** (passive sniffing works) or behind a **gateway** that only answers diagnostic requests?
4. Which ECUs answer **UDS (0x22 ReadDataByIdentifier)**, and on which request/response IDs?
5. Can the cluster's SoC and kW readings be matched to frames by watching them change together, for example while charging or while regen-braking?

### Practical cautions

- The 12 V battery is only charged while the car is **READY or charging**, and only above ~20 % SoC. An adapter left plugged in with the car off can flatten it, and a flat 12 V battery means the car won't unlock or go READY. Unplug the adapter, or use one with auto-sleep.
- Plug in or unplug only with the car **OFF**.
- Read only. Never send writes, resets or actuator tests to the VCU, BMS or MCU, and never clear BMS faults: that can affect the warranty and safety.

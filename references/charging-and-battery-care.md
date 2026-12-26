## Charging Guide

- **3.3 kW AC** — Charger in car
- **16 A, earthed** — Home socket
- **≈ 6 h** — Full charge
- **0–35 °C** — Best temp.
- **20–80 %** — Daily sweet spot
- **100 % every 2 weeks** — Calibrate

**Measured at home (owner field notes, 2026-12-26):** the car draws a flat ≈ 3.6 kW at the wall until about 99.5 %, then tapers to zero in 2–4 minutes. Charge time is close to linear: ≈ 17 minutes per wall kWh. See [field-notes.md](field-notes.md).

### Charging from a home socket (portable charger)

1. Park, switch off, apply the parking brake.
2. Take out the charging cable and check the cable, plug and control box for damage.
3. Open the charging flap (pull the raised edge — right rear quarter).
4. Slide the switch to the right to open the socket's protective cover.
5. Press the connector's release button, remove its cap and push it into the car until it **clicks**.
6. Plug into a dedicated, earthed **16 A** socket. The control box lights sequence, then the cluster shows the charging screen.
7. **To stop:** unplug from the wall first, then press the release button and pull the connector from the car. Close the socket cover and the flap.

#### Portable charger control-box lights

| State | Lights |
|---|---|
| Power-on self-test | Blue → green → blue → red flash in sequence (1 s) |
| Waiting for car | Blue steady |
| Plugged in correctly | Blue flashing |
| Charging | Green breathing |
| Complete | Green steady |
| Fault | Red — count the flashes ↓ |

| Red light | Fault |
|---|---|
| 1 flash, 3 s pause | Power-on self-test failure |
| 2 flashes | CP (control-pilot) communication abnormal |
| 3 flashes | Over/under-voltage protection |
| 4 flashes | Over-current |
| 5 flashes | Leakage (earth fault) protection |
| 6 flashes | Control box over-temperature |
| Red steady | No earth / ungrounded socket |

### Public AC charging stations

1. Park, parking brake on, power off.
2. Open the flap and slide the socket cover open.
3. Insert the station's gun fully, start/pay via the station's app or screen and confirm the car shows charging.
4. When done, stop the session, remove the gun, close covers and hang the gun back.

The standard E7 has **no DC fast-charge inlet** (that's the E7 Pro). Owner-listed Sri Lankan charging apps: ChargeNet+, EVFY Lanka, Charge Up, GreenEV, PlugShare, Recharge.lk, eMotion, EVO (Dimo), Volt Charge — links in Contacts & Resources. Owners also list a Type 1 → Type 2 adapter ([Daraz](https://s.daraz.lk/s.ZeCm8)) for some public chargers.

### Safety rules

- Wipe water/dirt away from the flap before opening; never charge with water or corrosion in the socket or on the connector.
- Socket and wiring must handle **≥ 16 A** (2.5 mm²) and be properly earthed. **No extension leads, adapters or multi-plugs.**
- Don't touch metal pins, don't handle with wet hands, don't charge during lightning; don't leave the cable coiled/tensioned or inside the car.
- Stop if the cable or plug gets hot, or you smell burning. Unplug by the handle, never by the cable.
- People with pacemakers/defibrillators shouldn't sit in the car while it charges.
- Charge in a ventilated spot, away from fuel and flames.

### Home wall charger (7 kW wall-box installs)

The car only draws 3.3 kW, but owners install 7 kW wall boxes for future-proofing. Browns' installation diagram and the owners' guide agree:

| Item | Value |
|---|---|
| Circuit | Dedicated circuit straight from the main DB — nothing else on it |
| Breaker | 32 A or 40 A double-pole MCB |
| Leakage | 30 mA RCCB/RCBO |
| Surge | SPD at the DB |
| Cable | 6 mm² copper, L + N + E, in conduit/trunking |
| Earth | Dedicated earth, resistance < 10 Ω (add rods if needed) |

Browns can arrange installation (Gimhana, Browns charging-unit installation 071 223 3577); independent installers are listed in contacts-and-resources.md. Guides: [Browns installation diagram](https://www.brownsev.com/pdfs/installation-sheet.pdf) · [Home 7 kW charger installation guide (Harshana)](https://docs.google.com/document/d/1U69vQmvR4jupxZxlBBhyHwEZvxR2VUoH6fYGu5bs2Nw/edit).

### Battery care

- Shallow, frequent charging is best — don't run it flat, and avoid driving below 10 %.
- When new: run down to ~20 %, then slow-charge to 100 %. After that, **slow-charge to 100 % at least once every two weeks** to calibrate the SoC/range.
- Heat: park in shade; don't leave the car above 45 °C for more than 24 h; avoid charging in the midday heat (Sri Lanka: charge evenings/early morning).
- Hard acceleration and sustained high speed shorten battery life and range.
- Range naturally drops as the pack ages; ask Browns to check if it drops suddenly.
- After a bottoming strike, crash or flooding — or insulation/over-temperature warnings — get the pack inspected.

#### Parking / storage

| Item | Value |
|---|---|
| Up to 7 days | Leave at > 20 % |
| 8 days – 3 months | Leave at 50–60 %; ideally disconnect the 12 V negative terminal |
| Over 3 months | Charge to 100 %, drive/discharge to 50–60 %, disconnect 12 V negative; repeat every 3 months |
| After long storage | Displayed SoC can be wrong — fully charge before driving |


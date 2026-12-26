---
name: baw-e7
description: Owner's knowledge base for the BAW E7 (Bagel E7) city EV as sold and serviced by Browns EV in Sri Lanka. Covers specs, warning lights and ERR fault codes, charging and battery care, maintenance schedule, fuses and the 12 V battery, warranty, safety and towing, OBD2 diagnostics, and service, shop and charging-app contacts. Use whenever someone asks about a BAW E7, E6 or E7 Pro, a "Bagel" EV, Browns EV servicing, or is reading data from one of these cars.
---

# BAW E7

The BAW E7 is a 5-door, 4-seat, rear-wheel-drive city EV built by Beijing Automobile Works (Weiqiao Smart Auto). Browns EV (Browns Group) sells and services it in Sri Lanka. One manual covers the E6 and the E7. This skill is filtered to the **standard E7**: the **E7 Pro** adds DC fast charging, and the **E6** is smaller with a 25 kW motor.

## Key facts

| | |
|---|---|
| Battery | 18.72 kWh LFP, 38 cells, 121.6 V nominal, 154 Ah |
| Motor | 30 kW peak / 15 kW rated PMSM, 130 N·m (manual; Browns quotes 100), rear-wheel drive, air-cooled |
| Range / top speed | 220 km CLTC · 100 km/h in SPORT, ~80 km/h in ECO (the default) |
| Charging | **AC only**, 3.3 kW on-board charger, ~6 h full charge, dedicated earthed 16 A socket |
| Battery habits | Keep 20–80 % day to day, slow-charge to 100 % every 2 weeks to calibrate, never run below 10 % |
| Tyres | 165/60 R14, **230 kPa / 33 psi cold**, front and rear |
| 12 V battery | 36 Ah lead-acid under the hood. Charged only while READY or charging. A flat one means no unlock and no READY |
| Service | 3 mo / 2,500 km → 6 mo / 5,000 km → 12 mo / 10,000 km, then every 12 mo / 10,000 km. HV check every 6 months |
| Warranty (Browns) | 3 yr / 60,000 km vehicle · 10 yr / 120,000 km battery, motor and controller · ≤ 30 % capacity loss |
| Emergency | Browns hotline 011 771 6111 · LOLC 24/7 roadside 011 500 8080 · Fire (Sri Lanka) **110** |

## Where to look

Read only the file the question needs:

| Question about… | File |
|---|---|
| What the car is, variants, colours, official documents | [references/overview.md](references/overview.md) |
| Any number: dimensions, fluids, bulbs, motor, battery, alignment, VIN location | [references/specifications.md](references/specifications.md) |
| A light on the dash, an **ERRxxx** code, cluster settings, TPMS | [references/cluster-warning-lights-and-fault-codes.md](references/cluster-warning-lights-and-fault-codes.md) |
| Keys and key battery, locks, windows, lights, wipers, seats, child seats, A/C, infotainment, Android Auto | [references/controls-keys-and-infotainment.md](references/controls-keys-and-infotainment.md) |
| Starting, gears, ECO/SPORT, regen, hill-start, break-in, airbags | [references/driving.md](references/driving.md) |
| Charging at home or in public, charger fault lights, wall-box install, battery care, storage | [references/charging-and-battery-care.md](references/charging-and-battery-care.md) |
| Service schedule, owner checks, tyre pressures hot and cold, cleaning | [references/maintenance.md](references/maintenance.md) |
| Fuse box map, 12 V battery, jump start, headlight bulbs | [references/fuses-12v-battery-and-bulbs.md](references/fuses-12v-battery-and-bulbs.md) |
| Warranty cover and exclusions | [references/warranty.md](references/warranty.md) |
| Breakdown, towing, collision, flooding, fire, HV safety | [references/safety-and-emergency.md](references/safety-and-emergency.md) |
| Phone numbers, service centres, LOLC bodyshop, insurance claims, shops, charging apps, owner guides, videos | [references/contacts-and-resources.md](references/contacts-and-resources.md) |
| OBD2 port, ECUs on the bus, sanity ranges for live data, what is still unknown | [references/obd2-and-diagnostics.md](references/obd2-and-diagnostics.md) |
| Why standard OBD2 readings are all zero, similar cars, adapters, UDS test plan | [references/obd2-zeros-research.md](references/obd2-zeros-research.md) |
| Viewing live data from the car in a browser (ELM327, read only) | [dashboard/index.html](dashboard/index.html) |
| Recording all readings during a drive (Windows, read only) | [recorder/record-drive.ps1](recorder/record-drive.ps1) |
| Building an ESP32 CAN reader for the car (in progress, not tried on a car yet) | [firmware/README.md](firmware/README.md) |
| Real-world measurements from owners (consumption, charge times, findings) | [references/field-notes.md](references/field-notes.md) |

## How to answer

- **Safety first.** HV parts and every orange cable are off-limits. After a crash, a flood or a fire, the answer is "get out, call for help, tell them it's an EV", not a repair procedure.
- **Name your source.** Manual figures, Browns figures and owner-community tips can disagree (warranty km, motor torque, the fire number). Say which one you are quoting. Community contacts and prices change: tell people to check them.
- **Know the variant.** Check whether the person has an E6, an E7 or an E7 Pro before giving charging or performance figures.
- **Warranty.** Steer people to an authorised Browns centre for anything under warranty, and away from DIY on HV, the BMS or the motor.

## Growing this skill

New knowledge goes into the matching reference file. Real-world measurements and OBD2 findings go in `references/field-notes.md`, with the date and the method. Once an OBD2 assumption is confirmed, move it from "Assumptions to test" into the main tables of `obd2-and-diagnostics.md`. **Never add an owner's personal data:** no plates, VINs, home locations, device IDs or keys, or personal costs.

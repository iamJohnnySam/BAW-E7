## Field Notes

Real-world findings from living with an E7: measured, not copied from the manual. Newest first. Each entry needs a date, what was observed, and how it was measured. When a note contradicts the manual, keep both and say which one you trust.

Keep entries anonymous: no registration plates, VINs, locations or personal costs.

---

### 2026-12-26 · Drive test: the standard OBD2 readings stay at zero

A 48-minute recording with `recorder/record-drive.ps1` and the same ELM327 clone, on a real drive:

- **Nothing changed.** All 17 listed mode 01 readings, plus 01, 04, 05, 0C, 0D and 1C, returned zero every time: about 625 samples each. That includes vehicle speed (0D) and motor speed (0C).
- No connection errors, and 46 two-second listens (`ATMA`) heard no broadcast traffic.
- Adapter voltage held at 13.3–13.5 V throughout.
- The recording was mislabelled "on, not READY". The driver confirmed the car was being driven, and was still on the road when the recording ended.
- A second attempt gave no car data: the recorder connected before the car was on and never asked again. That is fixed. It did show the 12 V side: 12.1–12.5 V before the car was on, 13.4–13.5 V after.

### 2026-12-26 · Home charging profile: flat power, very short taper

Two months of home charging (19 sessions, Oct–Dec 2026) logged by the smart breaker's energy counter (DP 1, 0.01 kWh), one reading a minute, power taken from the counter's rise:

- **The car draws a flat 3.5–3.65 kW at the wall** (mean ≈ 3.57 kW) from the first minute almost to the last, whatever the starting charge. That is the 3.3 kW on-board charger at its limit plus its losses.
- **The taper is only 2–4 minutes** and carries ≈ 0.1 kWh: full power, then two or three minutes at roughly half and a quarter, then zero. There is no long slow-down phase as the pack fills, unlike larger EVs. The battery takes full power until roughly 99.5 % and then stops.
- So **charge time is almost exactly linear in energy:** about 17 minutes per wall kWh. The largest session (16.5 kWh at the wall, about 4 h 37 min) roughly matches the manual's "≈ 6 h full charge" scaled from 0 %.
- A natural finish can be told from a manual stop by those last few minutes: a taper of two minutes or more means the car ended the charge; a step from full power to zero means the plug or breaker was switched off.
- Read every 10 s through one held connection, the breaker turned out to refresh its energy counter only every ~60–80 s (in ~0.07 kWh chunks at 3.6 kW), and to push its power reading (DP 6) as soon as power changes (3,593 W → 143 W → 0 W within a minute at one stop). So: energy from the counter, instantaneous power from DP 6 — but only while a connection is held, because a short poll catches DP 6 now and then and it then looks stale (≈ 3.6 kW for minutes after charging stopped).
- Usable capacity is still unknown (the manual gives only the 18.72 kWh pack). Reading the dashboard % at the start of a few full charges will pin down wall kWh per 1 %.

### 2026-12-25 · First OBD2 connection

Bluetooth ELM327 clone (sold as "V2.1", reports v1.5), read-only requests from a PC:

- The car answers on ISO 15765-4 CAN, 11-bit, 500 kbit/s.
- Adapter voltage (`ATRV`) read 13.5 V. The car's power state was not recorded.
- All 17 standard live-data PIDs the car lists returned raw zero while parked, as did five it answers without listing (01, 04, 05, 0C, 0D). Standard fault-code requests were rejected.
- Modules replied to UDS from `77A`, `7B9` and `7E8`, but the clone ignored the address and filter settings, so none could be read on its own.
- No pack voltage, cell, temperature or SoC data yet.

### 2026-08 · Metering home charging with a smart breaker

A Tuya DIN-rail energy breaker (category `dlq`, model `KB-A1T-A`) on the charger's dedicated circuit works well as a charging meter:

- Its cumulative energy counter (DP 1, kWh × 0.01) gives the kWh delivered per session.
- Live voltage, current and power are packed in DP 6 (8 bytes: V × 0.1, mA, W). The breaker only *pushes* that DP, now and then, and never includes it in a status reply. So "live" charging power is the last pushed value, not a real-time reading.
- At 3.3 kW the E7 draws about 14–15 A, so choose a breaker rated for at least the 16 A circuit, continuous.

### 2026-07 · Registration

The registered colour name for White is **"Baoguang White"**.

---

### Wanted: help fill these in

- Real energy use in kWh/100 km in city traffic, with A/C on and off (from the wall meter and the odometer)
- Actual time from 20 % to 100 % on a 16 A home socket (≈ 17 min per wall kWh, see 2026-12-26; the % → kWh link still needs dashboard readings)
- Real range at 100 % in mixed Sri Lankan city driving
- How much SoC regen returns going down a long hill
- More OBD2 results: see [obd2-and-diagnostics.md](obd2-and-diagnostics.md) › *Assumptions to test first*

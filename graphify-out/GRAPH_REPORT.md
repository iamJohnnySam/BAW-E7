# Graph Report - .  (2026-12-31)

## Corpus Check
- Corpus is ~25,506 words - fits in a single context window. You may not need a graph.

## Summary
- 184 nodes · 317 edges · 9 communities (8 shown, 1 thin omitted)
- Extraction: 79% EXTRACTED · 21% INFERRED · 0% AMBIGUOUS · INFERRED: 65 edges (avg confidence: 0.84)
- Token cost: 204,604 input · 0 output

## Community Hubs (Navigation)
- [[_COMMUNITY_Skill Entry & Topic Guides|Skill Entry & Topic Guides]]
- [[_COMMUNITY_OBD2 Research & Modules|OBD2 Research & Modules]]
- [[_COMMUNITY_Vehicle Overview & Safety|Vehicle Overview & Safety]]
- [[_COMMUNITY_Drive Recorder Script|Drive Recorder Script]]
- [[_COMMUNITY_Driving & Maintenance|Driving & Maintenance]]
- [[_COMMUNITY_Specs & 12 V System|Specs & 12 V System]]
- [[_COMMUNITY_ESP32 CAN Reader|ESP32 CAN Reader]]
- [[_COMMUNITY_csv() export|csv() export]]

## God Nodes (most connected - your core abstractions)
1. `obd2-and-diagnostics.md` - 21 edges
2. `Why the OBD2 port reads zero: research and leads` - 18 edges
3. `baw-e7 SKILL.md entry point` - 13 edges
4. `field-notes.md` - 13 edges
5. `Contacts and resources` - 12 edges
6. `Starting & Driving` - 11 edges
7. `ESP32 CAN reader for the BAW E7` - 10 edges
8. `Charging and battery care` - 10 edges
9. `Quick Reference & Key Specifications` - 10 edges
10. `Controls, keys and infotainment` - 9 edges

## Surprising Connections (you probably didn't know these)
- `Get-Data()` --semantically_similar_to--> `parseFrames()`  [INFERRED] [semantically similar]
  recorder/record-drive.ps1 → dashboard/index.html
- `Save-Summary()` --semantically_similar_to--> `verdict() real-vs-placeholder readings`  [INFERRED] [semantically similar]
  recorder/record-drive.ps1 → dashboard/index.html
- `Contribution rule: cite source, stay anonymous` --semantically_similar_to--> `Never add owner personal data`  [INFERRED] [semantically similar]
  README.md → SKILL.md
- `BAW E7 key facts (18.72 kWh LFP, 30 kW PMSM, 3.3 kW AC)` --semantically_similar_to--> `Battery habits: 20-80 %, 100 % every 2 weeks, avoid < 10 %`  [INFERRED] [semantically similar]
  SKILL.md → references/charging-and-battery-care.md
- `twelveVolt()` --conceptually_related_to--> `12 V auxiliary battery (36 Ah lead-acid)`  [INFERRED]
  dashboard/index.html → SKILL.md

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Read-only, no-VIN safety guard across OBD tools** — dashboard_index_allowed, firmware_readme_can_reader_rules_h, recorder_record_drive, skill_no_personal_data_rule [INFERRED 0.85]
- **OBD2 data toolchain (dashboard, recorder, ESP32 CAN reader)** — dashboard_index, recorder_record_drive, firmware_readme, readme_roadmap_beyond_standard_pids [INFERRED 0.85]
- **Things that drain or depend on the 12 V battery** — skill_twelve_volt_battery, references_cluster_warning_lights_and_fault_codes_dcdc_fault, references_controls_keys_and_infotainment_lights_stalk, references_controls_keys_and_infotainment_air_conditioning, references_controls_keys_and_infotainment_locking [INFERRED 0.85]
- **OBD2 zero-reading investigation** — references_field_notes_first_obd2_connection, references_field_notes_drive_test_obd2_zeros, references_obd2_and_diagnostics_mode01_zero_pids, references_obd2_zeros_research_stub_obd_service, references_obd2_zeros_research_pid42_evidence, references_obd2_zeros_research_gb_t_32960, references_obd2_zeros_research_test_plan [INFERRED 0.85]
- **12 V supply: DC/DC, auxiliary battery, OBD drain risk** — references_fuses_12v_battery_and_bulbs_12v_auxiliary_battery, references_fuses_12v_battery_and_bulbs_dc_dc_converter, references_specifications_dc_dc_spec, references_obd2_and_diagnostics_practical_cautions, references_fuses_12v_battery_and_bulbs_jump_start, references_warranty_12v_battery_warranty [INFERRED 0.85]
- **ECU modules reachable over CAN/UDS** — references_obd2_and_diagnostics_vcu, references_obd2_and_diagnostics_bms, references_obd2_and_diagnostics_mcu, references_obd2_and_diagnostics_three_in_one_unit, references_obd2_and_diagnostics_t_box, references_obd2_and_diagnostics_uds_modules [INFERRED 0.75]

## Communities (9 total, 1 thin omitted)

### Community 0 - "Skill Entry & Topic Guides"
Cohesion: 0.08
Nodes (38): BAW E7 live data dashboard (index.html), BAW E7 owner AI skill (README), BAW Resource Hub (owners' community), Browns EV, Live dashboard (ELM327, browser), BAW E6/E7 Instruction Manual and Warranty & Maintenance Manual, Charging and battery care, Battery habits: 20-80 %, 100 % every 2 weeks, avoid < 10 % (+30 more)

### Community 1 - "OBD2 Research & Modules"
Cohesion: 0.11
Nodes (38): field-notes.md, Drive recorder (recorder/record-drive.ps1), Drive test 2026-12-26: OBD2 readings stay at zero, Bluetooth ELM327 clone (V2.1, reports v1.5), First OBD2 connection 2026-12-25, Home charging profile: flat 3.57 kW, 2-4 min taper, Tuya smart breaker (KB-A1T-A) charging meter, Wanted field measurements (kWh/100 km, range, regen) (+30 more)

### Community 2 - "Vehicle Overview & Safety"
Cohesion: 0.10
Nodes (28): Collision / HV fault power-off, Registered colour "Baoguang White", EV cleaning rules (no jet-wash front/battery), MCU motor controller, BAW L2H / Yuanbao (E6 equivalent), BAW L7H (Chinese E7 equivalent), BAW E7 Overview, BAW E7 city EV (+20 more)

### Community 3 - "Drive Recorder Script"
Cohesion: 0.09
Nodes (19): faultCode(), identify(), moduleFaults(), MODULES request/reply addresses (772/77A, 7B1/7B9, 7E0/7E8), parseFrames(), PIDS decoder table, readModules(), render() (+11 more)

### Community 4 - "Driving & Maintenance"
Cohesion: 0.14
Nodes (20): Starting & Driving, Driver & passenger airbags, Break-in period (first 1,000 km), Gears & drive modes (ECO / SPORT), EPS thermal protection, Hill-start assist (~5 s), Parking brake procedure, Pedestrian alert sound (< 20 km/h) (+12 more)

### Community 5 - "Specs & 12 V System"
Cohesion: 0.16
Nodes (17): Power modes ACC / ON / READY / OFF, Fuses & 12 V System, 12 V 36 Ah auxiliary lead-acid battery, DC/DC converter charging 12 V (READY/charging, SoC > 20%), Fuse B6 10 A (OBD, reading light), Fuse/relay box under passenger-side dashboard, H4 headlight bulb replacement, Jump start procedure (+9 more)

### Community 6 - "ESP32 CAN Reader"
Cohesion: 0.23
Nodes (12): ALLOWED command whitelist regex, DemoTransport (simulated data), SerialTransport (Web Serial), ESP32 CAN reader for the BAW E7, can-reader/rules.h, ELM327 subset + STATUS/LISTEN/ATMA/SPEED commands, Listen-only by default, GPIO23 jumper allows reads, OBD2 pins 5 GND, 6 CANH, 14 CANL, 16 always-live 12 V (+4 more)

## Ambiguous Edges - Review These
- `faultCode()` → `ERRxxx fault codes (ERR101-602)`  [AMBIGUOUS]
  references/cluster-warning-lights-and-fault-codes.md · relation: conceptually_related_to

## Knowledge Gaps
- **21 isolated node(s):** `Live dashboard (ELM327, browser)`, `Drive recorder (Windows)`, `MODULES request/reply addresses (772/77A, 7B1/7B9, 7E0/7E8)`, `PIDS decoder table`, `DemoTransport (simulated data)` (+16 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **1 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **What is the exact relationship between `faultCode()` and `ERRxxx fault codes (ERR101-602)`?**
  _Edge tagged AMBIGUOUS (relation: conceptually_related_to) - confidence is low._
- **Why does `obd2-and-diagnostics.md` connect `OBD2 Research & Modules` to `Skill Entry & Topic Guides`, `Vehicle Overview & Safety`, `Drive Recorder Script`, `Driving & Maintenance`, `Specs & 12 V System`?**
  _High betweenness centrality (0.340) - this node is a cross-community bridge._
- **Why does `baw-e7 SKILL.md entry point` connect `Skill Entry & Topic Guides` to `OBD2 Research & Modules`, `Drive Recorder Script`, `ESP32 CAN Reader`?**
  _High betweenness centrality (0.331) - this node is a cross-community bridge._
- **Why does `Contacts and resources` connect `Skill Entry & Topic Guides` to `Vehicle Overview & Safety`?**
  _High betweenness centrality (0.149) - this node is a cross-community bridge._
- **What connects `Live dashboard (ELM327, browser)`, `Drive recorder (Windows)`, `Contribution rule: cite source, stay anonymous` to the rest of the system?**
  _23 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Skill Entry & Topic Guides` be split into smaller, more focused modules?**
  _Cohesion score 0.07965860597439545 - nodes in this community are weakly interconnected._
- **Should `OBD2 Research & Modules` be split into smaller, more focused modules?**
  _Cohesion score 0.10953058321479374 - nodes in this community are weakly interconnected._
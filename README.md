# BAW E7: an AI skill for owners

An owner's knowledge base for the **BAW E7 (Bagel E7)** city EV, written as an [Agent Skill](https://docs.claude.com/en/docs/agents-and-tools/agent-skills/overview) so Claude, or any assistant that reads skills, can answer questions about the car properly. The answers come from the official manual, Browns EV's published figures and the Sri Lankan owners' community.

Ask it things like:

- *"ERR201 is showing on the cluster. What does it mean?"*
- *"What tyre pressure should I use, and why does it read 37 psi after a drive?"*
- *"How do I fit a 7 kW wall charger, and will the car charge any faster?"*
- *"The remote won't unlock the car. What now?"*
- *"The car got flooded. What should I do?"*

## Install

**Claude Code:** clone the repo straight into your skills folder:

```bash
git clone https://github.com/iamJohnnySam/BAW-E7 ~/.claude/skills/baw-e7
```

Update later with `git -C ~/.claude/skills/baw-e7 pull`.

**Claude.ai / Claude desktop:** download the repo as a ZIP (Code → Download ZIP) and upload it under *Settings → Capabilities → Skills*.

**Any other assistant:** `SKILL.md` is the entry point and links to everything in `references/`. Plain Markdown throughout.

## What's inside

| File | Covers |
|---|---|
| `SKILL.md` | Key facts and an index of the reference files |
| `references/overview.md` | Variants, colours, official documents |
| `references/specifications.md` | Quick reference plus the full spec sheet |
| `references/cluster-warning-lights-and-fault-codes.md` | Every warning light and the ERRxxx code list |
| `references/controls-keys-and-infotainment.md` | Layout, keys, locks, lights, A/C, head unit, Android Auto |
| `references/driving.md` | Start-up, drive modes, regen, break-in, airbags |
| `references/charging-and-battery-care.md` | Charging, charger fault lights, wall-box install, battery care |
| `references/maintenance.md` | Service schedule, owner checks, tyres, cleaning |
| `references/fuses-12v-battery-and-bulbs.md` | Fuse map, 12 V battery, jump start, bulbs |
| `references/warranty.md` | Cover and exclusions |
| `references/safety-and-emergency.md` | Breakdown, towing, collision, flood, fire |
| `references/contacts-and-resources.md` | Browns and LOLC contacts, shops, charging apps, owner guides, videos |
| `references/obd2-and-diagnostics.md` | OBD2 port, ECUs, sanity ranges, open questions |
| `references/obd2-zeros-research.md` | Why the standard readings are zero, and how to get to the real data |
| `references/field-notes.md` | Real-world measurements and findings |
| `dashboard/index.html` | Live dashboard for an ELM327 adapter |
| `recorder/` | Drive recorder for Windows: logs every reading to a file |
| `firmware/` | ESP32 CAN reader, in progress: wiring and code, not tried on a car yet |

## Live dashboard

[`dashboard/index.html`](dashboard/index.html) shows what the car's OBD2 port gives out. It is one page with nothing to install, and readings stay on your computer.

1. Plug an ELM327 adapter in with the car off, then switch the car on. Stay parked.
2. Pair the adapter in your computer's Bluetooth settings. The PIN is usually 1234 or 0000.
3. Download the page, open it in **Chrome or Edge on a computer**, choose *Connect to adapter* and pick its serial port.

No car nearby? *Try with simulated data* shows how it works. *Save CSV* exports the readings.

Set **The car is** to match what the car is doing, because the readings may depend on it. The page says whether the readings look real or like placeholders. With an adapter that can address one module at a time (such as an OBDLink MX+ or EX), *Read modules* asks each module for its name, part number, software version and fault codes. That part has only been tested with simulated replies.

**What to expect:** on the one E7 tested so far, only the 12 V voltage is a real value. The car lists 17 standard readings but sent zero for all of them, even during a 48-minute drive, and pack voltage, cells and temperatures aren't readable yet. The page picks up any reading that starts sending real values. It only reads: it can't clear faults or change settings, and it never asks for the VIN.

If your car or adapter shows more, please open an issue. Say which readings appeared and whether the car was READY, charging or off.

## Drive recorder

To see what changes on the road, copy the [`recorder`](recorder) folder to a Windows laptop and run `Start recording.cmd` while parked. It finds the paired adapter, saves every reply with a timestamp to a `recordings` folder next to it, and reconnects if Bluetooth drops. It asks what the car is doing (on, READY, driving or charging) and saves that with every row. Press Q when parked again and it writes a summary with a verdict on whether the readings are real.

Only one program can use the adapter, so close the dashboard first. Keep the laptop lid open and secured, and don't touch it while driving.

## Roadmap

The next step is getting past the standard readings to the car's own data: battery voltage, cell balance, temperatures and real energy use. Whatever we learn goes into `obd2-and-diagnostics.md` and `field-notes.md`.

## Contributing

Corrections and additions are very welcome. Open an issue or send a pull request. Please:

- give the source (the manual's page or chapter, a Browns notice, or "measured on my car, and how")
- keep it anonymous: no number plates, VINs, home locations or personal costs
- put measurements in `references/field-notes.md` with the date

## Credits and disclaimer

The core content is summarised from the official **BAW E6/E7 Instruction Manual and Warranty & Maintenance Manual**, published by [Browns EV](https://www.brownsev.com/baw/e7-ev/). Owner tips, guides and contacts come from the Sri Lankan BAW owners' community and its *BAW Resource Hub*. Thank you to everyone who shared them.

This is an unofficial community project, not affiliated with BAW, Browns EV or LOLC. Phone numbers, prices and shop details change, so check them before you rely on them. For anything involving high voltage, the warranty or safety, the official manual and an authorised service centre have the final word.

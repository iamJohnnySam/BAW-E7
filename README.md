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
| `references/field-notes.md` | Real-world measurements and findings |

## Roadmap

The next step is reading live data from the car over an **OBD2 adapter**: battery voltage, cell balance, temperatures and real energy use. Whatever we learn goes into `obd2-and-diagnostics.md` and `field-notes.md`.

## Contributing

Corrections and additions are very welcome. Open an issue or send a pull request. Please:

- give the source (the manual's page or chapter, a Browns notice, or "measured on my car, and how")
- keep it anonymous: no number plates, VINs, home locations or personal costs
- put measurements in `references/field-notes.md` with the date

## Credits and disclaimer

The core content is summarised from the official **BAW E6/E7 Instruction Manual and Warranty & Maintenance Manual**, published by [Browns EV](https://www.brownsev.com/baw/e7-ev/). Owner tips, guides and contacts come from the Sri Lankan BAW owners' community and its *BAW Resource Hub*. Thank you to everyone who shared them.

This is an unofficial community project, not affiliated with BAW, Browns EV or LOLC. Phone numbers, prices and shop details change, so check them before you rely on them. For anything involving high voltage, the warranty or safety, the official manual and an authorised service centre have the final word.

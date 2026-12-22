# AETHER Prototype 1

An original PlayStation 2 open-world bio-action game project led by **Xian Nan Lian**.

## Unified campaign direction

AETHER now targets one unified 30-mission saga: the first movement follows the outbreak, the signal mystery, hidden research, and survivor crisis; the second escalates into a personal manhunt, faction warfare, coordinated biological evolution, and a city-wide final conflict. The story, cast, factions, dialogue, environments, and assets are original.

- **5 acts × 6 missions = 30 main missions**
- Main campaign duration target: **35–45 hours**
- Optional exploration and activities target: **15–25 additional hours**
- Broad completion target: **50–70 hours**
- These are design targets, not measured or currently playable durations.

See [docs/CAMPAIGN_BLUEPRINT.md](docs/CAMPAIGN_BLUEPRINT.md) for the complete mission list, story premise, factions, traversal pillars, world structure, optional activities, and implementation boundaries.

## Current playable-code status

The repository contains a PS2 GS arena prototype with player movement, sprint, Bio-Dash, target lock, Apex toggle, basic attacks, enemy archetypes, escalating waves, combo tracking, and a five-step campaign milestone scaffold based on kill thresholds and world-space objectives.

**Important:** the current executable is not yet a complete open-world game. The full 30 mission scripts, streamed city districts, sustained flight, wall-running, mission-specific encounters, NPC rescue, branching dialogue, cutscenes, complete boss AI, save/load, and finished upgrade progression remain development targets.

## Controls currently represented in source

- D-pad: move Xian in the test block.
- R1: sprint.
- L2: Bio-Dash.
- R2: lock/unlock the nearest active enemy.
- L1: toggle Apex form.
- Triangle: tendril shock attack.
- Circle: absorb a weakened nearby enemy.
- Cross: close bio-blade strike.

## Rendering and validation limits

The current renderer is a software-projected PlayStation 2 GS scene, not a production 3D open-world engine. Xian's mesh is an early low-poly procedural model. Automated GitHub Actions builds install the PS2 toolchain, compile the EE sources, verify the MIPS ELF, and upload the artifact. Build success confirms compilation and packaging only; it does not prove gameplay balance, visual correctness, performance, or operation on PCSX2/physical PS2 hardware.

## Build

Use the repository's GitHub Actions workflow **AETHER PS2 Auto Build** to compile and verify the ELF artifact.

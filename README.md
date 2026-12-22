# AETHER Prototype 1

An original PlayStation 2 action game project led by **Xian Nan Lian**.

## Direction
- Third-person action with an explorable urban environment.
- Biological abilities, body transformations, traversal, combat, and enemy encounters.
- Cinematic atmosphere adapted to real PlayStation 2 limits.
- Original story, characters, world, code, models, textures, and audio created for AETHER.

## Current milestone
**Milestone 1 — EE runtime + 3D world data foundation**

The PS2 EE executable now initializes the original city-block data: eight building volumes, Xian Nan Lian's player transform, and a third-person camera rig. This is engine-side scene data only; geometry is not yet rendered and player input is not yet connected. The project is not yet a playable game.

## Build
GitHub Actions installs the PS2 toolchain, compiles the EE sources, verifies the MIPS ELF, and uploads `aether.elf`.

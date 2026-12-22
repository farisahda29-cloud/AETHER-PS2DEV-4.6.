# AETHER Prototype 1

An original PlayStation 2 action game project led by **Xian Nan Lian**.

## Direction
- Third-person action with an explorable urban environment.
- Biological abilities, body transformations, traversal, combat, and enemy encounters.
- Cinematic atmosphere adapted to real PlayStation 2 limits.
- Original story, characters, world, code, models, textures, and audio created for AETHER.

## Current milestone
**Milestone 2 — First PS2 GS scene compiles**

The EE executable now contains a first 640x448 GS-rendered urban scene: a night skyline, eight building silhouettes, road and lane markings, a temporary Xian Nan Lian silhouette, and a minimal HUD mark. The scene code compiles into a verified MIPS ELF through GitHub Actions.

The current scene is still a fixed 2D primitive composition. Player input, camera movement, 3D geometry, animation, collision, combat, and missions are not implemented yet. The ELF has not yet been verified in PCSX2 or on physical PS2 hardware, so this milestone confirms compilation—not a playable game.

## Build
GitHub Actions installs the PS2 toolchain, compiles the EE sources, verifies the MIPS ELF, and uploads `aether.elf` as the `aether-ps2-elf` artifact.

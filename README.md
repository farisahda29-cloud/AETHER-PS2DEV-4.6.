# AETHER Prototype 1

An original PlayStation 2 action game project led by **Xian Nan Lian**.

## Direction
- Third-person action with an explorable urban environment.
- Biological abilities, body transformations, traversal, combat, and enemy encounters.
- Cinematic atmosphere adapted to real PlayStation 2 limits.
- Original story, characters, world, code, models, textures, and audio created for AETHER.

## Current milestone
**Milestone 4 — Prototype movement and combat-state foundation**

The PS2 EE build initializes the DualShock/digital controller and reads the D-pad, Cross, and R1 buttons. D-pad input moves Xian's temporary scene silhouette and updates the world/camera target. R1 enables a faster movement state. Cross triggers a short prototype attack effect and consumes a small amount of the biomass meter. The GS scene displays health and biomass bars.

The current character is still a 2D placeholder drawn with GS primitives. The attack is only a visual/state prototype: there are no enemies, hit detection, damage, 3D models, skeletal animation, real perspective camera, or missions yet. The ELF is compile-verified, but has not yet been tested in PCSX2 or on physical PS2 hardware.

## Controls implemented in code
- D-pad: move Xian in the test world.
- R1: sprint.
- Cross: short attack animation/effect and biomass cost.

## Build
GitHub Actions installs the PS2 toolchain, compiles the EE sources, verifies the MIPS ELF, and uploads the aether.elf artifact.

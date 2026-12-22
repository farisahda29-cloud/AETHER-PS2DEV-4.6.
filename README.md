# AETHER Prototype 1

An original PlayStation 2 action game project led by **Xian Nan Lian**.

## Direction
- Third-person action with an explorable urban environment.
- Biological abilities, body transformations, traversal, combat, and enemy encounters.
- Cinematic atmosphere adapted to real PlayStation 2 limits.
- Original story, characters, world, code, models, textures, and audio created for AETHER.

## Current milestone
**Milestone 3 — Controller-driven movement implementation**

The EE executable contains a first 640x448 GS urban scene and now includes PS2 controller initialization and digital-pad input handling. The D-pad updates Xian's world position and moves the temporary on-screen silhouette horizontally. The world state also updates the follow-camera target.

This is an early input/rendering implementation, not yet a complete 3D game. The camera is not yet rendered as a true perspective camera; 3D geometry, animation, collision, biological powers, combat, missions, and PCSX2/physical-console validation remain future work.

## Controls (current prototype code)
- D-pad left/right: move Xian across the test scene.
- D-pad up/down: update depth in world state (the temporary 2D silhouette does not yet show perspective movement).

## Build
GitHub Actions installs the PS2 toolchain, compiles the EE sources, verifies the MIPS ELF, and uploads aether.elf as the aether-ps2-elf artifact.

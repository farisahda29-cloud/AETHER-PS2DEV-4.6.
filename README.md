# AETHER Prototype 1

An original PlayStation 2 action game project led by **Xian Nan Lian**.

## Direction
- Third-person open-world action.
- Biological abilities, body transformations, traversal, combat, and enemy encounters.
- Cinematic atmosphere adapted to real PlayStation 2 limits.
- Original story, characters, world, code, models, textures, and audio created for AETHER.

The project aims for the broad gameplay feel of a 2000s open-world action game, while developing its own narrative and creative identity.

## Current milestone
**Milestone 0 — EE runtime boot foundation**

The initial source prints the project identity and keeps the PS2 EE thread alive. This is only a build foundation; it is not yet the playable game and does not yet render a scene.

## Build
The GitHub Actions workflow installs the PS2 toolchain and invokes make. The expected output is aether.elf when the SDK environment and Makefile integration are available.
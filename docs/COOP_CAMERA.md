# AETHER Co-op Camera Policy

## Player-facing modes
- **AUTO**: one shared camera while players are together; switch to vertical split-screen when their horizontal world-space distance reaches 18 units; merge only after they return within 13 units.
- **SHARED**: never split. The eventual shared-camera rig must zoom out only to a safe field-of-view limit and show an out-of-range marker when one player cannot fit.
- **SPLIT**: two independent views at all times.

## Implemented code
`src/coop_camera.h` and `src/coop_camera.c` provide the mode state, mode setter, and hysteresis-based layout decision. Host regression tests cover split/merge thresholds and forced modes. The PS2 build includes this portable policy module.

## Not yet implemented
This is not yet a playable two-player camera feature. The current game still has one player state, one controller port opened, and one full-screen renderer. Before exposing these options in the settings UI, the project must add a second controller/player state, two camera transforms, viewport/scissor setup and independent HUD regions. AUTO decisions must then drive the GS viewport renderer. Split-screen needs hardware profiling on NTSC and PAL; no frame-rate guarantee is made.

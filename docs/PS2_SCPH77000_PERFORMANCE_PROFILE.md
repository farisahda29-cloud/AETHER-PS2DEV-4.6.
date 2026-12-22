# AETHER PS2 performance and compatibility profile

This profile defines development targets for unmodified retail PlayStation 2 Fat and Slim consoles. SCPH-77000 is one reference test unit, not the only supported target. Compatibility remains provisional until physical-console testing across revisions.

## Rendering baseline

- NTSC development target: 60 frames per second, synchronized to the console's approximately 59.94 Hz cadence.
- PAL development target: 50 frames per second, synchronized to the console's 50 Hz cadence.
- Current logical canvas: 640×448, 16-bit color (GS_PSM_16).
- Keep internal resolution fixed until profiling on real hardware justifies a change.
- The GS has 4 MiB of local memory shared by frame/depth buffers, textures, and other GS resources. Treat this as a strict budget.
- A 16-bit color buffer uses half the nominal storage of a 32-bit color buffer; actual VRAM allocation is page-aligned.
- TV upscaling can improve display compatibility or apparent sharpness, but it does not add rendered detail or GPU performance.

## Current video implementation

- src/video.c/.h centralizes region detection, standard output initialization, and the simulation step.
- The game asks PS2SDK graph_get_region() for the console's ROM region and normalizes the result to NTSC or PAL.
- It initializes through graph_initialize(), using the SDK's standard interlaced output path.
- Simulation step is 1/60 second for NTSC and 1/50 second for PAL; rendering waits for vertical sync.
- Software cannot identify whether the physical lead is composite, S-Video, RGB SCART, component, or an HDMI converter, and it cannot query every television's accepted timings.
- Progressive 480p/576p and VGA are not selected automatically. They require an explicit user choice and a tested fallback before they should be exposed.
- One ELF supports automatic NTSC/PAL region selection; this does not mean universal cable detection or 120 Hz output.
- The logical canvas remains 640×448 for both profiles. PAL safe-area/aspect-ratio tuning and a user-facing video menu remain unfinished.

## PS2 memory and runtime budget

1. Keep the active combat population bounded; spawn reinforcements in waves instead of rendering every enemy at once.
2. Use distance-based detail: full character geometry nearby, simplified silhouettes at medium range, and no per-window/per-prop detail at long range.
3. Limit transparent bio-effects and overlapping particles.
4. Use baked/static lighting and vertex colors for most buildings. Reserve expensive effects for Xian, bosses, and story moments.
5. Cull buildings, windows, props, and enemies outside the camera view before submitting GS primitives.
6. Keep DMA/GIF packet sizes bounded and verify packet capacity whenever scene complexity grows.
7. Stream the city by district; do not keep the entire open world resident in GS memory.
8. Profile NTSC and PAL separately.

## Acceptance tests

- CI build must compile and verify a non-empty MIPS ELF.
- Test boot and controller input on SCPH-77000 hardware, not only an emulator.
- Measure frame time in quiet traversal, maximum intended combat, wall-running, glide, and heavy bio-effects.
- Accept 60 FPS NTSC / 50 FPS PAL only after sustained real-hardware measurements.
- Check GS memory allocation, GIF packet overflow, color banding, screen safe areas, and video compatibility across actual cable/TV combinations.
- If the frame budget is missed, reduce distant geometry, active enemy count, transparent effects, and draw submissions before sacrificing input responsiveness.

## Current limitations

The current scene is a compact test arena with a small procedural city block and placeholder character/enemy geometry. There is no streamed open world, complete collision system, full mission scripting, vehicle physics, property interiors, finished UI, or save/load. CI success is not a substitute for emulator or physical-console testing. The 60/50 FPS goals have not yet been benchmarked on hardware.

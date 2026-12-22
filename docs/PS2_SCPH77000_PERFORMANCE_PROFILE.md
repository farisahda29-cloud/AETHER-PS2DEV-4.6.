# AETHER PS2 performance profile — SCPH-77000

This profile targets an unmodified PlayStation 2 Slim SCPH-77000. The console has the same core PS2 performance envelope as other retail PS2 models; the Slim revision is not a faster GPU/CPU tier.

## Rendering baseline

- Primary target: 60 FPS on NTSC (approximately 59.94 Hz), as a design goal, not a measured guarantee. PAL target: 50 FPS to match its standard refresh cadence.
- Current scene buffer: 640×448, 16-bit color (GS_PSM_16).
- Keep the internal render resolution fixed initially; only raise it after profiling on real hardware.
- Use 16-bit framebuffer color to reduce the nominal color-buffer footprint from 1,146,880 bytes at 32-bit to 573,440 bytes at 16-bit, before GS page alignment.
- The GS has 4 MiB of local memory shared by frame/depth buffers, textures, and other GS resources. Treat this as a strict budget.
- TV upscaling may improve display compatibility/sharpness, but does not add rendered detail or GPU performance.

## Runtime budgets and quality scaling

1. Keep the active combat population small and bounded; spawn reinforcements in waves instead of rendering every enemy at once.
2. Use distance-based detail: full character geometry nearby, simplified silhouettes at medium range, and no per-window/per-prop detail at long range.
3. Limit transparent bio-effects and overlapping particles; reduce effect density when multiple enemies are active.
4. Use baked/static lighting and vertex colors for most buildings. Reserve expensive dynamic effects for Xian, bosses, and story moments.
5. Cull buildings, windows, props, and enemies outside the camera view before submitting GS primitives.
6. Keep DMA/GIF packet sizes bounded and verify packet capacity whenever scene complexity grows.
7. Stream the city by district; do not keep the entire open world resident in GS memory.
8. Profile NTSC and PAL video modes separately. Do not assume one VSync interval equals 1/60 second on every console/video mode.

## Acceptance tests

- Build and verify the ELF in CI.
- Test on SCPH-77000 hardware, not only an emulator.
- Measure frame time in quiet city traversal, combat with the maximum intended enemy count, wall-running, glide, and heavy bio-effects.
- Treat 60 FPS (NTSC) / 50 FPS (PAL) as accepted only after sustained real-hardware measurements. If the target is missed, reduce distant geometry, active enemy count, transparent effects, and draw submissions before sacrificing input responsiveness.
- Check for GS memory over-allocation, GIF packet overflow, visible color banding, and video-mode compatibility.

## Current limitations

The current repository scene is still a compact prototype renderer with a small procedural city block and placeholder character/enemy geometry. The profile is a performance baseline, not proof that a complete open world or 30 FPS build has been achieved.


## 60 FPS performance policy

- Prioritize a stable frame budget of about 16.7 ms per NTSC frame.
- A 60 FPS target is substantially more demanding than 30 FPS; the current software-projected prototype is not yet proven to sustain it.
- The main loop currently advances simulation with a fixed 1/60-second step and waits for vertical sync. This must be made video-mode-aware before PAL timing can be considered correct.
- Do not use frame-rate claims from CI builds as evidence of console performance. CI verifies compilation and ELF structure only.
- The 60 FPS goal applies first to a controlled test scene. Full open-world streaming, dense combat, and maximum bio-effects must each pass separate hardware profiling.


## Universal video compatibility profile

- Detect the console region with PS2SDK `graph_get_region()`; use the returned NTSC or PAL region rather than assuming the user's country or cable type.
- Boot through the SDK's standard interlaced output path for broad composite/component/RGB display compatibility. The game cannot reliably identify the physical cable or query every television's supported timings.
- Explicitly apply the detected region with `graph_set_mode(GRAPH_MODE_INTERLACED, region, GRAPH_MODE_FIELD, GRAPH_ENABLE)`, configure the logical 640×448 screen, and bind the framebuffer.
- Use a 1/60 s simulation step for NTSC and 1/50 s for PAL so gameplay timing follows the selected video cadence. This is a region-based fixed-step baseline; a later timer/accumulator implementation is still preferable for robust frame pacing.
- Progressive modes (480p/576p) must be optional user-selected modes with a safe interlaced fallback. Do not automatically force progressive because composite displays and some converters/TVs will not accept it. PS2SDK exposes 480p and 576p mode constants, but actual support depends on the output path, display, and system software/BIOS.
- A universal PS2 build does not mean universal 120 Hz output. Standard NTSC/PAL output remains tied to the console's video timing; 120 FPS can only be an internal/rendering experiment and cannot be promised as 120 distinct displayed frames per second.
- The current renderer still uses a fixed 640×448 logical canvas. PAL timing is selected, but PAL-specific vertical layout/overscan and progressive-mode UI selection require further implementation and real-console validation.


## Universal video subsystem implementation

- `src/video.c/.h` centralizes region detection, safe output initialization, and the simulation's fixed video cadence.
- The system detects the PS2 ROM region through `graph_get_region()`; it normalizes unknown values to NTSC rather than guessing from the user's country.
- It delegates standard interlaced setup to `graph_initialize()`. PS2SDK's implementation selects the detected region, configures the display circuit, binds the framebuffer, and enables output. This is the broad-compatibility default for ordinary TV connections.
- The game cannot identify whether the physical lead is composite, S-Video, RGB SCART, component, or HDMI converter, nor can it query every display's accepted timings. Therefore it does not force progressive scan or claim cable auto-detection.
- The logical framebuffer remains 640×448 for both region profiles; PAL output scales that logical image into the PAL display mode. PAL-specific safe-area tuning and a user-facing aspect-ratio menu remain future UI work.
- Simulation cadence is 1/60 s for NTSC and 1/50 s for PAL. Rendering remains synchronized to the console's vertical sync.
- Progressive 480p/576p and VGA are deliberately not auto-selected. They require a known compatible output path and display, and must be exposed only through an explicit user setting with a tested fallback.
- Universal compatibility target: a single ELF chooses standard NTSC/PAL interlaced output automatically. This does not guarantee every third-party converter/television combination and is not 120 Hz output.

# AETHER PS2 performance profile — SCPH-77000

This profile targets an unmodified PlayStation 2 Slim SCPH-77000. The console has the same core PS2 performance envelope as other retail PS2 models; the Slim revision is not a faster GPU/CPU tier.

## Rendering baseline

- Target: 30 frames per second as a design goal, not a measured guarantee.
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
- Treat 30 FPS as accepted only after sustained real-hardware measurements; otherwise reduce scene complexity before reducing gameplay responsiveness.
- Check for GS memory over-allocation, GIF packet overflow, visible color banding, and video-mode compatibility.

## Current limitations

The current repository scene is still a compact prototype renderer with a small procedural city block and placeholder character/enemy geometry. The profile is a performance baseline, not proof that a complete open world or 30 FPS build has been achieved.

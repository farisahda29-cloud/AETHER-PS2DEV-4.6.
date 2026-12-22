# AETHER PlayStation 2 compatibility plan

## Goal

Build one conservative PS2 ELF for the broadest practical range of retail PlayStation 2 Fat and Slim systems. Avoid model-specific optimizations unless runtime detection proves they are safe and useful.

## Compatibility policy

- Target retail PS2 Emotion Engine / Graphics Synthesizer architecture, using the PS2SDK EE toolchain and standard SDK interfaces.
- Prefer standard kernel, SIF, pad, DMA, GIF, and GS interfaces over undocumented hardware behavior.
- Do not assume a particular SCPH model, region, BIOS revision, expansion bay, network adapter, hard disk, or modchip.
- Detect NTSC/PAL from the console ROM region using PS2SDK. This is a video-region choice, not a reliable physical cable or television detector.
- Start in conservative interlaced output. Do not force 480p/576p, VGA, or other optional modes without an explicit user choice and tested fallback.
- Keep memory and packet usage within baseline PS2 limits. Do not assume extra RAM, faster GPU, or hardware features on later revisions.
- Controller initialization must tolerate a disconnected or unsupported pad without crashing the game; retry/timeout behavior should be tested.
- Treat modchips, homebrew launchers, HDD/SD/USB devices, network adapters, and third-party HDMI converters as optional environments, not guaranteed platform features.

## Target matrix

| Family / environment | Policy | Validation status |
|---|---|---|
| PS2 Fat retail SCPH-1xxxx / 3xxxx / 5xxxx families | Primary compatibility target | Not yet hardware-tested |
| PS2 Slim retail SCPH-7xxxx / 9xxxx families | Primary compatibility target | Not yet hardware-tested |
| NTSC consoles | Automatic NTSC region path | CI build passed; physical output untested |
| PAL consoles | Automatic PAL region path | CI build passed; physical output untested |
| Composite / S-Video / RGB / Component | Conservative standard interlaced mode; actual display support varies | Cable-by-cable testing required |
| HDMI converters | Treat as third-party display adapters; compatibility varies by converter | Not yet tested |
| Modchip / homebrew launcher | Best-effort only; launch environment may vary | Not yet tested |
| Emulators | Secondary compatibility target, not a substitute for hardware | Must be tested separately |

## Required test coverage before claiming broad support

1. Boot the same ELF on at least one Fat and one Slim unit.
2. Include both NTSC and PAL ROM-region consoles.
3. Test cold boot, reset, controller absent at boot, controller reconnect, and ordinary gameplay input.
4. Verify interlaced output on the intended analog cable paths and representative HDMI converters.
5. Run a sustained gameplay soak test and inspect hangs, GS/DMA packet overflow, corrupted graphics, and memory exhaustion.
6. Record exact SCPH model, ROM/BIOS version, region, cable, display/converter, boot method, and test result.
7. Re-run all affected tests whenever video initialization, pad code, memory layout, or low-level rendering changes.

## Current implementation

- src/video.c/.h detects the ROM region and initializes the standard SDK interlaced output path.
- The game uses 1/60-second simulation cadence for NTSC and 1/50-second cadence for PAL.
- src/input.c uses standard PS2SDK SIO2/PAD modules and pad APIs.\n- Host-side regression tests exercise the region selector, combat, campaign milestone progression, commerce, skill unlocks, region mapping, and localization; these tests are not a substitute for physical-console validation.
- The current build is a single EE executable, not a per-SCPH collection of binaries.

## Honest support statement

The source is designed for broad compatibility with retail PS2 Fat and Slim hardware. CI confirms that the ELF compiles and passes the repository's verification step. It does not prove operation on every console revision, BIOS, cable, TV, converter, modchip, or emulator. Do not advertise "all PS2 versions tested" until the matrix above has been exercised on real hardware.

# AETHER Prototype 1 — 48-Hour Feature-Complete Prototype Plan

## Goal and honest scope

Target: produce a stable, end-to-end **bounded prototype** in a 48-hour focused production window. This is not a promise to finish a commercial-scale open world, all 228,125 register rows, network multiplayer, or physical-console certification in two days.

Release definition: the prototype boots, starts a new game, lets the player complete a representative gameplay loop and campaign slice, saves/loads safely where supported, returns to a clear ending/result, and has reproducible host tests plus a verified PS2 ELF. Any feature not meeting its acceptance criteria is explicitly marked deferred or blocked.

## Scope lock — P0 (must work)

1. Boot/platform: stable NTSC/PAL startup, controller input, safe reset/failure handling.
2. Player loop: Xian movement, sprint, jump, mantle/wall-run, Bio-Dash, swing, damage/death/recovery.
3. Combat loop: target selection, melee/tendril attacks, enemy damage/death, absorption, boss encounter and rewards.
4. Playable content: one bounded representative city arena/route, one complete mission chain with start/objectives/failure/retry/completion, clear ending.
5. Progression: skills/market purchase and unlock loop with valid state transitions.
6. Persistence: save/load round-trip, version migration and corrupt/truncated save rejection; memory-card runtime claims remain unverified until emulator/hardware tests.
7. UI/audio: readable HUD, mission feedback, pause/retry/complete states; audio may be deferred if no integrated assets.
8. QA/build: host regression, UBSan, PS2 cross-compile and ELF verification; PCSX2 smoke test if available.

## P1 — only after P0 is stable

- More mission variants and enemy archetypes.
- Vehicle handling/damage polish and property interaction.
- Weather presentation and additional city districts.
- Player-two co-op prototype and shared-screen HUD.
- Extra cosmetics, activities and optional content.

## Explicitly out of the 48-hour completion claim

- Full seamless Indonesia-scale open world, all city interiors and detailed landmarks.
- 50 bespoke fully scripted missions, cinematics, voice acting and branching narrative.
- Final production-quality character/vehicle/NPC models and animation.
- Full civilian/traffic simulation and systemic destruction.
- Network multiplayer, matchmaking, online PvP and online services.
- Full PCSX2 matrix and physical PS2 Fat/Slim certification unless actual devices and test time are available.

## 48-hour execution sequence

### Hours 0–2: baseline and scope freeze
- Record exact main-branch commit, clean build result, current test results and known defects.
- Build a feature matrix from actual source and tests; map each P0 requirement to code owner, dependencies, acceptance test and evidence.
- Stop adding catalogue entries and speculative scope.

### Hours 2–10: stabilize the vertical slice
- Fix boot, input, player movement and camera blockers.
- Ensure one complete combat encounter can start, resolve and reward correctly.
- Add missing integration tests around real call paths, not only isolated API tests.

### Hours 10–20: playable mission loop
- Connect mission start, objective progression, enemy/boss encounter, failure/retry and completion.
- Ensure HUD state tracks actual mission state.
- Keep the level bounded and optimize for PS2 memory/GS constraints.

### Hours 20–28: progression and persistence
- Connect market/skills to runtime effects and save state.
- Exercise save round-trip, migration, corruption and interruption paths.
- Do not claim physical memory-card compatibility from host codec tests.

### Hours 28–36: integration and defect burn-down
- Merge only coherent, reviewed changes.
- Run host regression and UBSan after each integration batch.
- Fix P0/P1 defects before polish; freeze new features.

### Hours 36–44: platform and runtime verification
- Cross-compile and verify ELF.
- Run PCSX2 smoke tests if available; record emulator version, video mode, controller, boot, mission loop and save behavior.
- If PCSX2/hardware is unavailable, mark runtime validation BLOCKED, not PASS.

### Hours 44–48: release candidate
- Run full regression/build from a clean checkout.
- Produce build artifact, changelog, known-issues list and evidence report.
- Release only if all P0 gates pass; otherwise label it a prototype build with explicit blockers.

## Parallel work lanes

Parallelize only independent work:
- Lane A: platform/build/save.
- Lane B: player traversal and camera.
- Lane C: combat/enemy/boss.
- Lane D: mission/HUD/progression.
- Lane E: QA, test fixtures and performance measurements.

Use the 600 roster entries as role classifications only. They are not 600 executing agents. Every change still needs a real implementer, review, integration and evidence.

## Acceptance gates

A P0 feature is VERIFIED only when:
- It is implemented and integrated in the target branch.
- Its normal, invalid-input and boundary behavior are tested where applicable.
- Relevant host regression and UBSan pass.
- PS2 target compiles and ELF verification passes.
- Runtime-only claims have PCSX2 or physical-console evidence.

## Reporting rules

Report counts separately: REGISTERED, TODO, IN_PROGRESS, BLOCKED, VERIFIED. Never infer implementation completion from register size, role-slot count, a successful compile, or a passing unrelated test. Do not publish a whole-project percentage until each feature has an agreed weight and evidence-backed status.

## Immediate next action

Create a source-backed P0 feature matrix, then implement the highest-impact missing integration path. Do not spend the 48-hour window expanding the 228,125-item register.

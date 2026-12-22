# AETHER Prototype 1 — Release Readiness Audit

Audit date: 2026-12-22 (WIB)
Branch: `main`
Audited commit: `992edc04e242c23998aa251e8bdb1a1b92f6ae20`

## Verified in CI

The GitHub Actions run for the audited commit completed successfully:

- Workflow: **AETHER PS2 Auto Build**
- Run: `51021632743`
- Job: `ps2-build`
- Host gameplay regression tests: passed
- Cross-model compatibility source guards: passed
- EE cross-compilation: passed
- ELF verification: passed
- Artifact upload: passed

The produced `aether.elf` was downloaded from the run artifact and independently identified as a 32-bit little-endian MIPS executable (N32, MIPS-III, statically linked). The artifact ZIP SHA-256 reported by GitHub is:

`8132de29fd06d04c7c46cf8bb03cead99789bad20742b5afba64a399f6710aec`

This verifies that CI produced a validly structured MIPS ELF. It does **not** establish that the game boots, renders correctly, is playable end-to-end, or meets performance targets on PCSX2 or physical PS2 hardware.

## Current project state and known gaps

The README describes a compact GS test scene and a substantial set of gameplay logic prototypes. The following remain explicitly incomplete and must not be represented as finished:

1. **Playable campaign:** 50 milestone records exist, but bespoke mission scripting, cutscenes, branching dialogue, rescue/escort sequences, and complete story locations are not implemented.
2. **Production presentation:** Xian/enemy meshes remain placeholders; the renderer is a software-projected GS test scene, not a production open-world 3D renderer. Character animation, final assets, and complete environment art remain outstanding.
3. **World scale:** the 38-province Indonesia pack is metadata and zone-state scaffolding. Detailed city geometry, road networks, interiors, landmark models, and inter-island transport are outstanding.
4. **Vehicles and properties:** current interactions are prototypes; final vehicle physics/meshes, detailed interiors, and persistent ownership data are outstanding.
5. **Progress persistence:** the v6 fixed-size save image persists renovation levels, bank balance, daily income, economy day, owned homes, wallet credits, and Indonesia discovery state. The memory-card integration writes/loads these fields; emulator and physical-card runtime validation are still outstanding.
6. **Multiplayer:** local split-screen, network co-op/PvP, matchmaking, and server functionality are planned, not implemented. Shared-camera behavior needs dedicated runtime validation.
7. **Real-hardware validation:** NTSC/PAL cadence targets are not measured sustained frame rates. PCSX2 and physical PS2 boot, controller, memory-card, thermal/stability, and performance tests remain outstanding.
8. **Release packaging:** the current CI artifact is an ELF plus its header report, not a complete user-ready disc image or installer.

## Required release gates

- [x] CI host regression tests pass on audited commit.
- [x] PS2 EE cross-compilation succeeds.
- [x] ELF structure verification succeeds.
- [x] Build artifact is uploaded and retrievable.
- [ ] Boot and smoke-test the ELF in PCSX2; record emulator version, settings, video mode, and results.
- [ ] Boot on representative PS2 Fat and Slim hardware; record adapter, controller, memory-card, and video-output results.
- [ ] Profile memory, frame time, GS/VRAM use, and worst-case enemy/weather scenes.
- [ ] Complete campaign mission scripting and validate all 50 milestones in sequence.
- [ ] Complete save/load coverage for campaign, skills, avatar/costume, economy, and world discovery; retain legacy-save migration tests.
- [ ] Implement and test the selected local multiplayer camera policy without forced split-screen in shared-camera mode.
- [ ] Complete production art, animation, audio, UI, and accessibility/localization QA.
- [ ] Produce and verify the final distribution package and document installation/boot instructions.

## Next engineering priorities

1. Add an automated emulator smoke-test lane if a licensed/available PCSX2 runner can be provisioned; otherwise maintain a reproducible manual test record.
2. Add deterministic end-to-end campaign progression tests, including mission transitions, save/load boundaries, and invalid-state recovery.
3. Continue save hardening with explicit v5 migration coverage, truncated-header boundary tests, checksum/corruption tests, and emulator memory-card round-trip validation.
4. Turn province metadata into a streaming-zone contract with explicit memory budgets and unload/reload tests before authoring detailed assets.
5. Establish frame-time and memory budgets for baseline single-player before adding heavier local co-op rendering.
6. Keep every feature labelled as implemented, prototype, planned, or hardware-verified; never infer runtime readiness from a successful compiler job.

## Audit conclusion

**Build pipeline: verified passing. Prototype: not release-complete.** The next milestone is emulator/hardware smoke testing plus deterministic end-to-end gameplay and save-state validation. No claim of zero bugs or complete production readiness is made by this audit.


## Follow-up verification (2026-12-22)

The save implementation was rechecked after the original audit. `src/save.h` defines version 6 with a 160-byte image. `src/save.c` encodes/decodes economy levels, bank balance, daily income, day, active/discovered Indonesia zone state, vehicle health/state, avatar, skills, and relationships. `src/main.c` copies economy and Indonesia state into and out of the memory-card save structure. The README was corrected to match this implementation.

A truncated-header guard was added before reading the magic/version prefix. Regression coverage now includes zero-, three-, and seven-byte headers; v5 migration defaults (v5 retains economy/world state but predates vehicle damage fields); and campaign-completion/current-mission progress round trips. A deterministic host test also advances all 50 mission milestones to campaign completion. The latest workflow run for commit `555d82165547004778967c328e5f34df6fe43ac1` was still in progress at the time of this addendum; its result must be checked before treating these newest tests as CI-verified.


## Follow-up verification (2026-12-23)

The latest inspected main head is commit 632604535f8d1f06b50fe93676692ab5271c6399 (2026-12-22 15:07:19 UTC). GitHub Actions run #309 (51091162577) completed with conclusion success. All seven substantive workflow steps passed: PS2DEV toolchain installation, cross-model compatibility source guards, host gameplay regression tests, EE compilation, MIPS ELF header verification, and artifact upload (including checkout/setup steps). The workflow produced the non-expired aether-ps2-elf artifact (artifact ID 17561760119, ZIP size 535,725 bytes, SHA-256 3f4b14b719aff57ef468af08cdba12ed211b86902710dd6ce641d0f66b4f3d2b).

This closes the earlier uncertainty about whether the post-save-hardening CI run passed: the latest inspected pipeline did pass. It verifies host tests, cross-compilation, ELF structure checks, and artifact packaging only. It does not close PCSX2/physical-PS2 boot validation, real-hardware frame-time/memory profiling, full campaign content, production 3D art/animation, complete vehicle/property presentation, full weather effects/persistence, or multiplayer runtime validation. The project remains a prototype and is not release-complete.


## Follow-up verification (2026-12-23, build #310)

Documentation-only audit update commit `2609a6574cf8afc320e79c461118d3236780924d` triggered GitHub Actions run #310 (`51121030046`). The run completed with conclusion `success`; all workflow steps passed, including PS2DEV toolchain installation, cross-model source guards, host gameplay regression tests, EE cross-compilation, MIPS ELF verification, and artifact upload. This confirms the audited source tree still passes the configured CI pipeline after the documentation update.

Additional source inspection confirms that weather state logic, bounded visual-effects allocation/merging, vehicle damage state transitions, and selectable co-op camera policy (AUTO, forced shared, forced split) have host regression coverage. In forced shared mode the camera policy remains shared at large player distances; this is a logic-level guarantee only. It does not verify a complete in-game multiplayer experience, camera composition/rendering, or runtime behavior on PCSX2/physical PS2.

Outstanding release gates remain unchanged: emulator and hardware boot/playability tests, frame-time and memory profiling, production 3D art/animation/audio/UI, complete campaign scripting and world assets, full vehicle/property presentation, and final distribution packaging. Build #310 is a CI pass, not a declaration that the game is complete or bug-free.


## 2026-12-23 — Engineering backlog and verification update

- Added `docs/MASTER_WORK_BACKLOG_1000.md`: 1,250 individually numbered engineering work items (AET-0001 through AET-1250) across 25 workstreams. These are work tasks, not game catalog entries. All start as TODO; no task is implied complete by its presence in the backlog.
- README now links to the master backlog.
- Build #315 completed successfully (7/7 workflow steps): compatibility guards, host gameplay regression tests, PS2 ELF compilation and verification, and artifact upload all passed for commit `d6aef2a3cd64240fd2d53496af0658ac80907979`.
- Build #316 was queued for backlog commit `69ffd661858eb74f468b4d01d7d1c0f5f32b02a7`; its outcome must be checked separately. The README update creates another commit and may trigger another run.
- A successful CI build is not proof of complete game content, emulator playability, real PS2 hardware compatibility, performance targets, or zero defects. Those remain release gates and must be closed with runtime evidence.

- Backlog expanded from 1,000 to 1,250 items with 250 additional subsystem-specific tasks; README count updated. All remain TODO until implementation and evidence exist.
- Campaign-region weather integration added: climate changes now follow the five campaign regions; Meridian Complex uses alpine climate so snowfall is eligible there. Added unit coverage for region mapping, invalid region handling, and compatibility source guard. Builds #319–#324 passed their respective commits; #325 validates the weather documentation update and must be checked before declaring the latest commit green.


## Follow-up verification (2026-12-23 WIB — build #329)

The current main head is commit `29a17a6f7dceb8d984dad3e4c1e39c89589d92a9` (message: “Test all campaign region weather climate transitions”). GitHub Actions run #329 (`51123645868`) completed with conclusion `success`. The single `ps2-build` job completed all seven substantive steps successfully: PS2DEV toolchain installation, cross-model compatibility source guards, host gameplay regression tests, EE compilation and ELF verification, and artifact upload.

The run produced the non-expired `aether-ps2-elf` artifact (artifact ID `17574322088`, ZIP size 536,511 bytes, SHA-256 `f1909794897f312df5c38c2d763d2ec828e529d15d56972d9b96bf27c5314cf2`, expiration 2027-01-05 UTC). The run's recorded job steps all report `success`.

This is evidence of passing configured CI checks and successful packaging only. It is not evidence of 228,125 completed engineering tasks, complete bespoke campaign missions, production 3D assets, complete Indonesian province geometry, finished vehicle/NPC animation, multiplayer runtime, PCSX2 boot, physical PS2 compatibility, sustained frame rate, or zero defects. Those remain open engineering and release gates. The existing 1,250-item backlog is a task register, not a completed-work count.


## Follow-up verification (2026-12-23 WIB — evidence-based task count)

A fresh parse of `docs/MASTER_WORK_BACKLOG_1000.md` on the current main branch found exactly **1,250 unique IDs**, AET-0001 through AET-1250. The registry contains 25 primary workstreams with 40 entries each (1,000) plus 25 specialist follow-up groups with 10 entries each (250). All 1,250 entries currently carry `Status: TODO`; the register therefore records **0 DONE**, **0 IN PROGRESS**, and **0 BLOCKED**. This is a verified count of the register's labels, not a claim that no code exists: source modules and tests exist, but those generic tasks have not been individually mapped to implementation evidence and acceptance criteria. The backlog's opening total was incorrectly labelled 1,000 and has been corrected to 1,250.

The user's requested planning target of **228,125 engineering tasks** is not currently represented by the repository register. The arithmetic difference from the existing 1,250 registered tasks is 226,875, but these must not be generated as duplicate or meaningless checklist rows. A defensible expansion requires decomposing concrete features into non-overlapping deliverables with acceptance criteria, dependencies, and evidence. Until that decomposition exists, 228,125 is a requested target, not an audited project-task total or completed-work count.

The two camera-hardening workflows #332 and #333 failed at a newly added AUTO-camera assertion. Their logs show that NaN is normalized to zero while the other two finite coordinates (10,000 and -10,000) are clamped to the camera bounds; the resulting separation correctly triggers AUTO split. The assertion incorrectly expected shared layout. The test expectation was corrected in commit `68699d551a7035a286645cf5464a7dff8ce5e53f`; workflow #334 (`51126270476`) was triggered and must pass all configured steps before this fix is counted as CI-verified. The prior #332/#333 failures remain part of the defect history and are not erased by the correction.

At this audit point, no exact percentage of completed engineering tasks can be stated: the registry has no evidence-backed DONE entries, and the codebase has not yet been mapped task-by-task. CI success on earlier commits verifies only the configured host tests, compatibility guards, PS2 cross-compilation, ELF checks, and artifact upload; it does not verify PCSX2/physical-console playability or release completeness.


## Follow-up verification (2026-12-23 WIB — camera hardening and backlog CI)

The co-op camera API now sanitizes NaN/infinite/out-of-range coordinates, repairs invalid mode/layout/distance state, and preserves the hysteresis invariant when callers configure a custom split threshold: the merge threshold is normalized below the split threshold. Regression tests cover NaN and infinity inputs, corrupted policy state, invalid mode, and custom split/merge thresholds. The final combined revision is verified by workflow #343 (`51127022977`), commit `09a68493384e1c3c2065551a329effc9e940f557`, conclusion `success`. Its configured steps passed: toolchain installation, compatibility source guards, backlog integrity audit, host gameplay regression tests, EE cross-compilation, ELF header verification, and artifact upload.

The new CI backlog audit reported exactly: `1250 entries (declared 1250)`; `TODO=1250, IN PROGRESS=0, BLOCKED=0, DONE=0`; `Backlog integrity: PASS`. This validates the register's count and ID sequence, not the completion of those tasks. The earlier attempts #337–#342 exposed test-expectation and audit-parser defects; those failures remain in the workflow history. The corrected revision passed in #343. The run produced artifact `aether-ps2-elf` (artifact ID `17574798652`, 536,807 bytes, expires 2027-01-05 17:46:27 UTC).

The latest CI pass confirms the configured host regression suite and a valid 32-bit little-endian MIPS ELF were produced. It still does not establish PCSX2 boot/playability, physical PS2 compatibility, sustained frame rate, complete production content, or zero bugs. The repository's 1,250 registered tasks remain unverified as completed; the separate 228,125-task planning target still needs a non-duplicative, evidence-backed decomposition before it can be treated as an actual task register.

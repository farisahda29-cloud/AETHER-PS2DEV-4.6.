# AETHER Studio Operating Model

**Operating style:** large-studio production discipline, adapted to a solo/AI-assisted indie project.  
**Product:** AETHER Prototype 1 for PlayStation 2.  
**Work register:** 228,125 engineering work items. Registration is a planning inventory, not a claim that those tasks are complete.

## 1. Studio structure (virtual departments)

These are accountable workstreams/roles, not claims that staffed employees exist.

| Department | Accountable scope | Primary outputs |
|---|---|---|
| Studio Direction & Production | scope, priorities, schedule, dependencies, risk | roadmap, sprint goals, release gates |
| Game Design & Narrative | pillars, missions, progression, balance, dialogue | design specs, mission acceptance |
| Engine & Platform | PS2SDK, boot, memory, file I/O, build | stable runtime, reproducible builds |
| Rendering & World | renderer, streaming, city, weather, visibility | scene systems, world budgets |
| Character & Animation | Xian, NPCs, enemies, rigs, animation | character assets and runtime integration |
| Gameplay & Combat | movement, combat, abilities, damage, interactions | deterministic gameplay systems |
| AI & Simulation | enemies, civilians, traffic, schedules | bounded AI and simulation |
| Audio & UI | sound, music integration, HUD, menus, accessibility | mix-ready audio and usable UI |
| Multiplayer & Co-op | local co-op, camera, input, session rules | tested player modes and session behavior |
| Tools & Build Engineering | asset import, generators, CI, packaging | automated pipelines and build artifacts |
| QA & Compatibility | test plans, regression, performance, hardware | reproducible test evidence and defect reports |
| Release & Documentation | versioning, changelog, manuals, release package | signed-off release candidate and docs |

## 2. Parallel production lanes

Departments work in parallel only where interfaces and dependencies permit. The production board groups work into these lanes:

1. **Foundation lane:** toolchain, boot, memory map, input, save, build reproducibility.
2. **Core gameplay lane:** Xian controller, camera, combat, abilities, damage and mission state.
3. **World lane:** city blocks, roads, interiors, streaming, weather and traffic.
4. **Content lane:** missions, characters, enemies, vehicles, props and audio.
5. **Co-op lane:** player-two input, shared camera, combat cooperation, HUD and session lifecycle.
6. **Quality lane:** automated tests, performance budgets, compatibility, regression and release packaging.

A lane may progress independently while its upstream contracts are stable. Integration is blocked when a required interface, asset contract, memory budget or acceptance test is missing.

## 3. Production cadence

Use a repeatable two-week sprint, shortened when a change is small:

- **Planning:** select tasks by dependency, risk and player-visible value; define a sprint goal.
- **Daily board update:** TODO → IN_PROGRESS → REVIEW → VERIFIED, or BLOCKED with a reason.
- **Integration:** merge small changes continuously; keep the main branch buildable.
- **QA:** run targeted tests after each change and the full regression/build pipeline before closing a sprint.
- **Review:** demonstrate a working build or test evidence, not a slide or task count.
- **Retrospective:** record root causes and one process improvement.

Work-in-progress is limited: at most one active high-risk integration item per lane unless the dependency map explicitly permits more.

## 4. Definition of Ready

A task can enter IN_PROGRESS only when it has:
- a unique register ID and owning department/lane;
- a concrete player/system outcome;
- input/output contracts and dependencies;
- measurable acceptance criteria and a verification method;
- known PS2 constraints (CPU, RAM, VRAM/GS, IOP, disc/card I/O) where applicable;
- required assets, tools and test fixtures identified.

If these are absent, keep it in TODO or return it to specification.

## 5. Definition of Done

A task is VERIFIED only when:
- implementation is integrated into the target branch;
- acceptance criteria pass with recorded evidence;
- relevant positive, negative and boundary tests pass;
- performance/resource limits are measured where applicable;
- PS2 cross-compile succeeds for platform work;
- regressions are clean and documentation is updated.

A host test or cross-compile alone does not prove runtime behavior on PCSX2 or physical PS2. Hardware-dependent tasks remain BLOCKED/UNVERIFIED until that evidence exists. Never convert a generated register row to DONE merely because it exists.

## 6. Quality gates

| Gate | Required evidence | Failure action |
|---|---|---|
| G0 — Scope | approved spec, dependencies, acceptance metrics | return to design |
| G1 — Contract | API/data format, ownership, memory budget | block dependent lanes |
| G2 — Implementation | code/assets integrated, reviewable diff | fix or split task |
| G3 — Host verification | unit/logic/regression tests | log defect and rerun |
| G4 — PS2 build | successful EE/IOP build and valid ELF checks | block release candidate |
| G5 — Runtime validation | PCSX2 test; physical PS2 where required | retain unverified status |
| G6 — Release candidate | performance, save integrity, compatibility, content smoke tests | no release sign-off |

No gate is waived silently. A waiver must name the risk, reason, owner and follow-up task.

## 7. Defect and risk management

- **P0:** data loss, corrupted save, crash/boot failure, release-blocking exploit. Stop affected lane; fix before continuing.
- **P1:** core gameplay blocked, severe regression, repeatable progression blocker. Prioritize in the current sprint.
- **P2:** feature degradation with workaround. Schedule by impact and dependency.
- **P3:** polish, minor visual/audio issue. Queue for a suitable content pass.

Every defect records reproduction steps, expected/actual result, affected build, severity, root cause when known, fix commit and regression test.

## 8. Release train

Use named internal milestones rather than pretending the whole game is one task:

- **Prototype Alpha:** boots reliably; core movement/camera/combat loop works in a bounded test area.
- **Vertical Slice:** one representative mission with final-intent gameplay, art, audio, UI and save/load flow.
- **Content Alpha:** all planned systems and mission content are present, though not fully polished.
- **Content Lock:** no new features; only critical fixes and approved omissions.
- **Beta:** feature-complete candidate; full regression, performance and compatibility pass.
- **Release Candidate:** no known release-blocking defects; reproducible build and package.
- **Release:** final sign-off, versioned artifact, changelog and rollback copy.

The dates and scope of each milestone must be set from measured throughput and actual PS2 performance, not guessed completion percentages.

## 9. 228,125-item register governance

The register remains the master inventory. Each task must have a stable ID, one accountable lane, acceptance metric, verification method, status and evidence. Generated tasks are not automatically staffed or completed.

Report progress using two separate numbers:
- **Inventory coverage:** how many tasks are registered and audited.
- **Verified implementation:** how many tasks meet Definition of Done with evidence.

Never combine these into one percentage. Publish counts by status, department, severity and milestone. Dependencies and blocked work must remain visible.

## 10. Current execution rules

- Prefer small, reviewable commits and deterministic scripts.
- Automate repeated generation, validation, packaging and regression work.
- Run independent read-only checks in parallel; serialize writes to the same file/branch.
- Do not create fake workers, fake approvals, fake test results or fake completion.
- When a test fails, preserve its log, isolate the cause, fix it, rerun the targeted test, then rerun the relevant full pipeline.
- Keep the main branch buildable; experimental work belongs on isolated branches.
- Optimize for a playable, stable PS2 vertical slice before expanding content breadth.

## 11. Current known constraints

This operating model does not imply that AETHER currently has a staffed studio, commercial budget, outsourced teams or unlimited compute. It formalizes how the project is planned and verified. Existing known gaps—production renderer/world content, final character assets and animation, full co-op systems, mission depth, and PCSX2/physical-console validation—must stay visible on the production board until completed with evidence.

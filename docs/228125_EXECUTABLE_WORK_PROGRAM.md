# AETHER 4.6 — Executable Engineering Work Program

## Purpose

The 228,125 figure is a long-term planning ceiling/target, not a claim that 228,125 concrete tasks already exist or are complete. The repository's existing master backlog states that 1,250 detailed work items are currently registered and that every item begins as TODO. This document defines how the target must be turned into traceable, executable work without fabricating completion.

## Non-negotiable rules

1. A task is not complete because it has been generated, named, assigned, or documented.
2. Every task must have a unique stable ID, a single verifiable outcome, an owner/agent role, dependencies, scope, acceptance criteria, test method, resource constraints, and evidence location.
3. A task may be marked DONE only after implementation/artifact integration, required tests, regression checks, and evidence review pass.
4. PS2 hardware claims require real-console evidence. Host builds and emulator runs are not hardware proof.
5. Duplicate, vague, purely administrative, or untestable tasks must be merged, rewritten, or rejected—not counted toward the target.
6. Keep status values consistent with the master backlog: TODO, IN PROGRESS, BLOCKED, DONE.
7. Never claim the game is bug-free. Record reproducible defects and retest after fixes.

## Work-item schema

Each executable item must include:

- id: stable ID in the AET-xxxxxx namespace
- parent_id: parent work package or null
- subsystem: one bounded subsystem
- title: action + concrete output
- rationale: why the work is needed
- scope_in / scope_out: explicit boundaries
- dependencies: IDs that must be completed first
- owner_role: engine, gameplay, renderer, world, systems, content, build, QA, integration, or documentation
- inputs: files, interfaces, assets, or measurements required
- outputs: exact code, asset, test, document, or measurement expected
- acceptance: observable pass/fail conditions
- tests: positive, negative, regression, and platform tests as applicable
- resource_budget: relevant EE/IOP/RAM/VRAM/GS/frame-time/storage limits
- evidence: commit, test log, build artifact, screenshot/video, or hardware record
- status: TODO initially; no automatic DONE
- risk: low, medium, high, or blocking
- estimate: measured after pilot tasks; never invented as fact

## Hierarchy

Use a four-level work breakdown:

- L0: AETHER product outcomes and platform constraints.
- L1: major systems (boot/platform, renderer, world, player, combat, AI, missions, audio, UI, save, co-op, build, QA, release).
- L2: subsystem capabilities and interfaces.
- L3: independently verifiable implementation, test, asset, integration, or evidence tasks.

A generated L3 item must be traceable to an L2 parent and ultimately to an L0 outcome. Do not expand by multiplying generic templates across subsystems.

## Execution lifecycle

1. Inventory: inspect source tree, current code, assets, tests, workflows, backlog and known defects.
2. Normalize: map existing AET-0001..AET-1250 entries to real subsystems; identify duplicates, vague tasks, missing dependencies and tasks that are actually already implemented.
3. Decompose: turn each valid work package into atomic tasks with concrete outputs and acceptance tests.
4. Estimate: run a representative pilot per subsystem; record actual implementation and test throughput.
5. Prioritize: unblock build/toolchain and critical-path systems first; do not prioritize by item count.
6. Execute: agents work on isolated branches/worktrees with explicit file ownership and bounded tasks.
7. Verify: run unit, integration, regression, resource-budget, host build, emulator and real-console checks as applicable.
8. Integrate: merge only reviewed changes with passing required checks.
9. Reconcile: update statuses and evidence from actual results; keep blocked tasks visible.
10. Audit: periodically detect duplicates, missing evidence, stale dependencies and scope drift.

## Agent responsibilities

- Master/planner: owns dependency graph, task assignment, conflict avoidance and progress accounting; does not mark work DONE.
- Engine/platform: EE/IOP startup, PS2SDK interfaces, memory and platform constraints.
- Renderer: GS pipeline, display modes, geometry, materials, effects and frame budgets.
- Gameplay: player controller, movement, combat, enemies, traversal and encounter logic.
- World/content: level data, missions, NPCs, environment and asset pipelines.
- Systems: input, UI, audio, save/load, inventory, progression and settings.
- Build/release: reproducible toolchain, NTSC/PAL builds, ELF/package validation.
- QA/integration: test design, regression, performance evidence, integration review and release gates.

## Critical path and gates

Gate A — Repository and toolchain reproducibility.
Gate B — Bootable verified PS2 ELF and repeatable host tests.
Gate C — Core playable loop: Xian, movement, combat, enemy encounter, objective and restart.
Gate D — Renderer/world/content integrated within measured PS2 resource budgets.
Gate E — Save, UI, audio and progression validated.
Gate F — Optional/local multiplayer features only after core loop and controller/resource budgets are stable.
Gate G — Release candidate with regression evidence and hardware verification.

A gate cannot pass solely because its documentation or task list exists.

## Counting policy for the 228,125 target

The number 228,125 is not a quota to fill with artificial microtasks. Count only distinct, necessary, traceable work items that have:
- a unique deliverable;
- a non-overlapping scope;
- a parent requirement;
- acceptance criteria that can fail;
- a verification method.

Report three separate numbers:
- registered_valid: items that pass schema and quality checks;
- completed_verified: items with integrated deliverables and evidence;
- blocked_or_deferred: items that cannot currently proceed.

Do not report generated placeholders as registered_valid or completed_verified.

## Immediate next actions

1. Audit the repository tree, build workflows, test inventory and current backlog.
2. Produce a subsystem inventory and map each existing 1,250 item to source files/tests or mark it unverified.
3. Select a small representative pilot from the critical path and measure actual throughput.
4. Only then expand the work breakdown. The full 228,125 target must emerge from justified decomposition, not arbitrary multiplication.

## Honest status

This document establishes the rules and structure for building the program. It does not itself create 228,125 detailed work items, implement game features, or certify any build.

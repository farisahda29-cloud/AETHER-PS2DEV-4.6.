# AETHER Prototype 1

An original PlayStation 2 action game project led by **Xian Nan Lian**.

## Current milestone
**Milestone 7 — Enemy archetypes, escalating waves, combo combat, and camera tracking**

The GS scene now contains an original articulated low-poly character built from triangle geometry: head, torso, shoulders, arms, pelvis, legs, boots, and red-black accents. A lightweight procedural pose controller animates the limbs during movement, accelerates the gait while sprinting, and extends the right arm during the attack state. Geometry is emitted through PS2 GS triangle primitives; no external copyrighted character assets are used.

## Controls implemented in code
- D-pad: move Xian in the test block.
- R1: sprint and faster run cycle.
- L2: Bio-Dash (3 biomass, 0.75-second cooldown).
- R2: lock/unlock the nearest active enemy; the reticle follows the selected target.
- L1: toggle Apex form (20 biomass).
- Triangle: tendril shock attack.
- Circle: absorb a weakened nearby enemy.
- Cross: attack state, short arm extension, and biomass cost.

## Current limitations
The character is a first low-poly prototype mesh, not a finished sculpted or textured production model. The camera/world scene still uses a fixed 2D city composition; true perspective third-person camera, collision, detailed animation rigging, missions, and PCSX2/physical-console validation remain future work. Build success confirms compilation only.

## Build
GitHub Actions installs the PS2 toolchain, compiles the EE sources, verifies the MIPS ELF, and uploads the `aether.elf` artifact.


## Combat expansion

Three original biomass hunter enemies pursue Xian in the test arena. Cross performs a close bio-blade strike; Triangle emits a tendril shock; Circle absorbs a weakened nearby enemy to restore health and biomass. Enemies can damage Xian at close range. L1 toggles Apex form (20 biomass), R1 sprints. This remains a lightweight 2D GS prototype renderer, not yet a full 3D open world; build success confirms compilation only. Bio-Dash (L2) spends 3 biomass with a short cooldown. R2 locks the nearest living enemy and displays a reticle that automatically reacquires another active enemy when the target is defeated.


## Milestone 7 — Combat and encounter progression

- Five enemies populate the arena, with three distinct archetypes: balanced hunter, fast stalker, and heavy brute. Their silhouettes, core colors, health pools, pursuit speeds, and attack cadence differ.
- Defeating the arena group starts the next enemy wave after a short pause. Enemy health scales upward with each wave.
- Cross attacks build a timed combo chain up to four stages, increasing strike damage while the chain remains active.
- The combat HUD includes compact combo and wave progress indicators.
- Bio-Dash now uses the direction currently held on the D-pad, rather than stale movement velocity.
- The perspective projection now uses a camera position that follows Xian's world position, keeping the city and enemies aligned to the player.

These are source-level prototype systems. The automated ELF build verifies compilation and packaging, not gameplay balance, visual correctness, or operation on a physical PS2/PCSX2. The renderer remains a software-projected GS scene rather than a full production 3D engine.

## Original campaign foundation

The campaign spine now contains five original narrative milestones:
1. **BLACK SIGNAL** — Trace an impossible transmission beneath a sealed district.
2. **THE QUIET QUARTER** — Protect survivors and investigate living residue.
3. **RED HORIZON** — Break a hunter cordon and recover a missing research archive.
4. **HOLLOW CROWN** — Face an evolved strain and expose an evacuation lie.
5. **A NAME IN THE ASH** — Reach the signal's origin and decide what Xian becomes.

The current code is a milestone/progression scaffold driven by confirmed combat kills, with an objective progress indicator in the HUD. It is not yet a complete campaign: mission spaces, scripted encounters, dialogue presentation, cutscenes, boss sequences, and save/load progression remain future implementation work. The 20–30 hour campaign length is a design target, not a measured or playable duration at this stage.

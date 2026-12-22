# AETHER Prototype 1

An original PlayStation 2 action game project led by **Xian Nan Lian**.

## Current milestone
**Milestone 6 — Combat mobility, target lock, and procedural character animation**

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

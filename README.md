# AETHER Prototype 1

An original PlayStation 2 bio-action game project led by **Xian Nan Lian**. The compatibility target is the broad retail PS2 Fat and Slim family, not only SCPH-77000.

## Campaign and world direction

AETHER's current story blueprint contains **50 main mission milestones across five acts (10 per act)**. It combines high-speed urban traversal, biological combat and evolution, a citywide outbreak mystery, rival factions, and a final conflict beneath Veyra. The story, cast, factions, dialogue, environments, and assets are original.

The intended game is a connected open-world experience with optional exploration and GTA-style ownership systems: outfits, vehicles, homes, and garages. The market now includes 16 outfits, 10 car classes/models, 10 motorcycle models, and 8 property tiers. A starter compact car and studio apartment are owned at game start. R3 contextually enters/exits the starter vehicle and owned home; cars and motorcycles have separate handling/speed profiles, and a simple walkable interior is available. This is a first playable interaction pass, not final vehicle physics, finished vehicle meshes, detailed interiors, or persistent save data.

All campaign durations are planning estimates, not measured or currently playable completion times.

## Current playable-code status

The repository currently builds a compact PS2 GS test scene. It includes basic player movement, sprint, Bio-Dash, target lock, Apex toggle, close-range and tendril attacks, absorption of weakened enemies, five active enemies, enemy archetypes, escalating waves, five-wave boss encounters with three escalating phases, momentum-based free running, contextual jump/strike, sprint-mantle parkour, Bio-DNA rooftop swing, combo tracking, a procedural low-poly Xian placeholder, and 50 story milestone records.

The campaign logic is still a milestone scaffold: each step checks a kill threshold and a target coordinate inside the small test arena. It does not yet implement 50 bespoke missions, cutscenes, branching dialogue, rescue/escort scripting, or the full story locations. A compact 5×7 bitmap HUD now displays the current localized mission title and briefing. The skills and commerce modules expose data and logic APIs but do not yet have complete in-game menus or save persistence.

## Current controller mapping

- D-pad: move Xian through the expanded city test area; while driving, steer the vehicle; inside a home, explore the room. In the market, up/down selects an item and left/right changes category.
- R1: sprint; hold R1+R2 together to attach Bio-DNA Swing.
- Cross: close-range strike; when no enemy is nearby and Xian is grounded, jump (including from rooftops).
- Sprint into a building facade to mantle/climb; sprint parallel to a nearby facade while airborne to wall-run. Rooftops support landing and can be walked off.
- Chain jump, wall-run/mantle, rooftop landing, and Bio-DNA swing into one traversal loop.
- Hold R1+R2: attach a DNA strand to a nearby rooftop; steer with the D-pad and release either button to launch.
- L2: Bio-Dash.
- R2: lock/unlock the nearest active enemy.
- L1: toggle Apex form.
- Triangle: tendril shock attack.
- Circle: absorb a weakened nearby enemy; in the market, close the menu.
- Cross: close bio-blade strike; in the market, purchase/equip/select the highlighted item.
- R3: enter/exit a nearby owned vehicle or owned home; otherwise toggle glide.
- SELECT: switch the visible Indonesian / English mission title and briefing in the HUD.
- L3: open/close the Aether City Market.

## Multiplayer direction (planned; single-player remains primary)

AETHER is designed as a complete single-player-first experience. Multiplayer is optional and must never be required to finish the campaign or unlock its main story.

Planned modes:
- **Solo Campaign:** the full story, open-world progression, properties, vehicles, skills, and bosses are playable alone.
- **Co-op:** optional partner sessions for selected co-op missions, boss hunts, and free-roam activities. The host's campaign remains authoritative; co-op rewards are separated from story-critical progression.
- **PvP:** opt-in combat arenas and challenge events using balanced ability loadouts. PvP never invades or interrupts a solo campaign.
- **Private Sessions:** invite-only sessions for friends, vehicle races, traversal challenges, and cooperative activities.

PS2 technical staging:
1. Keep the single-player build as the always-available baseline.
2. Prototype two-controller local play first, with a dedicated split-screen performance profile and reduced per-player world/enemy budgets.
3. Treat network co-op/PvP as a separate optional module. Use a transport abstraction so the game can run offline when no supported network adapter or server is available.
4. Validate the network stack and adapters per hardware family; PS2 Slim Ethernet and compatible Fat network adapters are not universal proof of every third-party adapter's compatibility.

No multiplayer networking, matchmaking, split-screen rendering, or online server is implemented in the current executable yet. These are design targets, not present features. The PS2 hardware budget makes two-player rendering and synchronized open-world simulation a substantial optimization task.

## Video and rendering

The executable detects the PS2 ROM region and initializes the standard interlaced NTSC or PAL output path. This is not physical cable detection and does not guarantee every third-party converter or television. Progressive output is not forced.

The current renderer is a software-projected GS scene, not a production 3D open-world engine. Traversal now includes momentum-based ground movement, contextual jump/strike, assisted sprint-mantle, and a low-cost Bio-DNA swing prototype with rooftop anchor selection, pendulum constraint, steering, release impulse, and segmented GS cable. Building side collision, rooftop landing/support, sprint-assisted facade climbs, and airborne wall-run slowdown are now part of the traversal prototype. Dedicated obstacle-vault animations, richer ledge transitions, full-city traversal QA, and real-hardware performance tests remain incomplete. The logical canvas is 640×448 with 16-bit color. Xian and enemy meshes are placeholders. The NTSC 60 FPS and PAL 50 FPS cadences are development targets; no sustained hardware frame-rate benchmark has been completed.

## Build and validation

GitHub Actions installs the PS2 toolchain, runs NTSC/PAL host tests and gameplay-logic regression tests, compiles the EE sources, verifies the MIPS ELF, and uploads the aether-ps2-elf artifact. A successful CI build confirms compilation and packaging only. It does not prove visual correctness, gameplay completeness, performance, or operation on PCSX2 or physical PS2 hardware.

See docs/PS2_SCPH77000_PERFORMANCE_PROFILE.md for the hardware test plan.


## Playable avatar: AETHER

AETHER is a distinct optional playable character: the luminous architect of the bio-network, with silver-white hair, cyan eyes, a dark tailored coat, a star-shaped neural core and cyan energy filaments. AETHER does not replace Xian Nan Lian, who remains the campaign protagonist. The PS2 implementation uses a dedicated procedural palette and low-cost silhouette accents, not a high-poly imported model.

AETHER has one signature exclusive identity and seven alternate costumes. Other playable characters and NPCs keep their own identities and receive separate costume collections as the roster expands.

Field controls:
- SELECT + TRIANGLE: switch between Xian and AETHER.
- SELECT + LEFT / RIGHT: cycle AETHER's eight costumes.
- SELECT alone: toggle Indonesian / English.

The 200+ content target applies across the whole project: character entries, costume designs, missions, enemy variants, abilities, traversal challenges, city activities, props, rewards and test cases. It does not mean 200 AETHER skins. Content should be data-driven and reused where possible to fit PS2 memory and CPU limits.


## Data-driven content batch: 200 entries

The compact content catalogue is compiled into the game and indexed by category. It contains:
- 24 character identities, including Xian Nan Lian and the exclusive AETHER avatar.
- 40 costume concepts shared across the roster; AETHER's signature identity remains exclusive.
- 50 repeatable city activities and traversal challenges.
- 30 enemy archetype variants.
- 24 skill and mutation upgrades.
- 32 rewards, unlock tokens and collectible records.

Total: 200 named entries. These are catalogue definitions and progression hooks, not a claim that every entry already has a unique 3D model, animation, mission script or voice recording. The API returns stable category/id/name records and rejects invalid indices. Reuse of low-poly meshes, palette swaps and modular mission logic keeps the content target realistic for PS2 memory and CPU budgets.


## AETHER signature ability and save integration

AETHER has an exclusive Neural Pulse ability: press **SELECT + L1** while AETHER is active. It consumes 25 biomass, has an 8-second cooldown, and damages nearby enemies in a 10-unit radius. Regular enemies take 220 damage; bosses take 140. Defeated enemies award normal kill progression. The ability is implemented without dynamic allocation.

Avatar selection and the selected AETHER costume are stored in the fixed-size save image. The current save format is version 6 (160 bytes), with migration support for v2 (64-byte), v3/v4 (120-byte), and v5 (160-byte) saves. It also preserves current-mission kill progress and campaign completion; fields absent from older versions are initialized to safe defaults. The neural pulse and save round-trip have host regression tests.


Save compatibility note: version-6 saves use a fixed 160-byte layout. The decoder migrates v5 160-byte, v3/v4 120-byte, and legacy v2 64-byte images, defaulting fields that did not exist in older formats. Existing campaign progress and appearance data are retained where present.


## Skill progression and market integration

The evolution tree now contains 24 actual skill definitions across Blade, Tendril, Heavy, Armor, Mobility, Traversal and Evolution branches. Open the city market with **L3**, then use LEFT/RIGHT to reach **SKILLS**. UP/DOWN selects an upgrade and CROSS unlocks it when kill requirements and skill points are met. Skill points are earned from campaign kills. The 24-bit unlock mask is persisted in save v6; older v2/v3 saves migrate with the starter skill only.


Implemented passive skill effects now feed the simulation: Super Sprint (skill 9 in the menu / bit 8) increases sprint speed by 25%; Rapid Regeneration (bit 7) restores health gradually; Biomass Siphon (bit 20) returns biomass on kills. The world receives the saved skill mask from the campaign state before each player simulation step.


## City economy: Brotherhood-inspired renovation loop

The city market's fifth category is **CITY RENOVATION**. It replaces the experimental bond/investment menu with a city-rebuilding loop inspired by the broad economic structure of Assassin's Creed Brotherhood, implemented with original AETHER locations and business identities.

- Eight establishments can be renovated: blacksmith, tailor, doctor, food market, garage, courier office, bio-tech lab, and entertainment hall.
- Each establishment has three renovation levels. Each level has a purchase cost and a higher daily income.
- A game day advances every five minutes of active gameplay. Owned businesses deposit their combined income into a city bank balance.
- The player visits the market's **BANK COLLECT** entry to transfer the stored balance into their AC wallet.
- Owned homes also provide a small daily rent payment.
- Renovation levels, bank balance, daily income, and economy day are persisted in save v5/v6; owned homes and wallet credits are also included in the save image. District map ownership, physical storefront renovation visuals, and NPC shop activity remain future implementation work.


## Indonesia Archipelago expansion (38 provinces)

The optional **AETHER: Indonesia Archipelago** world pack now has a compiled data foundation for all 38 Indonesian provinces. Each province record includes its province name, capital, representative landmark, island-region grouping, and schematic overview-map coordinates. The seven macro regions are Sumatra, Java, Kalimantan, Sulawesi, Bali–Nusa Tenggara, Maluku, and Papua.

The lightweight zone-state API tracks the active province, discovered-province bitmask, and zone-generation counter. These values are persisted in save v5/v6. It is designed for one active province zone at a time so future scene streaming can unload distant geometry and stay within PS2 memory limits. The overview coordinates are illustrative map-layout coordinates, not GPS or a surveyed road network.

This batch adds province metadata and tested discovery/zone-state logic. It does **not** yet contain detailed 3D city meshes, drivable inter-island transport, complete road networks, interiors, or all landmark models. Those must be authored and profiled as separate zone assets; the whole country is never resident in memory at once.


## Master engineering work backlog

AETHER Prototype 1 is tracked through **1,250 individual engineering work items** across 25 workstreams. These are development tasks, not in-game catalog entries. Each starts unverified and must be marked complete only with implementation/integration evidence and passing relevant tests.

See [`docs/MASTER_WORK_BACKLOG_1000.md`](docs/MASTER_WORK_BACKLOG_1000.md).

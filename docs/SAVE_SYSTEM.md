# AETHER Save System

## Save image codec

- Version **6**, fixed-size **160-byte** image.
- Explicit little-endian field encoding; no compiler-dependent structs or pointers are written to the save.
- Magic header and FNV-1a checksum cover the payload before the checksum field.
- Validation rejects truncated headers, wrong magic/version/size, checksum mismatch, invalid catalog/state values, invalid relationship state, and out-of-range or non-finite player stats/coordinates.
- Persisted data includes campaign mission index, kill count and credits; ownership/equipped selections for clothing, vehicles and homes; player position, health and biomass; appearance/avatar; relationship state; unlocked skills; economy levels, bank balance, daily income and day; Indonesia province/discovery/zone state; vehicle health/state; campaign completion and mission kill progress.
- Decoder migration paths are present for legacy v2 (64-byte), v3/v4 (120-byte), and v5 (160-byte) records. Missing fields receive safe defaults during migration.
- Host regression tests cover round trips, field preservation, corruption and truncated-header rejection, legacy migration, invalid-state rejection, and campaign progress.

## PS2 Memory Card adapter

- `src/mc_save.c` integrates PS2SDK Memory Card modules and reads/writes `/AETHER.SAV`.
- Writes are staged through `/AETHER.TMP`; the previous save is moved to `/AETHER.BAK` before replacement. The backup is checked during load if the primary image is absent or invalid.
- The main game initializes the adapter and loads a save when a supported formatted card is detected; gameplay save points call the write path.
- The adapter checks card presence/format/free clusters and attempts both card ports.

## Remaining validation

- Host codec tests and a successful PS2 EE compile do not prove physical card behavior.
- PCSX2 and physical PS2 round-trip tests are still required, including absent/full card, interrupted write, corrupt primary with valid backup, and both card ports.
- Save/load coverage must be extended as new mission, inventory, NPC, vehicle, and world state becomes persistent. Do not label the system hardware-verified until runtime evidence is recorded.

# AETHER Save System

## Save image codec (implemented)
- Versioned 56-byte fixed-layout binary record.
- Magic header, explicit little-endian integer encoding, stable field offsets, and FNV-1a corruption checksum.
- Stores campaign mission index, kill count, Aether Credits, clothing/vehicle/home ownership, equipped outfit, selected vehicle/home, garage capacity, player position, health, and biomass.
- Decoder rejects wrong size, magic, version, checksum, invalid catalog IDs, and out-of-range player stats/coordinates.
- Host regression tests cover round-trip, field preservation, corruption rejection, short-image rejection, and invalid-state rejection.

## Storage adapter (not yet implemented)
The codec deliberately does not pretend to perform physical Memory Card I/O. A PS2 storage adapter still needs to mount/access the memory card through PS2SDK, handle absent/full/corrupt cards, write to a temporary slot before replacing the previous save, and be tested on PCSX2 and physical hardware. Until that adapter is integrated, the game does not have persistent save/load.

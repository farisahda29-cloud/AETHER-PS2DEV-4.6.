#ifndef AETHER_REGIONS_H
#define AETHER_REGIONS_H
#include <tamtypes.h>
#define AETHER_REGION_COUNT 5
typedef struct { const char *name; const char *theme; u8 act; } AetherRegionDef;
typedef struct { u8 current_region; u8 region_changed; } AetherRegionState;
void aether_regions_init(AetherRegionState *state);
void aether_regions_update(AetherRegionState *state,u32 mission_index);
const AetherRegionDef *aether_region_get(u8 region_id);
#endif

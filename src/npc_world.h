#ifndef AETHER_NPC_WORLD_H
#define AETHER_NPC_WORLD_H
#include <tamtypes.h>
#include "relationship.h"
#define AETHER_NPC_COUNT AETHER_ROMANCE_NPC_COUNT
#define AETHER_NPC_NONE 255u
#define AETHER_NPC_QUERY_LIMIT 42.0f
typedef struct { const char *name; float x; float z; } AetherNpcProfile;
typedef enum {
    AETHER_NPC_ACTION_KIND = 0, AETHER_NPC_ACTION_FLIRT = 1,
    AETHER_NPC_ACTION_INSULT = 2, AETHER_NPC_ACTION_APOLOGIZE = 3,
    AETHER_NPC_ACTION_DATE = 4, AETHER_NPC_ACTION_CONSENT = 5
} AetherNpcAction;
void aether_npc_world_init(void);
void aether_npc_world_update(float delta_time, float day_clock_seconds);
void aether_npc_register_all(AetherRelationshipSystem *relationships);
const AetherNpcProfile *aether_npc_profile(u8 npc);
u8 aether_npc_nearest(float x, float z);
/* Returns 0 for invalid/behind/far NPCs; otherwise a bounded sprite scale. */
float aether_npc_render_scale(float camera_z, float npc_z);
int aether_npc_apply_action(AetherRelationshipSystem *relationships, u8 npc,
                            AetherNpcAction action, u32 *credits);
#endif

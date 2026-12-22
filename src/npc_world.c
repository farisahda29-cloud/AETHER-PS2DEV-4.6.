#include "npc_world.h"
static const AetherNpcProfile s_npcs[AETHER_NPC_COUNT] = {
    {"NYRA SOLENNE", -10.0f, -10.0f},
    {"KAEL VEYRON", 0.0f, -13.0f},
    {"MARA CHEN", 10.0f, -10.0f},
    {"ILYAN CROSS", -14.0f, 0.0f},
    {"TESSA RUUN", 14.0f, 0.0f},
    {"ERON VOSS", -10.0f, 12.0f},
    {"SERAPHINE VALE", 0.0f, 14.0f},
    {"DAREN HOLT", 11.0f, 12.0f}
};
void aether_npc_register_all(AetherRelationshipSystem *relationships)
{
    u8 i;
    if (!relationships) return;
    for (i = 0; i < AETHER_NPC_COUNT; ++i)
        (void)aether_relationship_register(relationships, i, (u8)(21u + i));
}
const AetherNpcProfile *aether_npc_profile(u8 npc)
{
    return npc < AETHER_NPC_COUNT ? &s_npcs[npc] : 0;
}
u8 aether_npc_nearest(float x, float z)
{
    u8 i, nearest = AETHER_NPC_NONE;
    float best = 9.0f;
    /* Reject NaN, infinities, and coordinates outside the playable world. */
    if (!(x >= -AETHER_NPC_QUERY_LIMIT && x <= AETHER_NPC_QUERY_LIMIT &&
          z >= -AETHER_NPC_QUERY_LIMIT && z <= AETHER_NPC_QUERY_LIMIT))
        return AETHER_NPC_NONE;
    for (i = 0; i < AETHER_NPC_COUNT; ++i) {
        float dx = x - s_npcs[i].x;
        float dz = z - s_npcs[i].z;
        float d2 = dx * dx + dz * dz;
        if (d2 <= best) { best = d2; nearest = i; }
    }
    return nearest;
}
int aether_npc_apply_action(AetherRelationshipSystem *relationships, u8 npc,
                            AetherNpcAction action, u32 *credits)
{
    if (!relationships || npc >= AETHER_NPC_COUNT) return 0;
    switch (action) {
    case AETHER_NPC_ACTION_KIND:
        return aether_relationship_dialogue(relationships, npc, AETHER_DIALOGUE_KIND);
    case AETHER_NPC_ACTION_FLIRT:
        return aether_relationship_dialogue(relationships, npc, AETHER_DIALOGUE_FLIRT);
    case AETHER_NPC_ACTION_INSULT:
        return aether_relationship_dialogue(relationships, npc, AETHER_DIALOGUE_INSULT);
    case AETHER_NPC_ACTION_APOLOGIZE:
        return aether_relationship_dialogue(relationships, npc, AETHER_DIALOGUE_APOLOGIZE);
    case AETHER_NPC_ACTION_DATE:
        return aether_relationship_date(relationships, npc, credits, AETHER_DATE_GREAT);
    case AETHER_NPC_ACTION_CONSENT:
        return aether_relationship_set_consent(relationships, npc,
            !relationships->people[npc].consent_given);
    default:
        return 0;
    }
}

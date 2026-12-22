#ifndef AETHER_SKILLS_H
#define AETHER_SKILLS_H
#include <tamtypes.h>
#define AETHER_SKILL_COUNT 12
typedef struct {
    u32 total_kills;
    u16 skill_points;
    u16 unlocked_mask;
} AetherSkillState;
typedef struct {
    const char *name;
    const char *branch;
    u8 cost;
    u8 required_kills;
} AetherSkillDef;
void aether_skills_init(AetherSkillState *state);
void aether_skills_update(AetherSkillState *state, u32 total_kills);
int aether_skills_unlock(AetherSkillState *state, u8 skill_id);
const AetherSkillDef *aether_skills_get(u8 skill_id);
#endif

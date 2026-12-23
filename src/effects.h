#ifndef AETHER_EFFECTS_H
#define AETHER_EFFECTS_H
#include <tamtypes.h>
#define AETHER_EFFECT_CAPACITY 32u
#define AETHER_EFFECT_LIFETIME_MAX 3.0f
typedef enum { AETHER_EFFECT_FLASH=0, AETHER_EFFECT_SMOKE=1, AETHER_EFFECT_DEBRIS=2 } AetherEffectType;
typedef enum { AETHER_EFFECT_LOD_CULLED=0, AETHER_EFFECT_LOD_CHEAP=1, AETHER_EFFECT_LOD_FULL=2 } AetherEffectLod;
typedef struct { float x,y,z,vx,vy,vz,age,lifetime,size,pending_dt; u8 type,active; } AetherEffect;
typedef struct { AetherEffect items[AETHER_EFFECT_CAPACITY]; u32 dropped_visuals,merged_visuals; u8 cursor,update_cursor; } AetherEffects;
void aether_effects_init(AetherEffects *effects);
int aether_effects_spawn(AetherEffects *effects,AetherEffectType type,float x,float y,float z,float vx,float vy,float vz,float lifetime,float size);
void aether_effects_burst(AetherEffects *effects,float x,float y,float z);
void aether_effects_update(AetherEffects *effects,float delta_time);
u32 aether_effects_active_count(const AetherEffects *effects);
const AetherEffect *aether_effects_get(const AetherEffects *effects,u32 index);
AetherEffectLod aether_effects_lod(const AetherEffect *effect,float viewer_x,float viewer_y,float viewer_z);
int aether_effects_screen_visible(float screen_x,float screen_y,float width,float height,float margin);
#endif

#ifndef AETHER_WORLD_H
#define AETHER_WORLD_H
#include <tamtypes.h>
#define AETHER_BUILDING_COUNT 24
#define AETHER_WORLD_LIMIT 42.0f
#define AETHER_ENEMY_COUNT 5
#define AETHER_BTN_LEFT  0x0080
#define AETHER_BTN_DOWN  0x0040
#define AETHER_BTN_RIGHT 0x0020
#define AETHER_BTN_UP    0x0010
#define AETHER_BTN_CROSS 0x4000
#define AETHER_BTN_R1    0x0800
#define AETHER_BTN_L1    0x0400
#define AETHER_BTN_CIRCLE 0x2000
#define AETHER_BTN_TRIANGLE 0x1000
#define AETHER_BTN_SELECT 0x0001
#define AETHER_BTN_L3 0x0002
#define AETHER_BTN_R3 0x0004
#define AETHER_BTN_L2 0x0100
#define AETHER_BTN_R2 0x0200
typedef struct { float x, y, z; } AetherVec3;
typedef enum { AETHER_WORLD_LOD_CULLED=0, AETHER_WORLD_LOD_LOW=1, AETHER_WORLD_LOD_MEDIUM=2, AETHER_WORLD_LOD_HIGH=3 } AetherWorldLod;
typedef struct { AetherVec3 center; AetherVec3 half_extent; u32 color; float health; float collapse_timer; u8 collapse_stage; } AetherBuilding;
typedef struct { AetherVec3 position; AetherVec3 velocity; float yaw; float health; float biomass; float attack_timer; u8 sprinting; u8 attacking; u8 apex_mode; u8 wall_running; u8 gliding; u8 climbing; u8 jumping; u8 parkour; float parkour_target_y; } AetherPlayer;
typedef struct { AetherVec3 position; float health; float max_health; float attack_cooldown; u8 active; u8 archetype; u8 phase; u8 is_boss; } AetherEnemy;
typedef struct { AetherVec3 position; AetherVec3 target; float fov; } AetherCamera;
typedef struct {
    AetherPlayer player;
    AetherCamera camera;
    AetherBuilding buildings[AETHER_BUILDING_COUNT];
    AetherEnemy enemies[AETHER_ENEMY_COUNT];
    float tendril_timer;
    float absorb_timer;
    float dash_timer;
    float dash_cooldown;
    float combo_timer;
    float wave_delay;
    AetherVec3 swing_anchor;
    float swing_length;
    float neural_pulse_cooldown;
    u32 skill_mask;
    u8 swinging;
    u32 combo_count;
    u32 total_kills;
    u32 wave;
    u8 target_index;
    u8 lock_on;
    u32 frame;
    u16 previous_buttons;
} AetherWorld;
void aether_world_init(AetherWorld *world);
void aether_world_update(AetherWorld *world, float delta_time, u16 buttons);
int aether_world_neural_pulse(AetherWorld *world);
int aether_world_damage_building(AetherWorld *world, u8 building_id, float damage);
int aether_world_vehicle_collision(const AetherWorld *world,float x,float z,float radius);
AetherWorldLod aether_world_building_lod(const AetherWorld *world,u8 building_id,float viewer_x,float viewer_z);
#endif

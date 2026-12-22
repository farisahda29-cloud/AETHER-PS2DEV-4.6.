#ifndef AETHER_WORLD_H
#define AETHER_WORLD_H

#include <tamtypes.h>

#define AETHER_BUILDING_COUNT 8

typedef struct {
    float x, y, z;
} AetherVec3;

typedef struct {
    AetherVec3 center;
    AetherVec3 half_extent;
    u32 color;
} AetherBuilding;

typedef struct {
    AetherVec3 position;
    AetherVec3 velocity;
    float yaw;
} AetherPlayer;

typedef struct {
    AetherVec3 position;
    AetherVec3 target;
    float fov;
} AetherCamera;

typedef struct {
    AetherPlayer player;
    AetherCamera camera;
    AetherBuilding buildings[AETHER_BUILDING_COUNT];
    u32 frame;
} AetherWorld;

void aether_world_init(AetherWorld *world);
void aether_world_update(AetherWorld *world, float delta_time);

#endif

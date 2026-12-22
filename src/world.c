/*
 * AETHER Prototype 1 - first playable-world data foundation.
 * Original city block layout and player/camera state.
 */
#include "world.h"

static const AetherBuilding s_city[AETHER_BUILDING_COUNT] = {
    {{-12.0f, 5.0f, -18.0f}, {4.0f, 5.0f, 4.0f}, 0x303944},
    {{ -3.0f, 8.0f, -21.0f}, {5.0f, 8.0f, 5.0f}, 0x39434D},
    {{  8.0f, 6.0f, -17.0f}, {4.0f, 6.0f, 6.0f}, 0x343E49},
    {{ 17.0f, 4.0f, -12.0f}, {5.0f, 4.0f, 5.0f}, 0x424A54},
    {{-18.0f, 7.0f,   0.0f}, {5.0f, 7.0f, 6.0f}, 0x343B46},
    {{ 19.0f, 9.0f,   3.0f}, {6.0f, 9.0f, 5.0f}, 0x303B45},
    {{-10.0f, 5.0f,  17.0f}, {5.0f, 5.0f, 5.0f}, 0x3B454F},
    {{  9.0f, 7.0f,  19.0f}, {6.0f, 7.0f, 4.0f}, 0x35404A}
};

void aether_world_init(AetherWorld *world)
{
    int i;

    world->player.position.x = 0.0f;
    world->player.position.y = 0.0f;
    world->player.position.z = 0.0f;
    world->player.velocity.x = 0.0f;
    world->player.velocity.y = 0.0f;
    world->player.velocity.z = 0.0f;
    world->player.yaw = 0.0f;

    world->camera.position.x = 0.0f;
    world->camera.position.y = 3.0f;
    world->camera.position.z = 7.0f;
    world->camera.target = world->player.position;
    world->camera.fov = 60.0f;

    for (i = 0; i < AETHER_BUILDING_COUNT; ++i)
        world->buildings[i] = s_city[i];

    world->frame = 0;
}

void aether_world_update(AetherWorld *world, float delta_time)
{
    /* Camera follow smoothing and input-driven movement will be added next. */
    world->camera.target.x = world->player.position.x;
    world->camera.target.y = world->player.position.y + 1.2f;
    world->camera.target.z = world->player.position.z;
    world->frame += (u32)(delta_time > 0.0f);
}

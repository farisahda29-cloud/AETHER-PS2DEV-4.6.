/*
 * AETHER original low-poly Xian Nan Lian animation controller.
 * Pose is procedural to keep the first PS2 character lightweight.
 */
#include "xian_model.h"

static float triangle_wave(u32 frame, u32 period)
{
    u32 p = frame % period;
    u32 half = period / 2;
    if (p < half)
        return -1.0f + (2.0f * (float)p / (float)half);
    return 1.0f - (2.0f * (float)(p - half) / (float)half);
}

void aether_xian_pose(const AetherWorld *world, AetherXianPose *pose)
{
    float cycle;
    float amplitude;
    if (!world || !pose) return;
    cycle = triangle_wave(world->frame, world->player.sprinting ? 24 : 42);
    amplitude = (world->player.velocity.x != 0.0f ||
                 world->player.velocity.z != 0.0f) ? 0.34f : 0.035f;
    pose->leg_swing = cycle * amplitude;
    pose->arm_swing = -cycle * amplitude * 0.82f;
    pose->attack_extension = world->player.attacking ? 0.72f : 0.0f;
}

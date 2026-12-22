#ifndef AETHER_XIAN_MODEL_H
#define AETHER_XIAN_MODEL_H
#include "world.h"
typedef struct {
    float leg_swing;
    float arm_swing;
    float attack_extension;
} AetherXianPose;
void aether_xian_pose(const AetherWorld *world, AetherXianPose *pose);
#endif

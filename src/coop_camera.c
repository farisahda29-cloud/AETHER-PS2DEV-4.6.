#include "coop_camera.h"

#define AETHER_COOP_SPLIT_DISTANCE 18.0f
#define AETHER_COOP_MERGE_DISTANCE 13.0f

static AetherCoopCameraMode valid_mode(AetherCoopCameraMode mode)
{
    if (mode == AETHER_COOP_CAMERA_SHARED ||
        mode == AETHER_COOP_CAMERA_SPLIT) return mode;
    return AETHER_COOP_CAMERA_AUTO;
}

void aether_coop_camera_init(AetherCoopCameraState *state,
                             AetherCoopCameraMode mode)
{
    if (!state) return;
    state->mode = valid_mode(mode);
    state->layout = (state->mode == AETHER_COOP_CAMERA_SPLIT) ?
        AETHER_COOP_LAYOUT_SPLIT_VERTICAL : AETHER_COOP_LAYOUT_SHARED;
    state->split_distance = AETHER_COOP_SPLIT_DISTANCE;
    state->merge_distance = AETHER_COOP_MERGE_DISTANCE;
}

void aether_coop_camera_set_mode(AetherCoopCameraState *state,
                                 AetherCoopCameraMode mode)
{
    if (!state) return;
    state->mode = valid_mode(mode);
    if (state->mode == AETHER_COOP_CAMERA_SHARED)
        state->layout = AETHER_COOP_LAYOUT_SHARED;
    else if (state->mode == AETHER_COOP_CAMERA_SPLIT)
        state->layout = AETHER_COOP_LAYOUT_SPLIT_VERTICAL;
}

AetherCoopCameraLayout aether_coop_camera_update(
    AetherCoopCameraState *state,
    float player1_x, float player1_z,
    float player2_x, float player2_z)
{
    float dx, dz, distance_squared;
    if (!state) return AETHER_COOP_LAYOUT_SHARED;

    if (state->mode == AETHER_COOP_CAMERA_SHARED) {
        state->layout = AETHER_COOP_LAYOUT_SHARED;
        return state->layout;
    }
    if (state->mode == AETHER_COOP_CAMERA_SPLIT) {
        state->layout = AETHER_COOP_LAYOUT_SPLIT_VERTICAL;
        return state->layout;
    }

    dx = player1_x - player2_x;
    dz = player1_z - player2_z;
    distance_squared = dx * dx + dz * dz;

    if (state->layout == AETHER_COOP_LAYOUT_SHARED) {
        if (distance_squared >= state->split_distance * state->split_distance)
            state->layout = AETHER_COOP_LAYOUT_SPLIT_VERTICAL;
    } else if (distance_squared <= state->merge_distance * state->merge_distance) {
        state->layout = AETHER_COOP_LAYOUT_SHARED;
    }
    return state->layout;
}

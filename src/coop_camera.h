#ifndef AETHER_COOP_CAMERA_H
#define AETHER_COOP_CAMERA_H

#include <tamtypes.h>

typedef enum {
    AETHER_COOP_CAMERA_AUTO = 0,
    AETHER_COOP_CAMERA_SHARED = 1,
    AETHER_COOP_CAMERA_SPLIT = 2
} AetherCoopCameraMode;

typedef enum {
    AETHER_COOP_LAYOUT_SHARED = 0,
    AETHER_COOP_LAYOUT_SPLIT_VERTICAL = 1
} AetherCoopCameraLayout;

typedef struct {
    AetherCoopCameraMode mode;
    AetherCoopCameraLayout layout;
    float split_distance;
    float merge_distance;
} AetherCoopCameraState;

/* AUTO uses hysteresis: split at 18 world units, merge at 13. */
void aether_coop_camera_init(AetherCoopCameraState *state,
                             AetherCoopCameraMode mode);
void aether_coop_camera_set_mode(AetherCoopCameraState *state,
                                 AetherCoopCameraMode mode);
AetherCoopCameraLayout aether_coop_camera_update(
    AetherCoopCameraState *state,
    float player1_x, float player1_z,
    float player2_x, float player2_z);

#endif

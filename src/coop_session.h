#ifndef AETHER_COOP_SESSION_H
#define AETHER_COOP_SESSION_H

#include "world.h"
#include "coop_camera.h"

typedef struct {
    AetherPlayer player2;
    AetherCoopCameraState camera_policy;
    float separation;
    u8 enabled;
    u8 out_of_range;
} AetherCoopSession;

void aether_coop_session_init(AetherCoopSession *session);
void aether_coop_session_update(AetherCoopSession *session,
                                AetherCamera *camera,
                                float player1_x, float player1_z,
                                u16 player2_buttons, float dt);

#endif

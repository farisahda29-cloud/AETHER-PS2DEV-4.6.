#ifndef AETHER_COOP_SESSION_H
#define AETHER_COOP_SESSION_H

#include "world.h"
#include "coop_camera.h"

typedef struct {
    AetherPlayer player2;
    AetherCoopCameraState camera_policy;
    float separation;
    float respawn_timer;
    u8 enabled;
    u8 out_of_range;
    u16 previous_buttons;
} AetherCoopSession;

void aether_coop_session_init(AetherCoopSession *session);
void aether_coop_session_update(AetherCoopSession *session,
                                AetherWorld *world,
                                float player1_x, float player1_z,
                                u16 player2_buttons, float dt);

#endif

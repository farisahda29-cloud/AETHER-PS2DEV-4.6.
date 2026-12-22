#include "coop_session.h"

static float clamp_world(float value)
{
    if (value < -22.0f) return -22.0f;
    if (value > 22.0f) return 22.0f;
    return value;
}

void aether_coop_session_init(AetherCoopSession *session)
{
    if (!session) return;
    session->player2.position.x = 2.5f;
    session->player2.position.y = 0.0f;
    session->player2.position.z = 0.0f;
    session->player2.velocity.x = 0.0f;
    session->player2.velocity.y = 0.0f;
    session->player2.velocity.z = 0.0f;
    session->player2.health = 100.0f;
    session->player2.biomass = 100.0f;
    session->player2.yaw = 0.0f;
    session->player2.sprinting = 0;
    session->player2.attacking = 0;
    session->player2.apex_mode = 0;
    session->player2.wall_running = 0;
    session->player2.gliding = 0;
    session->player2.climbing = 0;
    session->camera_policy.mode = AETHER_COOP_CAMERA_SHARED;
    aether_coop_camera_init(&session->camera_policy,
                            AETHER_COOP_CAMERA_SHARED);
    session->separation = 2.5f;
    session->enabled = 0;
    session->out_of_range = 0;
}

void aether_coop_session_update(AetherCoopSession *session,
                                AetherCamera *camera,
                                float player1_x, float player1_z,
                                u16 buttons, float dt)
{
    float dx = 0.0f, dz = 0.0f, speed, mid_x, mid_z;
    float zoom;
    if (!session || !camera) return;

    session->enabled = 1;
    if (buttons & AETHER_BTN_LEFT) dx -= 1.0f;
    if (buttons & AETHER_BTN_RIGHT) dx += 1.0f;
    if (buttons & AETHER_BTN_UP) dz -= 1.0f;
    if (buttons & AETHER_BTN_DOWN) dz += 1.0f;
    if (dx != 0.0f && dz != 0.0f) {
        dx *= 0.70710678f;
        dz *= 0.70710678f;
    }
    speed = (buttons & AETHER_BTN_R1) ? 8.0f : 5.0f;
    session->player2.sprinting = (buttons & AETHER_BTN_R1) ? 1 : 0;
    session->player2.velocity.x = dx * speed;
    session->player2.velocity.z = dz * speed;
    session->player2.position.x = clamp_world(
        session->player2.position.x + dx * speed * dt);
    session->player2.position.z = clamp_world(
        session->player2.position.z + dz * speed * dt);
    if (dx != 0.0f || dz != 0.0f) session->player2.yaw = dx;

    {
        float px = player1_x - session->player2.position.x;
        float pz = player1_z - session->player2.position.z;
        float d2 = px * px + pz * pz;
        session->separation = d2 > 0.0f ? __builtin_sqrtf(d2) : 0.0f;
    }
    /* Locked SHARED mode: camera never transitions to split screen. */
    aether_coop_camera_set_mode(&session->camera_policy,
                                AETHER_COOP_CAMERA_SHARED);
    (void)aether_coop_camera_update(&session->camera_policy,
                                    player1_x, player1_z,
                                    session->player2.position.x,
                                    session->player2.position.z);
    session->out_of_range = session->separation > 18.0f ? 1 : 0;

    mid_x = (player1_x + session->player2.position.x) * 0.5f;
    mid_z = (player1_z + session->player2.position.z) * 0.5f;
    zoom = session->separation * 0.55f;
    if (zoom > 10.0f) zoom = 10.0f;
    camera->target.x = mid_x;
    camera->target.y = 1.2f;
    camera->target.z = mid_z;
    camera->position.x = mid_x;
    camera->position.y = 4.2f;
    camera->position.z = mid_z + 11.0f + zoom;
}

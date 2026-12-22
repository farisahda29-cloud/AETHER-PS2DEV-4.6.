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
    session->previous_buttons = 0;
}

void aether_coop_session_update(AetherCoopSession *session,
                                AetherWorld *world,
                                float player1_x, float player1_z,
                                u16 buttons, float dt)
{
    float dx = 0.0f, dz = 0.0f, speed, mid_x, mid_z;
    float zoom;
    u16 pressed;
    int i;
    if (!session || !world) return;
    pressed = (u16)(buttons & (u16)(~session->previous_buttons));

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

    /* Player 2 shares campaign enemies and kill rewards with Player 1. */
    if (pressed & AETHER_BTN_CROSS) {
        session->player2.attacking = 1;
        session->player2.attack_timer = 0.22f;
        for (i = 0; i < AETHER_ENEMY_COUNT; ++i) {
            float ex, ez;
            if (!world->enemies[i].active) continue;
            ex = world->enemies[i].position.x - session->player2.position.x;
            ez = world->enemies[i].position.z - session->player2.position.z;
            if (ex * ex + ez * ez < 4.0f) {
                world->enemies[i].health -= 35.0f;
                if (world->enemies[i].health <= 0.0f) {
                    world->enemies[i].active = 0;
                    world->total_kills++;
                }
            }
        }
    }
    if (pressed & AETHER_BTN_TRIANGLE && session->player2.biomass >= 5.0f) {
        session->player2.biomass -= 5.0f;
        for (i = 0; i < AETHER_ENEMY_COUNT; ++i) {
            float ex, ez;
            if (!world->enemies[i].active) continue;
            ex = world->enemies[i].position.x - session->player2.position.x;
            ez = world->enemies[i].position.z - session->player2.position.z;
            if (ex * ex + ez * ez < 36.0f) {
                world->enemies[i].health -= 45.0f;
                if (world->enemies[i].health <= 0.0f) {
                    world->enemies[i].active = 0;
                    world->total_kills++;
                }
            }
        }
    }
    if (pressed & AETHER_BTN_CIRCLE) {
        for (i = 0; i < AETHER_ENEMY_COUNT; ++i) {
            float ex, ez;
            if (!world->enemies[i].active || world->enemies[i].health > 60.0f)
                continue;
            ex = world->enemies[i].position.x - session->player2.position.x;
            ez = world->enemies[i].position.z - session->player2.position.z;
            if (ex * ex + ez * ez < 2.25f) {
                world->enemies[i].active = 0;
                world->total_kills++;
                session->player2.health += 18.0f;
                session->player2.biomass += 25.0f;
                if (session->player2.health > 100.0f) session->player2.health = 100.0f;
                if (session->player2.biomass > 100.0f) session->player2.biomass = 100.0f;
                break;
            }
        }
    }
    if (pressed & AETHER_BTN_L1) {
        if (!session->player2.apex_mode && session->player2.biomass >= 20.0f) {
            session->player2.apex_mode = 1;
            session->player2.biomass -= 20.0f;
        } else if (session->player2.apex_mode) {
            session->player2.apex_mode = 0;
        }
    }
    if (session->player2.attack_timer > 0.0f) {
        session->player2.attack_timer -= dt;
        if (session->player2.attack_timer <= 0.0f) {
            session->player2.attack_timer = 0.0f;
            session->player2.attacking = 0;
        }
    }

    {
        float px = player1_x - session->player2.position.x;
        float pz = player1_z - session->player2.position.z;
        float ax = px < 0.0f ? -px : px;
        float az = pz < 0.0f ? -pz : pz;
        float major = ax > az ? ax : az;
        float minor = ax > az ? az : ax;
        /* Fast distance estimate avoids a libm dependency on the EE. */
        session->separation = major + minor * 0.41421356f;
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
    world->camera.target.x = mid_x;
    world->camera.target.y = 1.2f;
    world->camera.target.z = mid_z;
    world->camera.position.x = mid_x;
    world->camera.position.y = 4.2f;
    world->camera.position.z = mid_z + 11.0f + zoom;
    session->previous_buttons = buttons;
}

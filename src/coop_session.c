#include "coop_session.h"

static float clamp_delta_time(float dt)
{
    /* Prevent negative, NaN, or stalled-frame deltas from corrupting motion. */
    if (!(dt >= 0.0f)) return 0.0f;
    if (dt > 0.1f) return 0.1f;
    return dt;
}

static float clamp_world(float value)
{
    /* NaN bypasses ordinary comparisons; normalize it before camera math. */
    if (!(value == value)) return 0.0f;
    if (value < -AETHER_WORLD_LIMIT) return -AETHER_WORLD_LIMIT;
    if (value > AETHER_WORLD_LIMIT) return AETHER_WORLD_LIMIT;
    return value;
}

static float clamp_stat(float value, float maximum)
{
    /* NaN and negative values become zero; positive infinity saturates. */
    if (!(value >= 0.0f)) return 0.0f;
    if (value > maximum) return maximum;
    return value;
}

static float clamp_attack_timer(float value)
{
    if (!(value > 0.0f)) return 0.0f;
    if (value > 0.22f) return 0.22f;
    return value;
}

static float clamp_respawn_timer(float value)
{
    /* A corrupt timer must never leave Player 2 respawning forever. */
    if (!(value > 0.0f)) return 0.0f;
    if (value > 3.0f) return 3.0f;
    return value;
}

static void update_shared_camera(AetherCoopSession *session,
                                  AetherWorld *world,
                                  float player1_x, float player1_z)
{
    float px = player1_x - session->player2.position.x;
    float pz = player1_z - session->player2.position.z;
    float ax = px < 0.0f ? -px : px;
    float az = pz < 0.0f ? -pz : pz;
    float major = ax > az ? ax : az;
    float minor = ax > az ? az : ax;
    float mid_x, mid_z, zoom;
    session->separation = major + minor * 0.41421356f;
    (void)aether_coop_camera_update(&session->camera_policy,
                                    player1_x, player1_z,
                                    session->player2.position.x,
                                    session->player2.position.z);
    session->out_of_range =
        (session->camera_policy.layout == AETHER_COOP_LAYOUT_SHARED &&
         session->separation > 18.0f) ? 1u : 0u;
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
    session->player2.attack_timer = 0.0f;
    session->player2.yaw = 0.0f;
    session->player2.jumping = 0;
    session->player2.parkour = 0;
    session->player2.parkour_target_y = 0.0f;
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
    session->respawn_timer = 0.0f;
    session->enabled = 0;
    session->out_of_range = 0;
    session->previous_buttons = 0;
}

void aether_coop_session_update(AetherCoopSession *session,
                                AetherWorld *world,
                                float player1_x, float player1_z,
                                u16 buttons, float dt)
{
    float dx = 0.0f, dz = 0.0f, speed;
    u16 pressed;
    int i;
    if (!session || !world) return;
    /* Normalize persistent Player 2 state before it reaches camera or combat math. */
    session->player2.position.x = clamp_world(session->player2.position.x);
    session->player2.position.y = clamp_world(session->player2.position.y);
    session->player2.position.z = clamp_world(session->player2.position.z);
    session->player2.velocity.x = clamp_world(session->player2.velocity.x);
    session->player2.velocity.y = clamp_world(session->player2.velocity.y);
    session->player2.velocity.z = clamp_world(session->player2.velocity.z);
    session->player2.health = clamp_stat(session->player2.health, 100.0f);
    session->player2.biomass = clamp_stat(session->player2.biomass, 100.0f);
    session->player2.attack_timer = clamp_attack_timer(session->player2.attack_timer);
    session->player2.parkour_target_y = clamp_world(session->player2.parkour_target_y);
    session->player2.yaw = clamp_world(session->player2.yaw);
    session->respawn_timer = clamp_respawn_timer(session->respawn_timer);
    if (!(session->player2.yaw == session->player2.yaw))
        session->player2.yaw = 0.0f;
    /* Sanitize Player 1 coordinates before separation and shared-camera math. */
    player1_x = clamp_world(player1_x);
    player1_z = clamp_world(player1_z);
    dt = clamp_delta_time(dt);
    pressed = (u16)(buttons & (u16)(~session->previous_buttons));

    session->enabled = 1;
    /* A downed Player 2 cannot move, attack, or absorb until the timed respawn. */
    if (session->player2.health <= 0.0f || session->respawn_timer > 0.0f) {
        session->player2.health = 0.0f;
        if (!(session->respawn_timer > 0.0f))
            session->respawn_timer = 3.0f;
        session->respawn_timer -= dt;
        if (session->respawn_timer <= 0.0f) {
            session->respawn_timer = 0.0f;
            session->player2.health = 100.0f;
            session->player2.biomass = 50.0f;
            session->player2.position.x = clamp_world(player1_x + 2.5f);
            session->player2.position.y = 0.0f;
            session->player2.position.z = clamp_world(player1_z);
            session->player2.velocity.x = 0.0f;
            session->player2.velocity.y = 0.0f;
            session->player2.velocity.z = 0.0f;
            session->player2.attack_timer = 0.0f;
            session->player2.attacking = 0u;
            session->player2.apex_mode = 0u;
            session->player2.jumping = 0u;
            session->player2.parkour = 0u;
            session->player2.sprinting = 0u;
            session->previous_buttons = buttons;
            update_shared_camera(session, world, player1_x, player1_z);
            return;
        }
        session->player2.velocity.x = 0.0f;
        session->player2.velocity.y = 0.0f;
        session->player2.velocity.z = 0.0f;
        session->player2.attacking = 0u;
        session->player2.attack_timer = 0.0f;
        session->player2.sprinting = 0u;
        session->player2.jumping = 0u;
        session->player2.parkour = 0u;
        session->player2.climbing = 0u;
        session->player2.gliding = 0u;
        session->player2.wall_running = 0u;
        session->player2.position.y = 0.0f;
        session->previous_buttons = buttons;
        update_shared_camera(session, world, player1_x, player1_z);
        return;
    }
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

    /* Nearby enemies can switch aggro to Player 2 and inflict real damage. */
    for (i = 0; i < AETHER_ENEMY_COUNT; ++i) {
        AetherEnemy *enemy = &world->enemies[i];
        float p1x, p1z, p2x, p2z, d1, d2;
        float chase;
        if (!enemy->active) continue;
        p1x = player1_x - enemy->position.x;
        p1z = player1_z - enemy->position.z;
        p2x = session->player2.position.x - enemy->position.x;
        p2z = session->player2.position.z - enemy->position.z;
        d1 = p1x * p1x + p1z * p1z;
        d2 = p2x * p2x + p2z * p2z;
        if (d2 < d1 && d2 > 0.25f && d2 < 100.0f) {
            chase = enemy->archetype == 1 ? 2.0f :
                    (enemy->archetype == 2 ? 0.9f : 1.4f);
            enemy->position.x += p2x / (d2 + 0.001f) * chase * dt;
            enemy->position.z += p2z / (d2 + 0.001f) * chase * dt;
        }
        if (d2 < 1.2f && enemy->attack_cooldown <= 0.0f) {
            float hit = enemy->archetype == 2 ? 9.0f :
                        (enemy->archetype == 1 ? 3.0f : 5.0f);
            session->player2.health -= hit;
            if (session->player2.health <= 0.0f) {
                session->player2.health = 0.0f;
                session->respawn_timer = 3.0f;
                session->player2.attacking = 0u;
                session->player2.attack_timer = 0.0f;
                session->player2.apex_mode = 0u;
                session->player2.sprinting = 0u;
                session->player2.jumping = 0u;
                session->player2.parkour = 0u;
                session->player2.climbing = 0u;
                session->player2.gliding = 0u;
                session->player2.wall_running = 0u;
                session->player2.position.y = 0.0f;
                session->player2.velocity.x = 0.0f;
                session->player2.velocity.y = 0.0f;
                session->player2.velocity.z = 0.0f;
                enemy->attack_cooldown = 0.9f;
                break;
            }
            enemy->attack_cooldown = 0.9f;
        }
    }

    update_shared_camera(session, world, player1_x, player1_z);
    session->previous_buttons = buttons;
}

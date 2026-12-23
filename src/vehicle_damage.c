#include "vehicle_damage.h"

#define AETHER_VEHICLE_MAX_HEALTH 100.0f
#define AETHER_VEHICLE_EXPLOSION_DELAY 1.0f
#define AETHER_VEHICLE_HIT_COOLDOWN 0.75f
#define AETHER_VEHICLE_MAX_DELTA 0.1f

/* State and health form one invariant; reject contradictory runtime data. */
static int vehicle_state_health_valid(const AetherVehicleDamage *v)
{
    if (!vehicle_state_health_valid(v)) return 0;
    if (v->state <= AETHER_VEHICLE_DAMAGED) return v->health > 0.0f;
    return v->health == 0.0f;
}

void aether_vehicle_damage_init(AetherVehicleDamage *v)
{
    if (!v) return;
    v->health = AETHER_VEHICLE_MAX_HEALTH;
    v->explosion_timer = 0.0f;
    v->hit_cooldown = 0.0f;
    v->state = AETHER_VEHICLE_INTACT;
}

int aether_vehicle_damage_apply(AetherVehicleDamage *v, float damage)
{
    if (!v || !(damage > 0.0f) || !(damage <= 100000.0f) ||
        !vehicle_state_health_valid(v) ||
        !(v->hit_cooldown >= 0.0f) || v->hit_cooldown > 10.0f ||
        v->state >= AETHER_VEHICLE_DISABLED ||
        v->hit_cooldown > 0.0f) return 0;
    v->health -= damage;
    v->hit_cooldown = AETHER_VEHICLE_HIT_COOLDOWN;
    if (v->health <= 0.0f) {
        v->health = 0.0f;
        v->state = AETHER_VEHICLE_DISABLED;
        v->explosion_timer = AETHER_VEHICLE_EXPLOSION_DELAY;
    } else {
        v->state = AETHER_VEHICLE_DAMAGED;
    }
    return 1;
}

/* Fixed-step-safe timer update; never advances more than 100 ms per call. */
int aether_vehicle_damage_update(AetherVehicleDamage *v, float dt)
{
    if (!v || v->state > AETHER_VEHICLE_EXPLODED ||
        !(v->health >= 0.0f) || v->health > AETHER_VEHICLE_MAX_HEALTH)
        return 0;
    if (!(dt >= 0.0f)) dt = 0.0f;
    if (dt > AETHER_VEHICLE_MAX_DELTA) dt = AETHER_VEHICLE_MAX_DELTA;
    if (!(v->hit_cooldown >= 0.0f) || v->hit_cooldown > 10.0f)
        v->hit_cooldown = 0.0f;
    if (!(v->explosion_timer >= 0.0f) || v->explosion_timer > 10.0f)
        v->explosion_timer = 0.0f;
    if (v->hit_cooldown > 0.0f) {
        v->hit_cooldown -= dt;
        if (v->hit_cooldown < 0.0f) v->hit_cooldown = 0.0f;
    }
    if (v->state == AETHER_VEHICLE_DISABLED) {
        v->explosion_timer -= dt;
        if (v->explosion_timer <= 0.0f) {
            v->explosion_timer = 0.0f;
            v->state = AETHER_VEHICLE_EXPLODED;
            return 1;
        }
    }
    return 0;
}

int aether_vehicle_can_drive(const AetherVehicleDamage *v)
{
    return vehicle_state_health_valid(v) && v->state < AETHER_VEHICLE_DISABLED;
}

void aether_vehicle_damage_reset(AetherVehicleDamage *v)
{
    aether_vehicle_damage_init(v);
}

/* Repair is atomic: reject invalid state or insufficient funds before mutation. */
int aether_vehicle_repair(AetherVehicleDamage *v,u32 *credits,u32 cost)
{
    if(!v||!credits||cost==0u||!vehicle_state_health_valid(v)||
       v->state==AETHER_VEHICLE_INTACT||*credits<cost)return 0;
    *credits-=cost;
    aether_vehicle_damage_reset(v);
    return 1;
}

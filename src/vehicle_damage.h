#ifndef AETHER_VEHICLE_DAMAGE_H
#define AETHER_VEHICLE_DAMAGE_H
#include <tamtypes.h>

typedef enum {
    AETHER_VEHICLE_INTACT = 0,
    AETHER_VEHICLE_DAMAGED = 1,
    AETHER_VEHICLE_DISABLED = 2,
    AETHER_VEHICLE_EXPLODED = 3
} AetherVehicleDamageState;

typedef struct {
    float health;
    float explosion_timer;
    float hit_cooldown;
    u8 state;
} AetherVehicleDamage;

void aether_vehicle_damage_init(AetherVehicleDamage *vehicle);
int aether_vehicle_damage_apply(AetherVehicleDamage *vehicle, float damage);
int aether_vehicle_damage_update(AetherVehicleDamage *vehicle, float delta_time);
int aether_vehicle_can_drive(const AetherVehicleDamage *vehicle);
void aether_vehicle_damage_reset(AetherVehicleDamage *vehicle);
int aether_vehicle_repair(AetherVehicleDamage *vehicle, u32 *credits, u32 cost);

#endif

#ifndef AETHER_COMMERCE_H
#define AETHER_COMMERCE_H
#include <tamtypes.h>
#define AETHER_CLOTHING_COUNT 16
#define AETHER_VEHICLE_COUNT 20
#define AETHER_HOME_COUNT 8
#define AETHER_NO_SELECTION 255
typedef struct { const char *name; const char *slot; u32 price; } AetherClothingDef;
typedef enum { AETHER_VEHICLE_CAR=0, AETHER_VEHICLE_MOTORCYCLE=1 } AetherVehicleType;
typedef struct { const char *name; u32 price; float speed; u8 handling; u8 type; u8 seats; } AetherVehicleDef;
typedef struct { const char *name; u32 price; u8 garage_slots; u8 prestige; } AetherHomeDef;
typedef struct {
    u32 credits;
    u32 last_rewarded_kill;
    u16 clothing_owned;
    u32 vehicles_owned;
    u8 homes_owned;
    u8 equipped_clothing;
    u8 selected_vehicle;
    u8 current_home;
    u8 garage_capacity;
    u8 menu_open;
} AetherCommerce;
void aether_commerce_init(AetherCommerce *state);
void aether_commerce_update_rewards(AetherCommerce *state,u32 total_kills);
int aether_commerce_buy_clothing(AetherCommerce *state,u8 item_id);
int aether_commerce_equip_clothing(AetherCommerce *state,u8 item_id);
int aether_commerce_buy_vehicle(AetherCommerce *state,u8 item_id);
int aether_commerce_select_vehicle(AetherCommerce *state,u8 item_id);
int aether_commerce_buy_home(AetherCommerce *state,u8 item_id);
int aether_commerce_set_home(AetherCommerce *state,u8 item_id);
void aether_commerce_mission_reward(AetherCommerce *state,u32 credits);
const AetherClothingDef *aether_commerce_clothing(u8 item_id);
const AetherVehicleDef *aether_commerce_vehicle(u8 item_id);
const AetherHomeDef *aether_commerce_home(u8 item_id);
#endif

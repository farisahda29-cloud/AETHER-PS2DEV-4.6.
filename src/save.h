#ifndef AETHER_SAVE_H
#define AETHER_SAVE_H
#include <tamtypes.h>
#include "appearance.h"
#include "relationship.h"
#include "economy.h"
#include "indonesia.h"

#define AETHER_SAVE_VERSION 6u
#define AETHER_SAVE_SIZE 160u

typedef struct {
    u32 mission_index;
    u32 total_kills;
    u32 credits;
    u16 clothing_owned;
    u32 vehicles_owned;
    u8 homes_owned;
    u8 equipped_clothing;
    u8 selected_vehicle;
    u8 current_home;
    u8 garage_capacity;
    float player_x;
    float player_y;
    float player_z;
    float health;
    float biomass;
    AetherAppearance appearance;
    AetherRelationshipSystem relationships;
    u8 avatar_active;
    u8 avatar_costume;
    u32 skill_unlocked_mask;
    AetherEconomy economy;
    AetherIndonesiaState indonesia;
    u8 vehicle_health;
    u8 vehicle_state;
    u8 campaign_complete;
    u8 mission_kill_progress;
} AetherSaveData;

/* Fixed-size, versioned save image. No pointers or compiler-dependent structs
 * are written to storage. Returns 1 on success and 0 for invalid input/data. */
int aether_save_encode(const AetherSaveData *data, u8 *out, u32 out_size);
int aether_save_decode(const u8 *image, u32 image_size, AetherSaveData *out);
u32 aether_save_checksum(const u8 *bytes, u32 length);

#endif

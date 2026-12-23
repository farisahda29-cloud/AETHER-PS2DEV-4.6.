#include "save.h"
#include "world.h"

#define SAVE_HEADER_SIZE 8u
#define SAVE_V4_SIZE 120u
#define SAVE_V4_CHECKSUM_OFFSET 116u
#define SAVE_CHECKSUM_OFFSET 156u
#define SAVE_MAGIC_0 'A'
#define SAVE_MAGIC_1 'E'
#define SAVE_MAGIC_2 'T'
#define SAVE_MAGIC_3 'H'

static void put_u16(u8 *p, u16 v)
{
    p[0] = (u8)(v & 0xFFu);
    p[1] = (u8)((v >> 8) & 0xFFu);
}
static void put_u32(u8 *p, u32 v)
{
    p[0] = (u8)(v & 0xFFu);
    p[1] = (u8)((v >> 8) & 0xFFu);
    p[2] = (u8)((v >> 16) & 0xFFu);
    p[3] = (u8)((v >> 24) & 0xFFu);
}
static u16 get_u16(const u8 *p)
{
    return (u16)((u16)p[0] | ((u16)p[1] << 8));
}
static u32 get_u32(const u8 *p)
{
    return (u32)p[0] | ((u32)p[1] << 8) |
           ((u32)p[2] << 16) | ((u32)p[3] << 24);
}
static void put_float(u8 *p, float value)
{
    union { float f; u32 u; } bits;
    bits.f = value;
    put_u32(p, bits.u);
}
static float get_float(const u8 *p)
{
    union { float f; u32 u; } bits;
    bits.u = get_u32(p);
    return bits.f;
}
static int valid(const AetherSaveData *d)
{
    if (!d || d->mission_index >= 50u) return 0;
    if (!aether_appearance_valid(&d->appearance)) return 0;
    if (d->relationships.public_reputation > 100u) return 0;
    {
        u32 i;
        for (i = 0u; i < AETHER_ROMANCE_NPC_COUNT; ++i) {
            const AetherRelationship *person = &d->relationships.people[i];
            if (person->available > 1u || person->consent_given > 1u ||
                person->affinity > 100u ||
                person->stage > AETHER_RELATIONSHIP_PARTNER ||
                (person->available && person->age < 18u)) return 0;
        }
    }
    if (d->equipped_clothing >= 16u) return 0;
    if (d->avatar_active > 1u || d->avatar_costume >= 8u) return 0;
    if (d->skill_unlocked_mask & 0xFF000000u) return 0;
    { u8 i; for (i=0u;i<AETHER_CITY_ASSET_COUNT;i++) if (d->economy.level[i] > AETHER_CITY_MAX_LEVEL) return 0; }
    if (d->indonesia.current_province != AETHER_ID_NO_PROVINCE && d->indonesia.current_province >= AETHER_ID_PROVINCE_COUNT) return 0;
    if (d->indonesia.discovered_mask_high & 0xFFFFFFC0u) return 0;
    if (d->selected_vehicle != 255u && d->selected_vehicle >= 20u) return 0;
    if (d->current_home != 255u && d->current_home >= 8u) return 0;
    if (d->garage_capacity == 0u) return 0;
    if (d->vehicle_health > 100u || d->vehicle_state > 3u || d->campaign_complete > 1u) return 0;
    if (d->mission_kill_progress > 5u || d->mission_kill_progress > d->total_kills) return 0;
    if ((d->vehicle_state >= 2u) != (d->vehicle_health == 0u)) return 0;
    if (d->player_x != d->player_x || d->player_y != d->player_y ||
        d->player_z != d->player_z || d->health != d->health ||
        d->biomass != d->biomass) return 0;
    if (d->player_x < -AETHER_WORLD_LIMIT || d->player_x > AETHER_WORLD_LIMIT) return 0;
    if (d->player_z < -AETHER_WORLD_LIMIT || d->player_z > AETHER_WORLD_LIMIT) return 0;
    if (d->player_y < 0.0f || d->player_y > 8.0f) return 0;
    if (d->health < 0.0f || d->health > 100.0f) return 0;
    if (d->biomass < 0.0f || d->biomass > 100.0f) return 0;
    return 1;
}

u32 aether_save_checksum(const u8 *bytes, u32 length)
{
    u32 hash = 2166136261u;
    u32 i;
    if (!bytes) return 0u;
    for (i = 0; i < length; ++i) {
        hash ^= bytes[i];
        hash *= 16777619u;
    }
    return hash;
}

int aether_save_encode(const AetherSaveData *d, u8 *out, u32 out_size)
{
    u32 clear_index;
    if (!out || out_size < AETHER_SAVE_SIZE || !valid(d)) return 0;
    for (clear_index=0u; clear_index<AETHER_SAVE_SIZE; ++clear_index) out[clear_index]=0u;
    out[0] = SAVE_MAGIC_0; out[1] = SAVE_MAGIC_1;
    out[2] = SAVE_MAGIC_2; out[3] = SAVE_MAGIC_3;
    put_u16(out + 4, (u16)AETHER_SAVE_VERSION);
    put_u16(out + 6, (u16)AETHER_SAVE_SIZE);
    put_u32(out + 8, d->mission_index);
    put_u32(out + 12, d->total_kills);
    put_u32(out + 16, d->credits);
    put_u16(out + 20, d->clothing_owned);
    put_u32(out + 22, d->vehicles_owned);
    out[26] = d->homes_owned;
    out[27] = d->equipped_clothing;
    out[28] = d->selected_vehicle;
    out[29] = d->current_home;
    out[30] = d->garage_capacity;
    out[31] = 0u;
    put_float(out + 32, d->player_x);
    put_float(out + 36, d->player_y);
    put_float(out + 40, d->player_z);
    put_float(out + 44, d->health);
    put_float(out + 48, d->biomass);
    out[52] = d->appearance.hair_style;
    out[53] = d->appearance.hair_color;
    out[54] = d->appearance.face_shape;
    out[55] = d->appearance.skin_tone;
    out[56] = d->appearance.body_build;
    out[57] = d->appearance.face_detail;
    out[58] = d->avatar_active; out[59] = d->avatar_costume;
    {
        u32 i;
        for (i = 0; i < AETHER_ROMANCE_NPC_COUNT; ++i) {
            const AetherRelationship *p = &d->relationships.people[i];
            u32 o = 60u + i * 6u;
            out[o] = p->age; out[o+1u] = p->available; out[o+2u] = p->affinity;
            out[o+3u] = p->stage; out[o+4u] = p->dates_completed; out[o+5u] = p->consent_given;
        }
    }
    put_u16(out + 108u, d->relationships.public_reputation);
    put_u16(out + 110u, d->relationships.dates_completed);
    out[112] = (u8)(d->skill_unlocked_mask & 0xFFu);
    out[113] = (u8)((d->skill_unlocked_mask >> 8) & 0xFFu);
    out[114] = (u8)((d->skill_unlocked_mask >> 16) & 0xFFu);
    out[115] = 0u;
    { u8 i; for (i=0u;i<AETHER_CITY_ASSET_COUNT;i++) out[116u+i]=d->economy.level[i]; }
    put_u32(out + 124u, d->economy.bank_balance);
    put_u32(out + 128u, d->economy.daily_income);
    put_u32(out + 132u, d->economy.day);
    out[136] = d->indonesia.current_province;
    out[137] = 0u; out[138] = 0u; out[139] = 0u;
    put_u32(out + 140u, d->indonesia.discovered_mask_low);
    put_u32(out + 144u, d->indonesia.discovered_mask_high);
    put_u32(out + 148u, d->indonesia.zone_generation);
    out[152] = d->vehicle_health;
    out[153] = d->vehicle_state;
    out[154] = d->campaign_complete;
    out[155] = d->mission_kill_progress;
    put_u32(out + SAVE_CHECKSUM_OFFSET, aether_save_checksum(out, SAVE_CHECKSUM_OFFSET));
    return 1;
}

int aether_save_decode(const u8 *image, u32 image_size, AetherSaveData *out)
{
    AetherSaveData d;
    /* Reject truncated headers before reading magic/version bytes. */
    if (!image || !out || image_size < SAVE_HEADER_SIZE) return 0;
    if (image[0] != SAVE_MAGIC_0 || image[1] != SAVE_MAGIC_1 ||
        image[2] != SAVE_MAGIC_2 || image[3] != SAVE_MAGIC_3) return 0;

    /* Migrate the previous 64-byte v2 image without losing campaign progress. */
    if (image_size == 64u && get_u16(image + 4) == 2u &&
        get_u16(image + 6) == 64u) {
        u32 i;
        if (get_u32(image + 60u) != aether_save_checksum(image, 60u)) return 0;
        d.mission_index = get_u32(image + 8);
        d.total_kills = get_u32(image + 12);
        d.credits = get_u32(image + 16);
        d.clothing_owned = get_u16(image + 20);
        d.vehicles_owned = get_u32(image + 22);
        d.homes_owned = image[26];
        d.equipped_clothing = image[27];
        d.selected_vehicle = image[28];
        d.current_home = image[29];
        d.garage_capacity = image[30];
        d.player_x = get_float(image + 32);
        d.player_y = get_float(image + 36);
        d.player_z = get_float(image + 40);
        d.health = get_float(image + 44);
        d.biomass = get_float(image + 48);
        d.appearance.hair_style = image[52];
        d.appearance.hair_color = image[53];
        d.appearance.face_shape = image[54];
        d.appearance.skin_tone = image[55];
        d.appearance.body_build = image[56];
        d.appearance.face_detail = image[57];
        d.avatar_active = 0u; d.avatar_costume = 0u; d.skill_unlocked_mask = 1u;
        d.vehicle_health = 100u;
        d.vehicle_state = 0u;
        d.campaign_complete = 0u;
        d.mission_kill_progress = 0u;
        aether_economy_init(&d.economy);
        aether_indonesia_init(&d.indonesia);
        aether_relationship_init(&d.relationships);
        for (i = 0; i < AETHER_ROMANCE_NPC_COUNT; ++i)
            (void)aether_relationship_register(&d.relationships, (u8)i, (u8)(21u + i));
        if (!valid(&d)) return 0;
        *out = d;
        return 1;
    }

    {
        u16 version = get_u16(image + 4);
        if (version == 6u || version == 5u) {
            if (image_size != AETHER_SAVE_SIZE || get_u16(image + 6) != AETHER_SAVE_SIZE ||
                get_u32(image + SAVE_CHECKSUM_OFFSET) != aether_save_checksum(image, SAVE_CHECKSUM_OFFSET)) return 0;
        } else if ((version == 3u || version == 4u) && image_size == SAVE_V4_SIZE &&
                   get_u16(image + 6) == SAVE_V4_SIZE) {
            if (get_u32(image + SAVE_V4_CHECKSUM_OFFSET) != aether_save_checksum(image, SAVE_V4_CHECKSUM_OFFSET)) return 0;
        } else return 0;
    }
    d.mission_index = get_u32(image + 8);
    d.total_kills = get_u32(image + 12);
    d.credits = get_u32(image + 16);
    d.clothing_owned = get_u16(image + 20);
    d.vehicles_owned = get_u32(image + 22);
    d.homes_owned = image[26];
    d.equipped_clothing = image[27];
    d.selected_vehicle = image[28];
    d.current_home = image[29];
    d.garage_capacity = image[30];
    d.player_x = get_float(image + 32);
    d.player_y = get_float(image + 36);
    d.player_z = get_float(image + 40);
    d.health = get_float(image + 44);
    d.biomass = get_float(image + 48);
    d.appearance.hair_style = image[52];
    d.appearance.hair_color = image[53];
    d.appearance.face_shape = image[54];
    d.appearance.skin_tone = image[55];
    d.appearance.body_build = image[56];
    d.appearance.face_detail = image[57];
    if (get_u16(image + 4) >= 4u) {
        d.avatar_active = image[58]; d.avatar_costume = image[59];
        d.skill_unlocked_mask = (u32)image[112] | ((u32)image[113] << 8) | ((u32)image[114] << 16);
    } else { d.avatar_active = 0u; d.avatar_costume = 0u; d.skill_unlocked_mask = 1u; }
    aether_economy_init(&d.economy);
    aether_indonesia_init(&d.indonesia);
    if (get_u16(image + 4) >= 5u) {
        u8 i;
        for (i=0u;i<AETHER_CITY_ASSET_COUNT;i++) d.economy.level[i]=image[116u+i];
        d.economy.bank_balance=get_u32(image+124u);
        d.economy.daily_income=get_u32(image+128u);
        d.economy.day=get_u32(image+132u);
        d.indonesia.current_province=image[136];
        d.indonesia.discovered_mask_low=get_u32(image+140u);
        d.indonesia.discovered_mask_high=get_u32(image+144u);
        d.indonesia.zone_generation=get_u32(image+148u);
        if (get_u16(image + 4) >= 6u) {
            d.vehicle_health = image[152];
            d.vehicle_state = image[153];
            d.campaign_complete = image[154];
            d.mission_kill_progress = image[155];
        } else {
            d.vehicle_health = 100u;
            d.vehicle_state = 0u;
            d.campaign_complete = 0u;
            d.mission_kill_progress = 0u;
        }
    } else {
        d.vehicle_health = 100u;
        d.vehicle_state = 0u;
        d.campaign_complete = 0u;
        d.mission_kill_progress = 0u;
    }
    {
        u32 i;
        aether_relationship_init(&d.relationships);
        for (i = 0; i < AETHER_ROMANCE_NPC_COUNT; ++i) {
            AetherRelationship *p = &d.relationships.people[i];
            u32 o = 60u + i * 6u;
            p->age = image[o]; p->available = image[o+1u]; p->affinity = image[o+2u];
            p->stage = image[o+3u]; p->dates_completed = image[o+4u]; p->consent_given = image[o+5u];
            if (p->available > 1u || p->consent_given > 1u || p->affinity > 100u ||
                p->stage > AETHER_RELATIONSHIP_PARTNER || (p->available && p->age < 18u)) return 0;
        }
        d.relationships.public_reputation = get_u16(image + 108u);
        d.relationships.dates_completed = get_u16(image + 110u);
    }
    if (!valid(&d)) return 0;
    *out = d;
    return 1;
}

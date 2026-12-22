#include "appearance.h"

void aether_appearance_default(AetherAppearance *a)
{
    if (!a) return;
    a->hair_style = 0u;
    a->hair_color = 0u;
    a->face_shape = 0u;
    a->skin_tone = 2u;
    a->body_build = 2u;
    a->face_detail = 0u;
}

int aether_appearance_valid(const AetherAppearance *a)
{
    return a && a->hair_style < AETHER_HAIR_STYLE_COUNT &&
           a->hair_color < AETHER_HAIR_COLOR_COUNT &&
           a->face_shape < AETHER_FACE_SHAPE_COUNT &&
           a->skin_tone < 6u && a->body_build < AETHER_BODY_BUILD_COUNT &&
           a->face_detail < 4u;
}

int aether_appearance_set_hair(AetherAppearance *a, u8 v)
{
    if (!a || v >= AETHER_HAIR_STYLE_COUNT) return 0;
    a->hair_style = v; return 1;
}
int aether_appearance_set_hair_color(AetherAppearance *a, u8 v)
{
    if (!a || v >= AETHER_HAIR_COLOR_COUNT) return 0;
    a->hair_color = v; return 1;
}
int aether_appearance_set_face(AetherAppearance *a, u8 shape, u8 detail)
{
    if (!a || shape >= AETHER_FACE_SHAPE_COUNT || detail >= 4u) return 0;
    a->face_shape = shape; a->face_detail = detail; return 1;
}
int aether_appearance_set_skin(AetherAppearance *a, u8 tone)
{
    if (!a || tone >= 6u) return 0;
    a->skin_tone = tone; return 1;
}
int aether_appearance_set_body(AetherAppearance *a, u8 build)
{
    if (!a || build >= AETHER_BODY_BUILD_COUNT) return 0;
    a->body_build = build; return 1;
}

u32 aether_salon_price(AetherSalonService service)
{
    static const u32 prices[5] = {180u, 260u, 420u, 500u, 350u};
    return (u32)service < 5u ? prices[(u32)service] : 0xFFFFFFFFu;
}

int aether_salon_apply(AetherAppearance *a, u32 *credits,
                       AetherSalonService service, u8 value_a, u8 value_b)
{
    u32 price;
    AetherAppearance next;
    if (!a || !credits || (u32)service >= 5u) return 0;
    price = aether_salon_price(service);
    if (*credits < price) return 0;
    next = *a;
    switch (service) {
    case AETHER_SALON_HAIRCUT:
        if (!aether_appearance_set_hair(&next, value_a)) return 0;
        break;
    case AETHER_SALON_DYE:
        if (!aether_appearance_set_hair_color(&next, value_a)) return 0;
        break;
    case AETHER_SALON_FACE:
        if (!aether_appearance_set_face(&next, value_a, value_b)) return 0;
        break;
    case AETHER_SALON_BODY:
        if (!aether_appearance_set_body(&next, value_a)) return 0;
        break;
    case AETHER_SALON_SKIN:
        if (!aether_appearance_set_skin(&next, value_a)) return 0;
        break;
    default: return 0;
    }
    *a = next;
    *credits -= price;
    return 1;
}

void aether_appearance_save_preset(const AetherAppearance *a,
                                   AetherAppearance presets[AETHER_APPEARANCE_PRESET_COUNT],
                                   u8 slot)
{
    if (aether_appearance_valid(a) && presets &&
        slot < AETHER_APPEARANCE_PRESET_COUNT) presets[slot] = *a;
}
int aether_appearance_load_preset(AetherAppearance *a,
                                  const AetherAppearance presets[AETHER_APPEARANCE_PRESET_COUNT],
                                  u8 slot)
{
    if (!a || !presets || slot >= AETHER_APPEARANCE_PRESET_COUNT ||
        !aether_appearance_valid(&presets[slot])) return 0;
    *a = presets[slot];
    return 1;
}

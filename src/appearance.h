#ifndef AETHER_APPEARANCE_H
#define AETHER_APPEARANCE_H
#include <tamtypes.h>

#define AETHER_HAIR_STYLE_COUNT 12u
#define AETHER_HAIR_COLOR_COUNT 8u
#define AETHER_FACE_SHAPE_COUNT 6u
#define AETHER_BODY_BUILD_COUNT 5u
#define AETHER_APPEARANCE_PRESET_COUNT 3u

typedef struct {
    u8 hair_style;
    u8 hair_color;
    u8 face_shape;
    u8 skin_tone;
    u8 body_build;
    u8 face_detail;
} AetherAppearance;

typedef enum {
    AETHER_SALON_HAIRCUT = 0,
    AETHER_SALON_DYE = 1,
    AETHER_SALON_FACE = 2,
    AETHER_SALON_BODY = 3,
    AETHER_SALON_SKIN = 4
} AetherSalonService;

void aether_appearance_default(AetherAppearance *appearance);
int aether_appearance_valid(const AetherAppearance *appearance);
int aether_appearance_set_hair(AetherAppearance *appearance, u8 style);
int aether_appearance_set_hair_color(AetherAppearance *appearance, u8 color);
int aether_appearance_set_face(AetherAppearance *appearance, u8 shape, u8 detail);
int aether_appearance_set_skin(AetherAppearance *appearance, u8 tone);
int aether_appearance_set_body(AetherAppearance *appearance, u8 build);
u32 aether_salon_price(AetherSalonService service);
int aether_salon_apply(AetherAppearance *appearance, u32 *credits,
                       AetherSalonService service, u8 value_a, u8 value_b);
void aether_appearance_save_preset(const AetherAppearance *appearance,
                                   AetherAppearance presets[AETHER_APPEARANCE_PRESET_COUNT],
                                   u8 slot);
int aether_appearance_load_preset(AetherAppearance *appearance,
                                  const AetherAppearance presets[AETHER_APPEARANCE_PRESET_COUNT],
                                  u8 slot);
#endif

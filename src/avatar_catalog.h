#ifndef AETHER_AVATAR_CATALOG_H
#define AETHER_AVATAR_CATALOG_H
#include <tamtypes.h>
#define AETHER_AVATAR_COSTUME_COUNT 8u
typedef struct { u32 primary, secondary, glow, hair; } AetherAvatarPalette;
AetherAvatarPalette aether_avatar_palette(u8 costume);
#endif

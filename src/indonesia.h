#ifndef AETHER_INDONESIA_H
#define AETHER_INDONESIA_H
#include <tamtypes.h>
#define AETHER_ID_PROVINCE_COUNT 38u
#define AETHER_ID_REGION_COUNT 7u
#define AETHER_ID_NO_PROVINCE 255u
typedef enum { AETHER_ID_SUMATRA=0, AETHER_ID_JAVA, AETHER_ID_KALIMANTAN, AETHER_ID_SULAWESI, AETHER_ID_BALI_NUSA, AETHER_ID_MALUKU, AETHER_ID_PAPUA } AetherIndonesiaRegion;
typedef struct { u8 id; u8 region; const char *province; const char *capital; const char *signature_location; s16 map_x; s16 map_y; } AetherIndonesiaProvince;
typedef struct { u8 current_province; u32 discovered_mask_low;
    u32 discovered_mask_high; u32 zone_generation; } AetherIndonesiaState;
void aether_indonesia_init(AetherIndonesiaState *state);
u32 aether_indonesia_province_count(void);
const AetherIndonesiaProvince *aether_indonesia_province(u8 id);
const AetherIndonesiaProvince *aether_indonesia_find(const char *province_name);
int aether_indonesia_enter(AetherIndonesiaState *state, u8 province_id);
int aether_indonesia_is_discovered(const AetherIndonesiaState *state, u8 province_id);
u32 aether_indonesia_discovered_count(const AetherIndonesiaState *state);
const char *aether_indonesia_region_name(u8 region_id);
#endif

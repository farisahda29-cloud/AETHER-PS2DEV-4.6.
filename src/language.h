#ifndef AETHER_LANGUAGE_H
#define AETHER_LANGUAGE_H
#include <tamtypes.h>
#define AETHER_LANGUAGE_INDONESIAN 0
#define AETHER_LANGUAGE_ENGLISH 1
typedef struct { u8 current; u8 changed; } AetherLanguage;
void aether_language_init(AetherLanguage *language);
void aether_language_toggle(AetherLanguage *language);
const char *aether_language_name(const AetherLanguage *language);
const char *aether_language_mission_title(u32 mission_index, const AetherLanguage *language);
const char *aether_language_mission_briefing(u32 mission_index, const AetherLanguage *language);
const char *aether_language_hud(const AetherLanguage *language, u8 key);
#endif

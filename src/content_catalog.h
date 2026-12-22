#ifndef AETHER_CONTENT_CATALOG_H
#define AETHER_CONTENT_CATALOG_H
#include <tamtypes.h>
typedef enum {
 AETHER_CONTENT_CHARACTER=0, AETHER_CONTENT_COSTUME=1,
 AETHER_CONTENT_ACTIVITY=2, AETHER_CONTENT_ENEMY=3,
 AETHER_CONTENT_SKILL=4, AETHER_CONTENT_REWARD=5,
 AETHER_CONTENT_WORLD_EVENT=6, AETHER_CONTENT_CATEGORY_COUNT=7
} AetherContentCategory;
typedef struct { const char *name; u8 category; u8 id; } AetherContentItem;
#define AETHER_CONTENT_TOTAL 248u
u16 aether_content_count(AetherContentCategory category);
const AetherContentItem *aether_content_get(AetherContentCategory category,u16 id);
u16 aether_content_total(void);
#endif

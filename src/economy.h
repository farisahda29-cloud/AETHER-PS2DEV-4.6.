#ifndef AETHER_ECONOMY_H
#define AETHER_ECONOMY_H
#include <tamtypes.h>
#define AETHER_CITY_ASSET_COUNT 8
#define AETHER_CITY_MAX_LEVEL 3
typedef struct { const char *name; u32 renovation_cost[AETHER_CITY_MAX_LEVEL]; u32 daily_income[AETHER_CITY_MAX_LEVEL]; } AetherCityAssetDef;
typedef struct {
 u8 level[AETHER_CITY_ASSET_COUNT];
 u32 bank_balance;
 u32 daily_income;
 u32 day;
} AetherEconomy;
void aether_economy_init(AetherEconomy *state);
const AetherCityAssetDef *aether_economy_asset(u8 id);
u32 aether_economy_upgrade_cost(u8 id,u8 current_level);
int aether_economy_renovate(AetherEconomy *state,u32 *wallet,u8 id);
u32 aether_economy_collect_bank(AetherEconomy *state,u32 *wallet);
void aether_economy_advance_day(AetherEconomy *state);
u32 aether_economy_property_rent(u8 homes_owned);
#endif

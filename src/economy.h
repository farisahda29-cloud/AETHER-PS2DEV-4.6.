#ifndef AETHER_ECONOMY_H
#define AETHER_ECONOMY_H
#include <tamtypes.h>
#define AETHER_BUSINESS_COUNT 4
#define AETHER_BOND_COUNT 3
typedef struct { const char *name; u32 price; u32 daily_income; } AetherBusinessDef;
typedef struct { const char *name; u32 minimum; u16 payout_percent; u8 days; } AetherBondDef;
typedef struct {
    u32 business_owned;
    u32 bond_active;
    u32 bond_principal[AETHER_BOND_COUNT];
    u32 bond_days_left[AETHER_BOND_COUNT];
    u32 passive_credits;
    u32 day;
    u32 market_tick;
} AetherEconomy;
void aether_economy_init(AetherEconomy *state);
const AetherBusinessDef *aether_economy_business(u8 id);
const AetherBondDef *aether_economy_bond(u8 id);
int aether_economy_buy_business(AetherEconomy *state, u32 *wallet, u8 id);
int aether_economy_buy_bond(AetherEconomy *state, u32 *wallet, u8 id);
void aether_economy_advance_day(AetherEconomy *state, u32 *wallet);
u32 aether_economy_collect_income(AetherEconomy *state, u32 *wallet);
u32 aether_economy_property_rent(u8 homes_owned);
#endif

#include "economy.h"
static const AetherCityAssetDef s_assets[AETHER_CITY_ASSET_COUNT] = {
 {"Blacksmith", {2500u,5000u,9000u}, {180u,420u,780u}},
 {"Tailor", {2200u,4600u,8500u}, {160u,390u,720u}},
 {"Doctor", {3000u,6200u,11000u}, {220u,520u,950u}},
 {"Food Market", {1800u,3800u,7000u}, {140u,340u,630u}},
 {"Garage", {4200u,8000u,14500u}, {300u,680u,1250u}},
 {"Courier Office", {3500u,7200u,13000u}, {260u,610u,1120u}},
 {"Bio-Tech Lab", {6500u,12500u,22000u}, {480u,1050u,1900u}},
 {"Entertainment Hall", {5000u,9800u,17500u}, {380u,850u,1550u}}
};
static u32 safe_add(u32 a,u32 b){return 0xFFFFFFFFu-a<b?0xFFFFFFFFu:a+b;}
void aether_economy_init(AetherEconomy *s)
{
 u8 i;if(!s)return;
 for(i=0;i<AETHER_CITY_ASSET_COUNT;i++)s->level[i]=0u;
 s->bank_balance=0u;s->daily_income=0u;s->day=0u;
}
const AetherCityAssetDef *aether_economy_asset(u8 id){return id<AETHER_CITY_ASSET_COUNT?&s_assets[id]:0;}
u32 aether_economy_upgrade_cost(u8 id,u8 level)
{
 if(id>=AETHER_CITY_ASSET_COUNT||level>=AETHER_CITY_MAX_LEVEL)return 0u;
 return s_assets[id].renovation_cost[level];
}
int aether_economy_renovate(AetherEconomy *s,u32 *wallet,u8 id)
{
 u8 level;u32 cost;
 if(!s||!wallet||id>=AETHER_CITY_ASSET_COUNT)return 0;
 level=s->level[id];if(level>=AETHER_CITY_MAX_LEVEL)return 0;
 cost=aether_economy_upgrade_cost(id,level);if(*wallet<cost)return 0;
 *wallet-=cost;s->level[id]=(u8)(level+1u);return 1;
}
u32 aether_economy_collect_bank(AetherEconomy *s,u32 *wallet)
{
 u32 room, amount;
 if(!s||!wallet)return 0u;
 room=0xFFFFFFFFu-*wallet;
 amount=s->bank_balance<room?s->bank_balance:room;
 *wallet+=amount;
 s->bank_balance-=amount;
 return amount;
}
void aether_economy_advance_day(AetherEconomy *s)
{
 u8 i;u32 income=0u;if(!s)return;
 if(s->day<0xFFFFFFFFu)s->day++;
 for(i=0;i<AETHER_CITY_ASSET_COUNT;i++) {
  /* A corrupted level must never index beyond the authored income table. */
  if(s->level[i]>AETHER_CITY_MAX_LEVEL)s->level[i]=0u;
  if(s->level[i]>0u)
   income=safe_add(income,s_assets[i].daily_income[s->level[i]-1u]);
 }
 s->daily_income=income;s->bank_balance=safe_add(s->bank_balance,income);
}
u32 aether_economy_property_rent(u8 homes){return (u32)homes*90u;}

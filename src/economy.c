#include "economy.h"
static const AetherBusinessDef s_business[AETHER_BUSINESS_COUNT] = {
 {"Veyra Courier Network", 9000u, 420u},
 {"Eden Street Cafe", 15000u, 760u},
 {"Ironhaven Auto Workshop", 26000u, 1350u},
 {"Meridian Bio-Tech Lab", 48000u, 2450u}
};
static const AetherBondDef s_bonds[AETHER_BOND_COUNT] = {
 {"City Infrastructure Bond", 3000u, 108u, 3u},
 {"Meridian Energy Bond", 10000u, 112u, 5u},
 {"Veyra Development Bond", 25000u, 118u, 8u}
};
static u32 clamp_add(u32 a,u32 b){return (0xFFFFFFFFu-a<b)?0xFFFFFFFFu:a+b;}
void aether_economy_init(AetherEconomy *s)
{
 u8 i; if(!s)return;
 s->business_owned=0u;s->bond_active=0u;s->passive_credits=0u;s->day=0u;s->market_tick=0u;
 for(i=0;i<AETHER_BOND_COUNT;i++){s->bond_principal[i]=0u;s->bond_days_left[i]=0u;}
}
const AetherBusinessDef *aether_economy_business(u8 id){return id<AETHER_BUSINESS_COUNT?&s_business[id]:0;}
const AetherBondDef *aether_economy_bond(u8 id){return id<AETHER_BOND_COUNT?&s_bonds[id]:0;}
int aether_economy_buy_business(AetherEconomy *s,u32 *wallet,u8 id)
{
 const AetherBusinessDef *d;
 if(!s||!wallet||id>=AETHER_BUSINESS_COUNT)return 0;
 if(s->business_owned&(1u<<id))return 1;
 d=&s_business[id];if(*wallet<d->price)return 0;
 *wallet-=d->price;s->business_owned|=1u<<id;return 1;
}
int aether_economy_buy_bond(AetherEconomy *s,u32 *wallet,u8 id)
{
 const AetherBondDef *d;
 if(!s||!wallet||id>=AETHER_BOND_COUNT)return 0;
 if(s->bond_active&(1u<<id))return 0;
 d=&s_bonds[id];if(*wallet<d->minimum)return 0;
 *wallet-=d->minimum;s->bond_principal[id]=d->minimum;
 s->bond_days_left[id]=d->days;s->bond_active|=1u<<id;return 1;
}
u32 aether_economy_property_rent(u8 homes)
{
 return (u32)homes*90u;
}
u32 aether_economy_collect_income(AetherEconomy *s,u32 *wallet)
{
 u8 i;u32 income=0u;
 if(!s||!wallet)return 0u;
 for(i=0;i<AETHER_BUSINESS_COUNT;i++)if(s->business_owned&(1u<<i))income=clamp_add(income,s_business[i].daily_income);
 s->passive_credits=income;*wallet=clamp_add(*wallet,income);return income;
}
void aether_economy_advance_day(AetherEconomy *s,u32 *wallet)
{
 u8 i;if(!s||!wallet)return;s->day++;
 (void)aether_economy_collect_income(s,wallet);
 for(i=0;i<AETHER_BOND_COUNT;i++)if(s->bond_active&(1u<<i)){
  if(s->bond_days_left[i]>0u)s->bond_days_left[i]--;
  if(s->bond_days_left[i]==0u){
   u32 principal=s->bond_principal[i];
   u32 payout=principal+(principal*(u32)s_bonds[i].payout_percent)/100u;
   *wallet=clamp_add(*wallet,payout);s->bond_principal[i]=0u;
   s->bond_active&=~(1u<<i);
  }
 }
}

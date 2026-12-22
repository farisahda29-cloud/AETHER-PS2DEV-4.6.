#include "regions.h"
static const AetherRegionDef s_regions[AETHER_REGION_COUNT]={
 {"Veyra Central","Dense skyline and sealed outbreak streets",1},
 {"Eden Quarter","Residential refuge and hospital district",2},
 {"Ironhaven","Industrial port and military yards",3},
 {"Meridian Complex","Covert laboratories and signal towers",4},
 {"The Hollow Depths","Underground nests and living architecture",5}
};
void aether_regions_init(AetherRegionState *s){s->current_region=0;s->region_changed=1;}
void aether_regions_update(AetherRegionState *s,u32 mission)
{
 u8 region=(u8)(mission/10u);
 if(region>=AETHER_REGION_COUNT)region=AETHER_REGION_COUNT-1;
 s->region_changed=(u8)(region!=s->current_region);
 s->current_region=region;
}
const AetherRegionDef *aether_region_get(u8 id){return id<AETHER_REGION_COUNT?&s_regions[id]:0;}

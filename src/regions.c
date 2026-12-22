#include "regions.h"
static const AetherRegionDef s_regions[AETHER_REGION_COUNT]={
 {"Veyra Central","Dense skyline and sealed outbreak streets",1},
 {"Eden Quarter","Residential refuge and hospital district",2},
 {"Ironhaven","Industrial port and military yards",3},
 {"Meridian Complex","Covert laboratories and signal towers",4},
 {"The Hollow Depths","Underground nests and living architecture",5}
};
void aether_regions_init(AetherRegionState *s)
{
 if(!s)return;
 s->current_region=0;
 s->region_changed=1;
}
void aether_regions_update(AetherRegionState *s,u32 mission)
{
 u32 region;
 if(!s)return;
 region=mission/10u;
 if(region>=AETHER_REGION_COUNT)region=AETHER_REGION_COUNT-1u;
 s->region_changed=(u8)(region!=(u32)s->current_region);
 s->current_region=(u8)region;
}
const AetherRegionDef *aether_region_get(u8 id){return id<AETHER_REGION_COUNT?&s_regions[id]:0;}

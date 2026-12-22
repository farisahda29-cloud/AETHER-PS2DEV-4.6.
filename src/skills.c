#include "skills.h"
static const AetherSkillDef s_skills[AETHER_SKILL_COUNT] = {
 {"Bio-Blade","Blade",1,0},
 {"Twin Edge","Blade",2,6},
 {"Tendril Shock","Tendril",1,3},
 {"Multi-Tendril","Tendril",3,18},
 {"Bio-Hammer","Heavy",2,10},
 {"Ground Breaker","Heavy",3,24},
 {"Apex Armor","Armor",2,12},
 {"Rapid Regeneration","Armor",3,20},
 {"Super Sprint","Mobility",1,0},
 {"Wall Runner","Mobility",2,5},
 {"Glide Control","Mobility",2,8},
 {"Predator Instinct","Evolution",3,30},
 {"Tendril Reach I","Tendril",2,12},
 {"Tendril Reach II","Tendril",3,28},
 {"Blade Flurry","Blade",3,32},
 {"Hammer Shockwave","Heavy",4,40},
 {"Air Dash","Mobility",2,16},
 {"Parkour Flow","Mobility",3,24},
 {"DNA Swing Momentum","Traversal",3,36},
 {"Swing Launch","Traversal",4,48},
 {"Biomass Siphon","Evolution",2,14},
 {"Hunter Sense","Evolution",3,26},
 {"Apex Surge","Evolution",4,55},
 {"Neural Overdrive","AETHER",5,80}
};
void aether_skills_init(AetherSkillState *s)
{
 if(!s)return;
 s->total_kills=0; s->skill_points=0; s->unlocked_mask=1u;
}
void aether_skills_update(AetherSkillState *s,u32 kills)
{
 u32 earned=kills/5u, spent=0, available, i;
 if(!s)return;
 s->total_kills=kills;
 for(i=0;i<AETHER_SKILL_COUNT;i++) if(s->unlocked_mask&(1u<<i)) spent+=s_skills[i].cost;
 available=earned>spent?earned-spent:0u;
 /* Skill points are stored in u16; saturate instead of wrapping at high kill counts. */
 s->skill_points=(u16)(available>0xFFFFu?0xFFFFu:available);
}
int aether_skills_unlock(AetherSkillState *s,u8 id)
{
 const AetherSkillDef *d;
 if(!s||id>=AETHER_SKILL_COUNT) return 0;
 d=&s_skills[id];
 if(s->unlocked_mask&(1u<<id)) return 1;
 if(s->total_kills<d->required_kills || s->skill_points<d->cost) return 0;
 s->unlocked_mask|=(1u<<id);
 aether_skills_update(s,s->total_kills);
 return 1;
}
const AetherSkillDef *aether_skills_get(u8 id)
{
 return id<AETHER_SKILL_COUNT?&s_skills[id]:0;
}

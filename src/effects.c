#include "effects.h"
static float clampf(float v,float lo,float hi){if(v<lo)return lo;if(v>hi)return hi;return v;}
static int finite_bounded(float v,float limit){return v==v&&v<=limit&&v>=-limit;}
static void increment_saturated(u32 *counter){if(counter&&*counter<0xFFFFFFFFu)(*counter)++;}
void aether_effects_init(AetherEffects *e){u32 i;if(!e)return;for(i=0;i<AETHER_EFFECT_CAPACITY;i++)e->items[i].active=0;e->dropped_visuals=0;e->merged_visuals=0;e->cursor=0;e->update_cursor=0;}
int aether_effects_spawn(AetherEffects *e,AetherEffectType type,float x,float y,float z,float vx,float vy,float vz,float life,float size){
 u32 n;int slot=-1;if(!e||(int)type<(int)AETHER_EFFECT_FLASH||(int)type>(int)AETHER_EFFECT_DEBRIS||life!=life||size!=size||life<=0.0f||size<=0.0f)return 0;
 if(!finite_bounded(x,4096.0f)||!finite_bounded(y,4096.0f)||!finite_bounded(z,4096.0f)||!finite_bounded(vx,256.0f)||!finite_bounded(vy,256.0f)||!finite_bounded(vz,256.0f))return 0;
 life=clampf(life,0.02f,AETHER_EFFECT_LIFETIME_MAX);size=clampf(size,0.25f,4.0f);
 for(n=0;n<AETHER_EFFECT_CAPACITY;n++){u32 k=((u32)e->cursor+n)%AETHER_EFFECT_CAPACITY;if(!e->items[k].active){slot=(int)k;break;}}
 if(slot<0){for(n=0;n<AETHER_EFFECT_CAPACITY;n++){AetherEffect *p=&e->items[n];float dx,dy,dz,d2;if(!p->active||p->type!=(u8)type)continue;dx=p->x-x;dy=p->y-y;dz=p->z-z;d2=dx*dx+dy*dy+dz*dz;if(d2<=16.0f){p->lifetime=clampf(p->lifetime+life*0.25f,0.02f,AETHER_EFFECT_LIFETIME_MAX);p->size=clampf(p->size+size*0.15f,0.25f,4.0f);increment_saturated(&e->merged_visuals);return 1;}}increment_saturated(&e->dropped_visuals);return 0;}
 {AetherEffect *p=&e->items[slot];p->x=x;p->y=y;p->z=z;p->vx=vx;p->vy=vy;p->vz=vz;p->age=0;p->pending_dt=0.0f;p->lifetime=life;p->size=size;p->type=(u8)type;p->active=1;}
 e->cursor=(u8)(((u32)slot+1u)%AETHER_EFFECT_CAPACITY);return 1;
}
void aether_effects_burst(AetherEffects *e,float x,float y,float z){
 static const float v[8][3]={{-2,3.2f,0},{2,3.6f,0},{0,4,-2},{0,2.8f,2},{-1.4f,2.2f,-1.4f},{1.4f,2.5f,1.4f},{-2.2f,1.8f,1},{2.2f,1.9f,-1}};
 u32 i;if(!e)return;(void)aether_effects_spawn(e,AETHER_EFFECT_FLASH,x,y,z,0,0,0,0.18f,2.4f);
 for(i=0;i<8;i++)(void)aether_effects_spawn(e,AETHER_EFFECT_DEBRIS,x,y,z,v[i][0],v[i][1],v[i][2],0.65f+(float)(i%3u)*0.12f,0.65f);
 (void)aether_effects_spawn(e,AETHER_EFFECT_SMOKE,x,y+0.2f,z,0,0.8f,0,1.8f,1.2f);
}
void aether_effects_update(AetherEffects *e,float dt){
 u32 i,slot;
 if(!e)return;
 if(!(dt>=0.0f))dt=0.0f;
 if(dt>0.1f)dt=0.1f;
 /* Accumulate elapsed time cheaply, then run physics for half the pool per frame. */
 for(i=0;i<AETHER_EFFECT_CAPACITY;i++){
  AetherEffect *p=&e->items[i];
  if(!p->active)continue;
  if(!finite_bounded(p->pending_dt,AETHER_EFFECT_LIFETIME_MAX)||p->pending_dt<0.0f){
   p->active=0;
   increment_saturated(&e->dropped_visuals);
   continue;
  }
  p->pending_dt=clampf(p->pending_dt+dt,0.0f,AETHER_EFFECT_LIFETIME_MAX);
 }
 for(i=0;i<(AETHER_EFFECT_CAPACITY/2u);i++){
  slot=((u32)e->update_cursor+i)%(u32)AETHER_EFFECT_CAPACITY;
  {
   AetherEffect *p=&e->items[slot];
   float step;
   if(!p->active)continue;
   if(p->type>(u8)AETHER_EFFECT_DEBRIS||!finite_bounded(p->x,4096.0f)||!finite_bounded(p->y,4096.0f)||!finite_bounded(p->z,4096.0f)||!finite_bounded(p->vx,256.0f)||!finite_bounded(p->vy,256.0f)||!finite_bounded(p->vz,256.0f)||!finite_bounded(p->age,AETHER_EFFECT_LIFETIME_MAX)||!finite_bounded(p->lifetime,AETHER_EFFECT_LIFETIME_MAX)||!finite_bounded(p->size,4.0f)||p->age<0.0f||p->lifetime<=0.0f||p->size<=0.0f){
    p->active=0;
    if(e->dropped_visuals<0xFFFFFFFFu)e->dropped_visuals++;
    continue;
   }
   step=p->pending_dt;
   p->pending_dt=0.0f;
   p->age+=step;
   if(p->age>=p->lifetime){p->active=0;continue;}
   p->x+=p->vx*step;p->y+=p->vy*step;p->z+=p->vz*step;
   if(p->type==AETHER_EFFECT_DEBRIS){p->vy-=9.8f*step;if(p->y<0){p->y=0;p->vy=0;p->vx*=0.55f;p->vz*=0.55f;}}
   else if(p->type==AETHER_EFFECT_SMOKE)p->size=clampf(p->size+0.22f*step,0.25f,4.0f);
  }
 }
 e->update_cursor=(u8)(((u32)e->update_cursor+(u32)(AETHER_EFFECT_CAPACITY/2u))%(u32)AETHER_EFFECT_CAPACITY);
}
u32 aether_effects_active_count(const AetherEffects *e){u32 i,n=0;if(!e)return 0;for(i=0;i<AETHER_EFFECT_CAPACITY;i++)if(e->items[i].active)n++;return n;}
const AetherEffect *aether_effects_get(const AetherEffects *e,u32 i){if(!e||i>=AETHER_EFFECT_CAPACITY)return 0;return &e->items[i];}

AetherEffectLod aether_effects_lod(const AetherEffect *p,float viewer_x,float viewer_y,float viewer_z){
 float dx,dy,dz,d2;
 if(!p||!p->active||!finite_bounded(viewer_x,4096.0f)||!finite_bounded(viewer_y,4096.0f)||!finite_bounded(viewer_z,4096.0f))return AETHER_EFFECT_LOD_CULLED;
 dx=p->x-viewer_x;dy=p->y-viewer_y;dz=p->z-viewer_z;d2=dx*dx+dy*dy+dz*dz;
 if(d2>900.0f)return AETHER_EFFECT_LOD_CULLED;
 if(d2>196.0f&&p->type==AETHER_EFFECT_DEBRIS)return AETHER_EFFECT_LOD_CULLED;
 return d2>196.0f?AETHER_EFFECT_LOD_CHEAP:AETHER_EFFECT_LOD_FULL;
}

int aether_effects_screen_visible(float x,float y,float width,float height,float margin){
 if(!finite_bounded(x,8192.0f)||!finite_bounded(y,8192.0f)||
    !finite_bounded(width,8192.0f)||!finite_bounded(height,8192.0f)||
    !finite_bounded(margin,256.0f)||width<=0.0f||height<=0.0f||margin<0.0f)return 0;
 return x>=-margin&&x<=width+margin&&y>=-margin&&y<=height+margin;
}

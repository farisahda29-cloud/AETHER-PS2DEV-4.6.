#include "traffic.h"
static int finite_value(float v){return v==v&&v<=4096.0f&&v>=-4096.0f;}
void aether_traffic_init(AetherTraffic *t)
{
    u32 i;
    if(!t)return;
    for(i=0;i<AETHER_TRAFFIC_COUNT;i++){
        AetherTrafficCar *c=&t->cars[i];
        c->lane=(u8)(i&1u);
        c->x=c->lane?3.0f:-3.0f;
        c->direction=(i<3u)?1:-1;
        c->z=(float)(i%3u)*22.0f-22.0f;
        c->speed=3.0f+(float)(i%3u)*0.7f;
        c->active=1u;
    }
    t->frames=0u;
}
void aether_traffic_update(AetherTraffic *t,float dt)
{
    u32 i,j;
    if(!t||!(dt>=0.0f))return;
    if(dt>0.25f)dt=0.25f;
    for(i=0;i<AETHER_TRAFFIC_COUNT;i++){
        AetherTrafficCar *c=&t->cars[i];
        int blocked=0;
        if(!c->active||!finite_value(c->z)||!finite_value(c->speed))continue;
        for(j=0;j<AETHER_TRAFFIC_COUNT;j++){
            const AetherTrafficCar *o=&t->cars[j];
            float gap;
            if(i==j||!o->active||o->lane!=c->lane||o->direction!=c->direction)continue;
            gap=(o->z-c->z)*(float)c->direction;
            if(gap>0.0f&&gap<5.0f){blocked=1;break;}
        }
        if(!blocked)c->z+=(float)c->direction*c->speed*dt;
        if(c->z>42.0f)c->z=-42.0f;
        if(c->z< -42.0f)c->z=42.0f;
    }
    t->frames++;
}
int aether_traffic_collision(const AetherTraffic *t,float x,float z,float radius)
{
    u32 i;
    if(!t||!finite_value(x)||!finite_value(z)||!(radius>0.0f)||
       !finite_value(radius)||radius>8.0f)return 0;
    for(i=0;i<AETHER_TRAFFIC_COUNT;i++){
        const AetherTrafficCar *c=&t->cars[i];
        float dx,dz;
        if(!c->active)continue;
        dx=x-c->x;dz=z-c->z;
        if(dx<0.0f)dx=-dx;
        if(dz<0.0f)dz=-dz;
        if(dx<=radius+1.0f&&dz<=radius+1.8f)return 1;
    }
    return 0;
}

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
        /* One direction per road lane prevents head-on traffic. */
        c->direction=c->lane?-1:1;
        c->z=(float)(i/2u)*22.0f-22.0f;
        c->speed=3.0f+(float)(i/2u)*0.7f;
        c->active=1u;
    }
    t->frames=0u;
}
void aether_traffic_update(AetherTraffic *t,float dt)
{
    float old_z[AETHER_TRAFFIC_COUNT];
    float next_z[AETHER_TRAFFIC_COUNT];
    u32 i,j;
    if(!t||!(dt>=0.0f))return;
    if(dt>0.25f)dt=0.25f;
    for(i=0;i<AETHER_TRAFFIC_COUNT;i++){
        old_z[i]=t->cars[i].z;
        next_z[i]=old_z[i];
    }
    for(i=0;i<AETHER_TRAFFIC_COUNT;i++){
        const AetherTrafficCar *c=&t->cars[i];
        float nearest_gap=84.0f;
        if(!c->active||!finite_value(old_z[i])||!finite_value(c->speed)||c->speed<0.0f||c->speed>12.0f)continue;
        for(j=0;j<AETHER_TRAFFIC_COUNT;j++){
            const AetherTrafficCar *o=&t->cars[j];
            float gap;
            if(i==j||!o->active||o->lane!=c->lane||o->direction!=c->direction||
               !finite_value(old_z[j]))continue;
            gap=(old_z[j]-old_z[i])*(float)c->direction;
            while(gap<0.0f)gap+=84.0f;
            while(gap>=84.0f)gap-=84.0f;
            if(gap>0.001f&&gap<nearest_gap)nearest_gap=gap;
        }
        if(nearest_gap>=5.0f)
            next_z[i]=old_z[i]+(float)c->direction*c->speed*dt;
        if(next_z[i]>42.0f)next_z[i]-=84.0f;
        if(next_z[i]< -42.0f)next_z[i]+=84.0f;
    }
    for(i=0;i<AETHER_TRAFFIC_COUNT;i++)
        if(t->cars[i].active&&finite_value(next_z[i]))t->cars[i].z=next_z[i];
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
        if(!c->active||!finite_value(c->x)||!finite_value(c->z))continue;
        dx=x-c->x;dz=z-c->z;
        if(dx<0.0f)dx=-dx;
        if(dz<0.0f)dz=-dz;
        if(dx<=radius+1.0f&&dz<=radius+1.8f)return 1;
    }
    return 0;
}

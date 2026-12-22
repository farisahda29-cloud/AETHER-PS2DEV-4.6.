#include "world.h"
static const AetherBuilding s_city[AETHER_BUILDING_COUNT] = {
    {{-12.0f,5.0f,-18.0f},{4.0f,5.0f,4.0f},0x303944},
    {{-3.0f,8.0f,-21.0f},{5.0f,8.0f,5.0f},0x39434D},
    {{8.0f,6.0f,-17.0f},{4.0f,6.0f,6.0f},0x343E49},
    {{17.0f,4.0f,-12.0f},{5.0f,4.0f,5.0f},0x424A54},
    {{-18.0f,7.0f,0.0f},{5.0f,7.0f,6.0f},0x343B46},
    {{19.0f,9.0f,3.0f},{6.0f,9.0f,5.0f},0x303B45},
    {{-10.0f,5.0f,17.0f},{5.0f,5.0f,5.0f},0x3B454F},
    {{9.0f,7.0f,19.0f},{6.0f,7.0f,4.0f},0x35404A}
};
void aether_world_init(AetherWorld *w)
{
    int i;
    w->player.position.x=0; w->player.position.y=0; w->player.position.z=0;
    w->player.velocity.x=0; w->player.velocity.y=0; w->player.velocity.z=0;
    w->player.yaw=0;
    w->player.health=100.0f;
    w->player.biomass=100.0f;
    w->player.attack_timer=0.0f;
    w->player.sprinting=0;
    w->player.attacking=0;
    w->player.apex_mode=0;
    w->camera.position.x=0; w->camera.position.y=3; w->camera.position.z=7;
    w->camera.target=w->player.position; w->camera.fov=60;
    for(i=0;i<AETHER_BUILDING_COUNT;i++) w->buildings[i]=s_city[i];
    w->enemies[0].position.x=-4.0f; w->enemies[0].position.y=0; w->enemies[0].position.z=-2.0f;
    w->enemies[1].position.x=4.0f;  w->enemies[1].position.y=0; w->enemies[1].position.z=-3.0f;
    w->enemies[2].position.x=0.0f;  w->enemies[2].position.y=0; w->enemies[2].position.z=4.0f;
    for(i=0;i<AETHER_ENEMY_COUNT;i++){ w->enemies[i].health=100.0f; w->enemies[i].attack_cooldown=0.0f; w->enemies[i].active=1; }
    w->tendril_timer=0.0f; w->absorb_timer=0.0f;
    w->dash_timer=0.0f; w->dash_cooldown=0.0f;
    w->target_index=0; w->lock_on=0;
    w->frame=0;
    w->previous_buttons=0;
}
void aether_world_update(AetherWorld *w,float dt,u16 buttons)
{
    float speed;
    u16 pressed = (u16)(buttons & (u16)(~w->previous_buttons));
    w->player.sprinting = (buttons & AETHER_BTN_R1) ? 1 : 0;
    speed = w->player.sprinting ? 8.0f : 5.0f;
    if (w->dash_cooldown > 0.0f) w->dash_cooldown -= dt;
    if (w->dash_timer > 0.0f) w->dash_timer -= dt;
    if (pressed & AETHER_BTN_R2) {
        int i, best = -1;
        float best_d2 = 100000.0f;
        for (i=0;i<AETHER_ENEMY_COUNT;i++) if (w->enemies[i].active) {
            float tx=w->enemies[i].position.x-w->player.position.x;
            float tz=w->enemies[i].position.z-w->player.position.z;
            float td2=tx*tx+tz*tz;
            if (td2<best_d2) { best_d2=td2; best=i; }
        }
        if (w->lock_on) w->lock_on=0;
        else if (best>=0) { w->target_index=(u8)best; w->lock_on=1; }
    }
    if (w->lock_on && (w->target_index>=AETHER_ENEMY_COUNT || !w->enemies[w->target_index].active)) {
        int i, best=-1; float best_d2=100000.0f;
        for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active) {
            float tx=w->enemies[i].position.x-w->player.position.x;
            float tz=w->enemies[i].position.z-w->player.position.z;
            float td2=tx*tx+tz*tz;
            if(td2<best_d2){best_d2=td2;best=i;}
        }
        if(best>=0)w->target_index=(u8)best; else w->lock_on=0;
    }
    if (pressed & AETHER_BTN_L2) {
        if (w->dash_cooldown <= 0.0f && w->player.biomass >= 3.0f) {
            float ddx = w->player.velocity.x;
            float ddz = w->player.velocity.z;
            if (ddx == 0.0f && ddz == 0.0f) { ddx = 0.0f; ddz = -1.0f; }
            w->player.position.x += ddx * 0.42f;
            w->player.position.z += ddz * 0.42f;
            if (w->player.position.x < -7.0f) w->player.position.x = -7.0f;
            if (w->player.position.x > 7.0f) w->player.position.x = 7.0f;
            if (w->player.position.z < -5.0f) w->player.position.z = -5.0f;
            if (w->player.position.z > 5.0f) w->player.position.z = 5.0f;
            w->player.biomass -= 3.0f;
            w->dash_timer = 0.22f;
            w->dash_cooldown = 0.75f;
        }
    }
    if (pressed & AETHER_BTN_L1) {
        if (!w->player.apex_mode && w->player.biomass >= 20.0f) {
            w->player.apex_mode = 1;
            w->player.biomass -= 20.0f;
        } else if (w->player.apex_mode) {
            w->player.apex_mode = 0;
        }
    }
    if (pressed & AETHER_BTN_TRIANGLE) {
        int i; w->tendril_timer=0.32f;
        if(w->player.biomass>=5.0f){ w->player.biomass-=5.0f;
            for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
                float ex=w->enemies[i].position.x-w->player.position.x;
                float ez=w->enemies[i].position.z-w->player.position.z;
                if(ex*ex+ez*ez<36.0f) w->enemies[i].health-=45.0f;
                if(w->enemies[i].health<=0.0f) w->enemies[i].active=0;
            }
        }
    }
    if (pressed & AETHER_BTN_CIRCLE) {
        int i; for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
            float ex=w->enemies[i].position.x-w->player.position.x;
            float ez=w->enemies[i].position.z-w->player.position.z;
            if(ex*ex+ez*ez<2.25f && w->enemies[i].health<=60.0f){
                w->enemies[i].active=0; w->player.health+=18.0f; w->player.biomass+=25.0f;
                if(w->player.health>100.0f)w->player.health=100.0f;
                if(w->player.biomass>100.0f)w->player.biomass=100.0f;
                w->absorb_timer=0.55f; break;
            }
        }
    }
    if (pressed & AETHER_BTN_CROSS) {
        int i;
        w->player.attacking = 1;
        w->player.attack_timer = 0.18f;
        w->player.biomass -= 2.0f;
        if (w->player.biomass < 0.0f) w->player.biomass = 0.0f;
        for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
            float ex=w->enemies[i].position.x-w->player.position.x;
            float ez=w->enemies[i].position.z-w->player.position.z;
            if(ex*ex+ez*ez<4.0f){ w->enemies[i].health-=35.0f; if(w->enemies[i].health<=0.0f)w->enemies[i].active=0; }
        }
    }
    if(w->tendril_timer>0.0f)w->tendril_timer-=dt;
    if(w->absorb_timer>0.0f)w->absorb_timer-=dt;
    if (w->player.attack_timer > 0.0f) {
        w->player.attack_timer -= dt;
        if (w->player.attack_timer <= 0.0f) {
            w->player.attack_timer = 0.0f;
            w->player.attacking = 0;
        }
    }
    float dx=0.0f,dz=0.0f;
    if(buttons&AETHER_BTN_LEFT) dx-=1.0f;
    if(buttons&AETHER_BTN_RIGHT) dx+=1.0f;
    if(buttons&AETHER_BTN_UP) dz-=1.0f;
    if(buttons&AETHER_BTN_DOWN) dz+=1.0f;
    w->player.velocity.x=dx*speed;
    w->player.velocity.z=dz*speed;
    if (w->dash_timer > 0.0f) { w->player.velocity.x *= 2.2f; w->player.velocity.z *= 2.2f; }
    w->player.position.x+=w->player.velocity.x*dt;
    w->player.position.z+=w->player.velocity.z*dt;
    if(w->player.position.x < -7.0f) w->player.position.x=-7.0f;
    if(w->player.position.x >  7.0f) w->player.position.x= 7.0f;
    if(w->player.position.z < -5.0f) w->player.position.z=-5.0f;
    if(w->player.position.z >  5.0f) w->player.position.z= 5.0f;
    if(dx!=0.0f || dz!=0.0f) w->player.yaw=dx;
    {
        int i;
        for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
            float ex=w->player.position.x-w->enemies[i].position.x;
            float ez=w->player.position.z-w->enemies[i].position.z;
            float d2=ex*ex+ez*ez;
            if(d2>0.25f && d2<100.0f){ float inv=1.0f/(d2+0.001f); w->enemies[i].position.x+=ex*inv*1.6f*dt; w->enemies[i].position.z+=ez*inv*1.6f*dt; }
            if(d2<1.2f && w->enemies[i].attack_cooldown<=0.0f){ w->player.health-=4.0f; w->enemies[i].attack_cooldown=0.9f; if(w->player.health<0.0f)w->player.health=0.0f; }
            if(w->enemies[i].attack_cooldown>0.0f)w->enemies[i].attack_cooldown-=dt;
        }
    }
    w->camera.target.x=w->player.position.x;
    w->camera.target.y=w->player.position.y+1.2f;
    w->camera.target.z=w->player.position.z;
    w->previous_buttons=buttons;
    w->frame++;
}

#include "world.h"
static const AetherBuilding s_city[AETHER_BUILDING_COUNT] = {
    {{-12.0f,5.0f,-18.0f},{4.0f,5.0f,4.0f},0x303944},
    {{-3.0f,8.0f,-21.0f},{5.0f,8.0f,5.0f},0x39434D},
    {{8.0f,6.0f,-17.0f},{4.0f,6.0f,6.0f},0x343E49},
    {{17.0f,4.0f,-12.0f},{5.0f,4.0f,5.0f},0x424A54},
    {{-18.0f,7.0f,0.0f},{5.0f,7.0f,6.0f},0x343B46},
    {{19.0f,9.0f,3.0f},{6.0f,9.0f,5.0f},0x303B45},
    {{-10.0f,5.0f,17.0f},{5.0f,5.0f,5.0f},0x3B454F},
    {{9.0f,7.0f,19.0f},{6.0f,7.0f,4.0f},0x35404A},
    {{-34.0f,7.0f,-34.0f},{5.0f,7.0f,5.0f},0x303944},
    {{-20.0f,11.0f,-36.0f},{4.0f,11.0f,5.0f},0x39434D},
    {{-5.0f,6.0f,-35.0f},{5.0f,6.0f,4.0f},0x343E49},
    {{12.0f,9.0f,-35.0f},{6.0f,9.0f,5.0f},0x424A54},
    {{31.0f,5.0f,-31.0f},{5.0f,5.0f,6.0f},0x343B46},
    {{37.0f,8.0f,-14.0f},{4.0f,8.0f,5.0f},0x303B45},
    {{-36.0f,9.0f,-12.0f},{5.0f,9.0f,4.0f},0x3B454F},
    {{34.0f,6.0f,8.0f},{5.0f,6.0f,5.0f},0x35404A},
    {{-35.0f,5.0f,12.0f},{4.0f,5.0f,6.0f},0x46515B},
    {{-25.0f,8.0f,29.0f},{6.0f,8.0f,5.0f},0x39434D},
    {{-9.0f,6.0f,36.0f},{5.0f,6.0f,4.0f},0x343E49},
    {{9.0f,10.0f,35.0f},{5.0f,10.0f,5.0f},0x424A54},
    {{25.0f,7.0f,29.0f},{6.0f,7.0f,5.0f},0x343B46},
    {{37.0f,9.0f,32.0f},{4.0f,9.0f,5.0f},0x303B45},
    {{-27.0f,4.0f,-3.0f},{3.0f,4.0f,3.0f},0x3B454F},
    {{26.0f,12.0f,-2.0f},{4.0f,12.0f,4.0f},0x35404A}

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
    w->player.wall_running=0; w->player.gliding=0; w->player.climbing=0;
    w->camera.position.x=0; w->camera.position.y=3; w->camera.position.z=7;
    w->camera.target=w->player.position; w->camera.position.x=0.0f; w->camera.position.y=4.0f; w->camera.position.z=11.0f; w->camera.fov=60;
    for(i=0;i<AETHER_BUILDING_COUNT;i++) w->buildings[i]=s_city[i];
    w->enemies[0].position.x=-4.0f; w->enemies[0].position.y=0; w->enemies[0].position.z=-2.0f;
    w->enemies[1].position.x=4.0f;  w->enemies[1].position.y=0; w->enemies[1].position.z=-3.0f;
    w->enemies[2].position.x=0.0f;  w->enemies[2].position.y=0; w->enemies[2].position.z=4.0f;
    w->enemies[3].position.x=-6.0f; w->enemies[3].position.y=0; w->enemies[3].position.z=3.0f;
    w->enemies[4].position.x=6.0f;  w->enemies[4].position.y=0; w->enemies[4].position.z=2.0f;
    for(i=0;i<AETHER_ENEMY_COUNT;i++){ w->enemies[i].archetype=(u8)(i%3); w->enemies[i].health=(i%3==2)?180.0f:((i%3==1)?75.0f:100.0f); w->enemies[i].max_health=w->enemies[i].health; w->enemies[i].attack_cooldown=0.0f; w->enemies[i].active=1; w->enemies[i].phase=1; w->enemies[i].is_boss=0; }
    w->combo_timer=0.0f; w->combo_count=0; w->total_kills=0; w->wave=1; w->wave_delay=0.0f;
    w->tendril_timer=0.0f; w->absorb_timer=0.0f;
    w->dash_timer=0.0f; w->dash_cooldown=0.0f;
    w->target_index=0; w->lock_on=0;
    w->frame=0;
    w->previous_buttons=0;
}
void aether_world_update(AetherWorld *w,float dt,u16 buttons)
{
    float speed;
    int i;
    u16 pressed = (u16)(buttons & (u16)(~w->previous_buttons));
    w->player.sprinting = (buttons & AETHER_BTN_R1) ? 1 : 0;
    speed = w->player.sprinting ? 8.0f : 5.0f;
    if (pressed & AETHER_BTN_R3) {
        w->player.gliding = (u8)!w->player.gliding;
        w->player.wall_running = 0;
        w->player.climbing = 0;
        if (w->player.gliding && w->player.position.y < 3.8f)
            w->player.position.y = 3.8f;
    }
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
            float ddx = 0.0f;
            float ddz = 0.0f;
            if (buttons & AETHER_BTN_LEFT) ddx -= 1.0f;
            if (buttons & AETHER_BTN_RIGHT) ddx += 1.0f;
            if (buttons & AETHER_BTN_UP) ddz -= 1.0f;
            if (buttons & AETHER_BTN_DOWN) ddz += 1.0f;
            if (ddx == 0.0f && ddz == 0.0f) { ddz = -1.0f; }
            if (ddx != 0.0f && ddz != 0.0f) { ddx *= 0.7071f; ddz *= 0.7071f; }
            w->player.position.x += ddx * 0.42f;
            w->player.position.z += ddz * 0.42f;
            if (w->player.position.x < -AETHER_WORLD_LIMIT) w->player.position.x = -AETHER_WORLD_LIMIT;
            if (w->player.position.x > AETHER_WORLD_LIMIT) w->player.position.x = AETHER_WORLD_LIMIT;
            if (w->player.position.z < -AETHER_WORLD_LIMIT) w->player.position.z = -AETHER_WORLD_LIMIT;
            if (w->player.position.z > AETHER_WORLD_LIMIT) w->player.position.z = AETHER_WORLD_LIMIT;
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
                if(ex*ex+ez*ez<36.0f) w->enemies[i].health-=w->enemies[i].is_boss ? 30.0f : 45.0f;
                if(w->enemies[i].health<=0.0f) { w->enemies[i].active=0; w->total_kills++; }
            }
        }
    }
    if (pressed & AETHER_BTN_CIRCLE) {
        int i; for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
            float ex=w->enemies[i].position.x-w->player.position.x;
            float ez=w->enemies[i].position.z-w->player.position.z;
            if(ex*ex+ez*ez<2.25f && w->enemies[i].health<=60.0f){
                w->enemies[i].active=0; w->total_kills++; w->player.health+=18.0f; w->player.biomass+=25.0f;
                if(w->player.health>100.0f)w->player.health=100.0f;
                if(w->player.biomass>100.0f)w->player.biomass=100.0f;
                w->absorb_timer=0.55f; break;
            }
        }
    }
    if (pressed & AETHER_BTN_CROSS) {
        int i;
        w->player.attacking = 1;
        w->player.attack_timer = 0.22f;
        if (w->combo_timer > 0.0f) w->combo_count++;
        else w->combo_count = 1;
        if (w->combo_count > 4) w->combo_count = 4;
        w->combo_timer = 1.15f;
        w->player.biomass -= 2.0f;
        if (w->player.biomass < 0.0f) w->player.biomass = 0.0f;
        for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
            float ex=w->enemies[i].position.x-w->player.position.x;
            float ez=w->enemies[i].position.z-w->player.position.z;
            if(ex*ex+ez*ez<4.0f){ w->enemies[i].health-=(w->enemies[i].is_boss ? (22.0f + (float)(w->combo_count-1)*5.0f) : (35.0f + (float)(w->combo_count-1)*9.0f)); if(w->enemies[i].health<=0.0f){w->enemies[i].active=0;w->total_kills++;} }
        }
    }
    if(w->tendril_timer>0.0f)w->tendril_timer-=dt;
    if(w->combo_timer>0.0f){w->combo_timer-=dt;if(w->combo_timer<=0.0f){w->combo_timer=0.0f;w->combo_count=0;}}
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

    /* Traversal test lane: sprint into a district boundary to latch and climb. */
    w->player.wall_running=0;
    w->player.climbing=0;
    if (w->player.sprinting && w->player.position.y < 8.0f) {
        if ((w->player.position.x <= (-AETHER_WORLD_LIMIT + 0.5f) && dx < -0.1f) ||
            (w->player.position.x >=  (AETHER_WORLD_LIMIT - 0.5f) && dx >  0.1f) ||
            (w->player.position.z <= (-AETHER_WORLD_LIMIT + 0.5f) && dz < -0.1f) ||
            (w->player.position.z >=  (AETHER_WORLD_LIMIT - 0.5f) && dz >  0.1f)) {
            w->player.wall_running=1;
            w->player.climbing=1;
            w->player.gliding=0;
            w->player.position.y += 5.2f * dt;
            if (w->player.position.y > 8.0f) w->player.position.y=8.0f;
            if (w->player.position.x < (-AETHER_WORLD_LIMIT + 0.5f)) w->player.position.x=(-AETHER_WORLD_LIMIT + 0.5f);
            if (w->player.position.x >  (AETHER_WORLD_LIMIT - 0.5f)) w->player.position.x=(AETHER_WORLD_LIMIT - 0.5f);
            if (w->player.position.z < (-AETHER_WORLD_LIMIT + 0.5f)) w->player.position.z=(-AETHER_WORLD_LIMIT + 0.5f);
            if (w->player.position.z >  (AETHER_WORLD_LIMIT - 0.5f)) w->player.position.z=(AETHER_WORLD_LIMIT - 0.5f);
        }
    }
    if (w->player.gliding && w->player.position.y > 0.0f) {
        w->player.position.y -= 0.65f * dt;
        if (w->player.position.y < 0.0f) w->player.position.y=0.0f;
    } else if (!w->player.wall_running && w->player.position.y > 0.0f) {
        w->player.position.y -= 5.5f * dt;
        if (w->player.position.y <= 0.0f) {
            w->player.position.y=0.0f;
            w->player.gliding=0;
        }
    }
    if(w->player.position.x < -AETHER_WORLD_LIMIT) w->player.position.x=-AETHER_WORLD_LIMIT;
    if(w->player.position.x >  AETHER_WORLD_LIMIT) w->player.position.x= AETHER_WORLD_LIMIT;
    if(w->player.position.z < -AETHER_WORLD_LIMIT) w->player.position.z=-AETHER_WORLD_LIMIT;
    if(w->player.position.z >  AETHER_WORLD_LIMIT) w->player.position.z= AETHER_WORLD_LIMIT;
    if(dx!=0.0f || dz!=0.0f) w->player.yaw=dx;
    {
        int i;
        for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
            float ex=w->player.position.x-w->enemies[i].position.x;
            float ez=w->player.position.z-w->enemies[i].position.z;
            float d2=ex*ex+ez*ez;
            if(d2>0.25f && d2<100.0f){ float inv=1.0f/(d2+0.001f); float chase=w->enemies[i].is_boss ? (w->enemies[i].phase==3 ? 2.35f : 1.45f) : ((w->enemies[i].archetype==1)?2.25f:((w->enemies[i].archetype==2)?0.95f:1.55f)); w->enemies[i].position.x+=ex*inv*chase*dt; w->enemies[i].position.z+=ez*inv*chase*dt; }
            if(d2<1.2f && w->enemies[i].attack_cooldown<=0.0f){ float hit=w->enemies[i].is_boss ? (w->enemies[i].phase==3 ? 15.0f : 11.0f) : ((w->enemies[i].archetype==2)?9.0f:((w->enemies[i].archetype==1)?3.0f:5.0f)); w->player.health-=hit; w->enemies[i].attack_cooldown=(w->enemies[i].archetype==1)?0.62f:((w->enemies[i].archetype==2)?1.25f:0.9f); if(w->player.health<0.0f)w->player.health=0.0f; }
            if(w->enemies[i].is_boss && w->enemies[i].active){ float ratio=w->enemies[i].health/w->enemies[i].max_health; u8 phase=(ratio<=0.30f)?3:((ratio<=0.65f)?2:1); if(phase>w->enemies[i].phase)w->enemies[i].phase=phase; } if(w->enemies[i].attack_cooldown>0.0f)w->enemies[i].attack_cooldown-=dt;
        }
    }
    w->camera.target.x=w->player.position.x;
    w->camera.target.y=w->player.position.y+1.2f;
    w->camera.target.z=w->player.position.z;
    w->camera.position.x=w->player.position.x;
    w->camera.position.y=4.2f+w->player.position.y;
    w->camera.position.z=w->player.position.z+11.0f;
    {
        int alive=0;
        for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active) alive++;
        if(alive==0){
            if(w->wave_delay<=0.0f) w->wave_delay=2.0f;
            else { w->wave_delay-=dt; if(w->wave_delay<=0.0f){
                static const float sx[AETHER_ENEMY_COUNT]={-5.0f,5.0f,-3.0f,3.0f,0.0f};
                static const float sz[AETHER_ENEMY_COUNT]={-4.0f,-4.0f,4.0f,4.0f,-5.0f};
                w->wave++; for(i=0;i<AETHER_ENEMY_COUNT;i++){w->enemies[i].position.x=w->player.position.x+sx[i];w->enemies[i].position.y=0.0f;w->enemies[i].position.z=w->player.position.z+sz[i]; if(w->enemies[i].position.x < -AETHER_WORLD_LIMIT)w->enemies[i].position.x=-AETHER_WORLD_LIMIT; if(w->enemies[i].position.x > AETHER_WORLD_LIMIT)w->enemies[i].position.x=AETHER_WORLD_LIMIT; if(w->enemies[i].position.z < -AETHER_WORLD_LIMIT)w->enemies[i].position.z=-AETHER_WORLD_LIMIT; if(w->enemies[i].position.z > AETHER_WORLD_LIMIT)w->enemies[i].position.z=AETHER_WORLD_LIMIT;w->enemies[i].is_boss=(u8)((w->wave%5u==0u && i==AETHER_ENEMY_COUNT-1)?1:0);w->enemies[i].archetype=w->enemies[i].is_boss?3u:(u8)((i+w->wave-1)%3);w->enemies[i].max_health=w->enemies[i].is_boss?(900.0f+(float)w->wave*40.0f):(((w->enemies[i].archetype==2)?180.0f:((w->enemies[i].archetype==1)?75.0f:100.0f))+(float)(w->wave-1)*12.0f);w->enemies[i].health=w->enemies[i].max_health;w->enemies[i].phase=1;w->enemies[i].attack_cooldown=0.0f;w->enemies[i].active=1;}
            }}
        } else w->wave_delay=0.0f;
    }
    w->previous_buttons=buttons;
    w->frame++;
}

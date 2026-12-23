#include "world.h"
static const AetherBuilding s_city[AETHER_BUILDING_COUNT] = {
    {{-12.0f,5.0f,-18.0f},{4.0f,5.0f,4.0f},0x303944,180.0f,0.0f,0u},
    {{-3.0f,8.0f,-21.0f},{5.0f,8.0f,5.0f},0x39434D,180.0f,0.0f,0u},
    {{8.0f,6.0f,-17.0f},{4.0f,6.0f,6.0f},0x343E49,180.0f,0.0f,0u},
    {{17.0f,4.0f,-12.0f},{5.0f,4.0f,5.0f},0x424A54,180.0f,0.0f,0u},
    {{-18.0f,7.0f,0.0f},{5.0f,7.0f,6.0f},0x343B46,180.0f,0.0f,0u},
    {{19.0f,9.0f,3.0f},{6.0f,9.0f,5.0f},0x303B45,180.0f,0.0f,0u},
    {{-10.0f,5.0f,17.0f},{5.0f,5.0f,5.0f},0x3B454F,180.0f,0.0f,0u},
    {{9.0f,7.0f,19.0f},{6.0f,7.0f,4.0f},0x35404A,180.0f,0.0f,0u},
    {{-34.0f,7.0f,-34.0f},{5.0f,7.0f,5.0f},0x303944,180.0f,0.0f,0u},
    {{-20.0f,11.0f,-36.0f},{4.0f,11.0f,5.0f},0x39434D,180.0f,0.0f,0u},
    {{-5.0f,6.0f,-35.0f},{5.0f,6.0f,4.0f},0x343E49,180.0f,0.0f,0u},
    {{12.0f,9.0f,-35.0f},{6.0f,9.0f,5.0f},0x424A54,180.0f,0.0f,0u},
    {{31.0f,5.0f,-31.0f},{5.0f,5.0f,6.0f},0x343B46,180.0f,0.0f,0u},
    {{37.0f,8.0f,-14.0f},{4.0f,8.0f,5.0f},0x303B45,180.0f,0.0f,0u},
    {{-36.0f,9.0f,-12.0f},{5.0f,9.0f,4.0f},0x3B454F,180.0f,0.0f,0u},
    {{34.0f,6.0f,8.0f},{5.0f,6.0f,5.0f},0x35404A,180.0f,0.0f,0u},
    {{-35.0f,5.0f,12.0f},{4.0f,5.0f,6.0f},0x46515B,180.0f,0.0f,0u},
    {{-25.0f,8.0f,29.0f},{6.0f,8.0f,5.0f},0x39434D,180.0f,0.0f,0u},
    {{-9.0f,6.0f,36.0f},{5.0f,6.0f,4.0f},0x343E49,180.0f,0.0f,0u},
    {{9.0f,10.0f,35.0f},{5.0f,10.0f,5.0f},0x424A54,180.0f,0.0f,0u},
    {{25.0f,7.0f,29.0f},{6.0f,7.0f,5.0f},0x343B46,180.0f,0.0f,0u},
    {{37.0f,9.0f,32.0f},{4.0f,9.0f,5.0f},0x303B45,180.0f,0.0f,0u},
    {{-27.0f,4.0f,-3.0f},{3.0f,4.0f,3.0f},0x3B454F,180.0f,0.0f,0u},
    {{26.0f,12.0f,-2.0f},{4.0f,12.0f,4.0f},0x35404A,180.0f,0.0f,0u}

};

static int aether_on_roof(const AetherWorld *w,float x,float y,float z)
{
    int i;
    for(i=0;i<AETHER_BUILDING_COUNT;i++) {
        const AetherBuilding *b=&w->buildings[i];
        if (b->collapse_stage >= 2u) continue;
        float roof=b->center.y+b->half_extent.y;
        float dx=x-b->center.x, dz=z-b->center.z, dy=y-roof;
        if(dx<0.0f)dx=-dx;
        if(dz<0.0f)dz=-dz;
        if(dy<0.0f)dy=-dy;
        if(dx<=b->half_extent.x-0.15f &&
           dz<=b->half_extent.z-0.15f && dy<=0.28f) return 1;
    }
    return 0;
}
static void aether_resolve_building_sides(AetherWorld *w)
{
    int i;
    for(i=0;i<AETHER_BUILDING_COUNT;i++) {
        const AetherBuilding *b=&w->buildings[i];
        if (b->collapse_stage >= 2u) continue;
        float roof=b->center.y+b->half_extent.y;
        float minx=b->center.x-b->half_extent.x;
        float maxx=b->center.x+b->half_extent.x;
        float minz=b->center.z-b->half_extent.z;
        float maxz=b->center.z+b->half_extent.z;
        float x=w->player.position.x,z=w->player.position.z;
        float left=x-(minx-0.42f),right=(maxx+0.42f)-x;
        float back=z-(minz-0.42f),front=(maxz+0.42f)-z;
        float nearest=left;
        int side=0;
        if(w->player.position.y>=roof-0.28f) continue;
        if(left<=0.0f||right<=0.0f||back<=0.0f||front<=0.0f) continue;
        if(right<nearest){nearest=right;side=1;}
        if(back<nearest){nearest=back;side=2;}
        if(front<nearest){nearest=front;side=3;}
        if(side==0)w->player.position.x=minx-0.42f;
        else if(side==1)w->player.position.x=maxx+0.42f;
        else if(side==2)w->player.position.z=minz-0.42f;
        else w->player.position.z=maxz+0.42f;
    }
}

void aether_world_init(AetherWorld *w)
{
    int i;
    if (!w) return;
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
    w->player.jumping=0; w->player.parkour=0; w->player.parkour_target_y=0.0f;
    w->camera.position.x=0; w->camera.position.y=3; w->camera.position.z=7;
    w->camera.target=w->player.position; w->camera.position.x=0.0f; w->camera.position.y=4.0f; w->camera.position.z=11.0f; w->camera.fov=60;
    for(i=0;i<AETHER_BUILDING_COUNT;i++) {
        w->buildings[i]=s_city[i];
        w->buildings[i].health=180.0f;
        w->buildings[i].collapse_timer=0.0f;
        w->buildings[i].collapse_stage=0u;
    }
    w->enemies[0].position.x=-4.0f; w->enemies[0].position.y=0; w->enemies[0].position.z=-2.0f;
    w->enemies[1].position.x=4.0f;  w->enemies[1].position.y=0; w->enemies[1].position.z=-3.0f;
    w->enemies[2].position.x=0.0f;  w->enemies[2].position.y=0; w->enemies[2].position.z=4.0f;
    w->enemies[3].position.x=-6.0f; w->enemies[3].position.y=0; w->enemies[3].position.z=3.0f;
    w->enemies[4].position.x=6.0f;  w->enemies[4].position.y=0; w->enemies[4].position.z=2.0f;
    for(i=0;i<AETHER_ENEMY_COUNT;i++){ w->enemies[i].archetype=(u8)(i%3); w->enemies[i].health=(i%3==2)?180.0f:((i%3==1)?75.0f:100.0f); w->enemies[i].max_health=w->enemies[i].health; w->enemies[i].attack_cooldown=0.0f; w->enemies[i].active=1; w->enemies[i].phase=1; w->enemies[i].is_boss=0; }
    w->combo_timer=0.0f; w->combo_count=0; w->total_kills=0; w->wave=1; w->wave_delay=0.0f;
    w->tendril_timer=0.0f; w->absorb_timer=0.0f;
    w->dash_timer=0.0f; w->dash_cooldown=0.0f;
    w->swing_anchor.x=0.0f; w->swing_anchor.y=0.0f; w->swing_anchor.z=0.0f;
    w->swing_length=0.0f; w->swinging=0; w->neural_pulse_cooldown=0.0f; w->skill_mask=1u;
    w->target_index=0; w->lock_on=0;
    w->frame=0;
    w->previous_buttons=0;
}
static float aether_world_clamp_state(float value,float minimum,float maximum,float fallback)
{
    if (!(value==value)) return fallback;
    if (value<minimum) return minimum;
    if (value>maximum) return maximum;
    return value;
}

void aether_world_update(AetherWorld *w,float dt,u16 buttons)
{
    float speed;
    int i;
    if (!w) return;
    /* Reject invalid time and cap long stalls to prevent giant simulation steps. */
    /* Invalid deltas are rejected without mutating input edges or frame state. */
    if (dt != dt || dt < 0.0f) return;
    if (dt > 0.25f) dt = 0.25f;
    /* Repair corrupt runtime state before it can enter physics or camera math. */
    w->player.position.x=aether_world_clamp_state(w->player.position.x,-AETHER_WORLD_LIMIT,AETHER_WORLD_LIMIT,0.0f);
    w->player.position.y=aether_world_clamp_state(w->player.position.y,0.0f,128.0f,0.0f);
    w->player.position.z=aether_world_clamp_state(w->player.position.z,-AETHER_WORLD_LIMIT,AETHER_WORLD_LIMIT,0.0f);
    w->player.velocity.x=aether_world_clamp_state(w->player.velocity.x,-32.0f,32.0f,0.0f);
    w->player.velocity.y=aether_world_clamp_state(w->player.velocity.y,-32.0f,32.0f,0.0f);
    w->player.velocity.z=aether_world_clamp_state(w->player.velocity.z,-32.0f,32.0f,0.0f);
    w->player.yaw=aether_world_clamp_state(w->player.yaw,-6.2831853f,6.2831853f,0.0f);
    w->player.health=aether_world_clamp_state(w->player.health,0.0f,100.0f,0.0f);
    w->player.biomass=aether_world_clamp_state(w->player.biomass,0.0f,100.0f,0.0f);
    u16 pressed = (u16)(buttons & (u16)(~w->previous_buttons));
    /* Staged structural collapse; fixed 24-building update, no allocation. */
    for (i=0; i<AETHER_BUILDING_COUNT; ++i) {
        AetherBuilding *building=&w->buildings[i];
        if (building->collapse_stage==1u || building->collapse_stage==2u) {
            building->collapse_timer-=dt;
            if (building->collapse_timer<=0.0f) {
                if (building->collapse_stage==1u) {
                    building->collapse_stage=2u;
                    building->collapse_timer=0.65f;
                } else {
                    building->collapse_stage=3u;
                    building->collapse_timer=0.0f;
                }
            }
        }
    }
    w->player.sprinting = (buttons & AETHER_BTN_R1) ? 1 : 0;
    speed = w->player.sprinting ? 8.0f : 5.0f;
    if (w->player.sprinting && (w->skill_mask & (1u << 8))) speed *= 1.25f;
    if ((w->skill_mask & (1u << 7)) && w->player.health < 100.0f) {
        w->player.health += 0.45f * dt;
        if (w->player.health > 100.0f) w->player.health = 100.0f;
    }
    if (pressed & AETHER_BTN_R3) {
        w->player.gliding = (u8)!w->player.gliding;
        w->player.wall_running = 0;
        w->player.climbing = 0;
        if (w->player.gliding && w->player.position.y < 3.8f)
            w->player.position.y = 3.8f;
    }
    if (w->dash_cooldown > 0.0f) w->dash_cooldown -= dt;
    if (w->neural_pulse_cooldown > 0.0f) w->neural_pulse_cooldown -= dt;
    if (w->dash_timer > 0.0f) w->dash_timer -= dt;
    if ((pressed & AETHER_BTN_R2) && !(buttons & AETHER_BTN_R1)) {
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
    if ((buttons & (AETHER_BTN_R1|AETHER_BTN_R2)) == (AETHER_BTN_R1|AETHER_BTN_R2) && !w->swinging) {
        int bi,best=-1; float bd=576.0f;
        for(bi=0;bi<AETHER_BUILDING_COUNT;bi++) {
            const AetherBuilding *b=&w->buildings[bi];
            if (b->collapse_stage >= 2u) continue;
            float x=b->center.x-w->player.position.x;
            float y=b->center.y+b->half_extent.y-w->player.position.y;
            float z=b->center.z-w->player.position.z;
            float d2=x*x+y*y+z*z;
            if(y>1.5f && d2<bd){bd=d2;best=bi;}
        }
        if(best>=0) {
            float x,y,z,d2,len; const AetherBuilding *b=&w->buildings[best];
            {
                float ox=w->player.position.x-b->center.x;
                float oz=w->player.position.z-b->center.z;
                float ax,az;
                if(ox<0.0f)ax=-ox;else ax=ox;
                if(oz<0.0f)az=-oz;else az=oz;
                if(ax+az<0.05f)ox=(w->player.yaw>=0.0f)?1.0f:-1.0f;
                w->swing_anchor.x=b->center.x;
                w->swing_anchor.z=b->center.z;
                if((ox<0.0f?-ox:ox)>=(oz<0.0f?-oz:oz))
                    w->swing_anchor.x+=((ox>=0.0f)?1.0f:-1.0f)*b->half_extent.x*0.82f;
                else
                    w->swing_anchor.z+=((oz>=0.0f)?1.0f:-1.0f)*b->half_extent.z*0.82f;
                w->swing_anchor.y=b->center.y+b->half_extent.y;
            }
            x=w->player.position.x-w->swing_anchor.x; y=w->player.position.y-w->swing_anchor.y; z=w->player.position.z-w->swing_anchor.z;
            d2=x*x+y*y+z*z; len=d2>0.0001f?d2:0.0001f;
            {int n;for(n=0;n<5;n++)len=0.5f*(len+d2/len);}
            w->swing_length=len; w->swinging=1; w->player.gliding=0; w->player.jumping=0; w->player.parkour=0;
        }
    }
    if(w->swinging && (buttons&(AETHER_BTN_R1|AETHER_BTN_R2))!=(AETHER_BTN_R1|AETHER_BTN_R2)) {
        w->swinging=0; w->player.jumping=1; w->player.gliding=0; w->player.velocity.x*=1.15f; w->player.velocity.z*=1.15f; w->player.velocity.y+=1.8f;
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
            for (i=0; i<AETHER_BUILDING_COUNT; ++i) {
                float bx=w->buildings[i].center.x-w->player.position.x;
                float bz=w->buildings[i].center.z-w->player.position.z;
                if (bx*bx+bz*bz<36.0f)
                    (void)aether_world_damage_building(w,(u8)i,45.0f);
            }
            for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active){
                float ex=w->enemies[i].position.x-w->player.position.x;
                float ez=w->enemies[i].position.z-w->player.position.z;
                if(ex*ex+ez*ez<36.0f) w->enemies[i].health-=w->enemies[i].is_boss ? 30.0f : 45.0f;
                if(w->enemies[i].health<=0.0f) { w->enemies[i].active=0; w->total_kills++; if (w->skill_mask & (1u << 20)) { w->player.biomass += 5.0f; if (w->player.biomass > 100.0f) w->player.biomass = 100.0f; } }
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
        int i,near=0;
        for(i=0;i<AETHER_ENEMY_COUNT;i++) if(w->enemies[i].active) {
            float x=w->enemies[i].position.x-w->player.position.x;
            float z=w->enemies[i].position.z-w->player.position.z;
            if(x*x+z*z<4.0f)near=1;
        }
        if(!near && !w->swinging && !w->player.jumping && !w->player.parkour && (w->player.position.y<=0.05f || aether_on_roof(w,w->player.position.x,w->player.position.y,w->player.position.z))) {
            w->player.jumping=1; w->player.velocity.y=8.8f; w->player.gliding=0;
        } else if(near) {
            w->player.attacking=1; w->player.attack_timer=0.22f;
            if(w->combo_timer>0.0f)w->combo_count++;else w->combo_count=1;
            if(w->combo_count>4)w->combo_count=4;
            w->combo_timer=1.15f; w->player.biomass-=2.0f;
            if(w->player.biomass<0.0f)w->player.biomass=0.0f;
            for(i=0;i<AETHER_ENEMY_COUNT;i++)if(w->enemies[i].active) {
                float x=w->enemies[i].position.x-w->player.position.x;
                float z=w->enemies[i].position.z-w->player.position.z;
                if(x*x+z*z<4.0f) {
                    w->enemies[i].health-=(w->enemies[i].is_boss?(22.0f+(float)(w->combo_count-1)*5.0f):(35.0f+(float)(w->combo_count-1)*9.0f));
                    if(w->enemies[i].health<=0.0f){w->enemies[i].active=0;w->total_kills++;}
                }
            }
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
    {
        float dx=0.0f,dz=0.0f;
        float old_y=w->player.position.y;
        if(buttons&AETHER_BTN_LEFT)dx-=1.0f;
        if(buttons&AETHER_BTN_RIGHT)dx+=1.0f;
        if(buttons&AETHER_BTN_UP)dz-=1.0f;
        if(buttons&AETHER_BTN_DOWN)dz+=1.0f;
        if(dx!=0.0f&&dz!=0.0f){dx*=0.7071f;dz*=0.7071f;}
        w->player.wall_running=0; w->player.climbing=0;
        if(w->dash_timer>0.0f){dx*=2.2f;dz*=2.2f;}
        if(w->swinging) {
            float x,y,z,d2,len,radial;
            w->player.velocity.x+=dx*5.5f*dt; w->player.velocity.z+=dz*5.5f*dt;
            w->player.velocity.y-=9.8f*dt;
            w->player.position.x+=w->player.velocity.x*dt;
            w->player.position.y+=w->player.velocity.y*dt;
            w->player.position.z+=w->player.velocity.z*dt;
            x=w->player.position.x-w->swing_anchor.x;
            y=w->player.position.y-w->swing_anchor.y;
            z=w->player.position.z-w->swing_anchor.z;
            d2=x*x+y*y+z*z; len=d2>0.0001f?d2:0.0001f;
            {int n;for(n=0;n<5;n++)len=0.5f*(len+d2/len);}
            if(len>0.0001f) {
                float k=w->swing_length/len;
                x*=k;y*=k;z*=k;
                w->player.position.x=w->swing_anchor.x+x;
                w->player.position.y=w->swing_anchor.y+y;
                w->player.position.z=w->swing_anchor.z+z;
                radial=(w->player.velocity.x*x+w->player.velocity.y*y+w->player.velocity.z*z)/(w->swing_length*w->swing_length);
                w->player.velocity.x-=radial*x;w->player.velocity.y-=radial*y;w->player.velocity.z-=radial*z;
            }
        } else {
            float tx=dx*speed,tz=dz*speed;
            float accel=(dx!=0.0f||dz!=0.0f)?13.0f:7.0f;
            int bi;
            /* Keep the discrete velocity response stable for the capped 0.25 s step. */
            {
                float response=accel*dt;
                if(response>1.0f) response=1.0f;
                w->player.velocity.x+=(tx-w->player.velocity.x)*response;
                w->player.velocity.z+=(tz-w->player.velocity.z)*response;
            }
            if(!w->player.parkour) {
                w->player.position.x+=w->player.velocity.x*dt;
                w->player.position.z+=w->player.velocity.z*dt;
            }

            /* Wall-run: sprint parallel to a nearby facade while airborne. */
            if(w->player.sprinting && w->player.position.y>0.35f) {
                for(bi=0;bi<AETHER_BUILDING_COUNT;bi++) {
                    const AetherBuilding *b=&w->buildings[bi];
                    if (b->collapse_stage >= 2u) continue;
                    float roof=b->center.y+b->half_extent.y;
                    float x=w->player.position.x,z=w->player.position.z;
                    float ax=x-(b->center.x-b->half_extent.x);
                    float bx=x-(b->center.x+b->half_extent.x);
                    float az=z-(b->center.z-b->half_extent.z);
                    float bz=z-(b->center.z+b->half_extent.z);
                    if(ax<0.0f) ax=-ax;
                    if(bx<0.0f) bx=-bx;
                    if(az<0.0f) az=-az;
                    if(bz<0.0f) bz=-bz;
                    if(w->player.position.y<roof-0.35f &&
                       (((ax<0.72f||bx<0.72f) &&
                         z>b->center.z-b->half_extent.z+0.2f &&
                         z<b->center.z+b->half_extent.z-0.2f &&
                         (dz!=0.0f||w->player.jumping)) ||
                        ((az<0.72f||bz<0.72f) &&
                         x>b->center.x-b->half_extent.x+0.2f &&
                         x<b->center.x+b->half_extent.x-0.2f &&
                         (dx!=0.0f||w->player.jumping)))) {
                        w->player.wall_running=1;
                        break;
                    }
                }
            }
            if(w->player.jumping) {
                w->player.position.y+=w->player.velocity.y*dt;
                w->player.velocity.y-=(w->player.wall_running?3.0f:19.0f)*dt;
                if(w->player.position.y<=0.0f) {
                    w->player.position.y=0.0f;w->player.velocity.y=0.0f;
                    w->player.jumping=0;w->player.gliding=0;
                }
            } else if(w->player.parkour) {
                /* The mantle state owns vertical motion; do not apply gravity. */
            } else if(w->player.gliding&&w->player.position.y>0.0f) {
                w->player.position.y-=0.65f*dt;
                if(w->player.position.y<0.0f)w->player.position.y=0.0f;
            } else if(w->player.wall_running) {
                w->player.position.y-=0.55f*dt;
            } else if(w->player.position.y>0.0f &&
                      !aether_on_roof(w,w->player.position.x,w->player.position.y,w->player.position.z)) {
                w->player.position.y-=5.5f*dt;
                if(w->player.position.y<=0.0f){w->player.position.y=0.0f;w->player.gliding=0;}
            }

            /* Sprint into a facade to climb; a jump is optional. */
            if(w->player.sprinting&&!w->player.parkour&&(dx!=0.0f||dz!=0.0f)) {
                for(bi=0;bi<AETHER_BUILDING_COUNT;bi++) {
                    const AetherBuilding *b=&w->buildings[bi];
                    if (b->collapse_stage >= 2u) continue;
                    float roof=b->center.y+b->half_extent.y;
                    float gap=99.0f;
                    if(dx>0.1f&&dz==0.0f&&w->player.position.z>=b->center.z-b->half_extent.z-0.5f&&w->player.position.z<=b->center.z+b->half_extent.z+0.5f)gap=b->center.x-b->half_extent.x-w->player.position.x;
                    if(dx< -0.1f&&dz==0.0f&&w->player.position.z>=b->center.z-b->half_extent.z-0.5f&&w->player.position.z<=b->center.z+b->half_extent.z+0.5f)gap=w->player.position.x-(b->center.x+b->half_extent.x);
                    if(dz>0.1f&&dx==0.0f&&w->player.position.x>=b->center.x-b->half_extent.x-0.5f&&w->player.position.x<=b->center.x+b->half_extent.x+0.5f)gap=b->center.z-b->half_extent.z-w->player.position.z;
                    if(dz< -0.1f&&dx==0.0f&&w->player.position.x>=b->center.x-b->half_extent.x-0.5f&&w->player.position.x<=b->center.x+b->half_extent.x+0.5f)gap=w->player.position.z-(b->center.z+b->half_extent.z);
                    if(gap>=-0.35f&&gap<1.05f&&roof>w->player.position.y+0.45f) {
                        w->player.parkour=1;w->player.parkour_target_y=roof;
                        w->player.velocity.y=0.0f;w->player.jumping=0;break;
                    }
                }
            }
            if(w->player.parkour) {
                w->player.position.y+=7.0f*dt;
                w->player.climbing=1;w->player.wall_running=1;
                if(w->player.position.y>=w->player.parkour_target_y) {
                    w->player.position.y=w->player.parkour_target_y;
                    w->player.parkour=0;w->player.jumping=0;w->player.velocity.y=0.0f;
                    w->player.position.x+=dx*0.8f;w->player.position.z+=dz*0.8f;
                }
            }

            /* Land on rooftop surfaces and keep the roof solid underfoot. */
            for(bi=0;bi<AETHER_BUILDING_COUNT;bi++) {
                const AetherBuilding *b=&w->buildings[bi];
                if (b->collapse_stage >= 2u) continue;
                float roof=b->center.y+b->half_extent.y;
                float rx=w->player.position.x-b->center.x;
                float rz=w->player.position.z-b->center.z;
                if(rx<0.0f) rx=-rx;
                if(rz<0.0f) rz=-rz;
                if(rx<=b->half_extent.x-0.15f&&rz<=b->half_extent.z-0.15f) {
                    if(old_y>=roof-0.25f && w->player.position.y<=roof+0.08f &&
                       w->player.position.y>=roof-1.5f) {
                        w->player.position.y=roof;w->player.velocity.y=0.0f;
                        w->player.jumping=0;w->player.parkour=0;w->player.gliding=0;
                    } else if(!w->player.jumping&&!w->player.parkour&&
                              w->player.position.y<roof&&old_y>=roof-0.25f) {
                        w->player.position.y=roof;w->player.velocity.y=0.0f;
                    }
                }
            }
            if(!w->player.parkour) aether_resolve_building_sides(w);
        }
        if(w->player.position.x< -AETHER_WORLD_LIMIT)w->player.position.x=-AETHER_WORLD_LIMIT;
        if(w->player.position.x>AETHER_WORLD_LIMIT)w->player.position.x=AETHER_WORLD_LIMIT;
        if(w->player.position.z< -AETHER_WORLD_LIMIT)w->player.position.z=-AETHER_WORLD_LIMIT;
        if(w->player.position.z>AETHER_WORLD_LIMIT)w->player.position.z=AETHER_WORLD_LIMIT;
        if(dx!=0.0f||dz!=0.0f)w->player.yaw=dx;
    }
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
    w->camera.position.z=w->player.position.z+(w->swinging?15.0f:11.0f);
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

/* AETHER-exclusive neural pulse: a short-range crowd-control burst.
 * It is deliberately deterministic and allocation-free for the PS2 EE. */
int aether_world_neural_pulse(AetherWorld *w)
{
    int i, hit = 0;
    if (!w || w->neural_pulse_cooldown > 0.0f ||
        w->player.biomass < 25.0f) return 0;
    w->player.biomass -= 25.0f;
    w->neural_pulse_cooldown = 8.0f;
    for (i = 0; i < AETHER_ENEMY_COUNT; ++i) {
        AetherEnemy *e = &w->enemies[i];
        float dx, dy, dz, d2;
        if (!e->active) continue;
        dx = e->position.x - w->player.position.x;
        dy = e->position.y - w->player.position.y;
        dz = e->position.z - w->player.position.z;
        d2 = dx*dx + dy*dy + dz*dz;
        if (d2 > 100.0f) continue;
        e->health -= e->is_boss ? 140.0f : 220.0f;
        hit++;
        if (e->health <= 0.0f) {
            e->health = 0.0f;
            e->active = 0;
            w->total_kills++;
            if (w->skill_mask & (1u << 20)) {
                w->player.biomass += 5.0f;
                if (w->player.biomass > 100.0f) w->player.biomass = 100.0f;
            }
            w->combo_count++;
        }
    }
    for (i=0; i<AETHER_BUILDING_COUNT; ++i) {
        float dx=w->buildings[i].center.x-w->player.position.x;
        float dz=w->buildings[i].center.z-w->player.position.z;
        if (dx*dx+dz*dz<=100.0f)
            (void)aether_world_damage_building(w,(u8)i,90.0f);
    }
    return hit;
}

/* Damage is gameplay state; visuals may be downgraded independently. */
int aether_world_damage_building(AetherWorld *w,u8 building_id,float damage)
{
    AetherBuilding *b;
    if (!w || building_id>=AETHER_BUILDING_COUNT ||
        !(damage>0.0f)) return 0;
    b=&w->buildings[building_id];
    if (b->collapse_stage!=0u) return 0;
    b->health-=damage;
    if (b->health<=0.0f) {
        b->health=0.0f;
        b->collapse_stage=1u;
        b->collapse_timer=0.75f;
    }
    return 1;
}

/* Vehicle-vs-building broadphase for the bounded prototype city.
 * Collapsed structures stop blocking the vehicle; no dynamic allocation. */
int aether_world_vehicle_collision(const AetherWorld *w,float x,float z,float radius)
{
    int i;
    if(!w||!(x==x)||!(z==z)||!(radius>0.0f)||!(radius==radius)||
       x>AETHER_WORLD_LIMIT||x< -AETHER_WORLD_LIMIT||
       z>AETHER_WORLD_LIMIT||z< -AETHER_WORLD_LIMIT||radius>8.0f)return 0;
    for(i=0;i<AETHER_BUILDING_COUNT;i++){
        const AetherBuilding *b=&w->buildings[i];
        float dx=x-b->center.x,dz=z-b->center.z;
        float hx=b->half_extent.x+radius,hz=b->half_extent.z+radius;
        if(b->collapse_stage>=2u)continue;
        if(dx<0.0f)dx=-dx;
        if(dz<0.0f)dz=-dz;
        if(dx<=hx&&dz<=hz)return 1;
    }
    return 0;
}

/* Renderer-only building LOD. Gameplay collision and damage never use this value. */
AetherWorldLod aether_world_building_lod(const AetherWorld *w,u8 id,float x,float z)
{
    float dx,dz,distance_sq;
    if(!w||id>=AETHER_BUILDING_COUNT||!(x==x)||!(z==z)||
       x>AETHER_WORLD_LIMIT||x< -AETHER_WORLD_LIMIT||
       z>AETHER_WORLD_LIMIT||z< -AETHER_WORLD_LIMIT)
        return AETHER_WORLD_LOD_CULLED;
    dx=x-w->buildings[id].center.x;
    dz=z-w->buildings[id].center.z;
    distance_sq=dx*dx+dz*dz;
    if(!(distance_sq>=0.0f)||distance_sq>2304.0f)return AETHER_WORLD_LOD_CULLED;
    if(distance_sq>900.0f)return AETHER_WORLD_LOD_LOW;
    if(distance_sq>400.0f)return AETHER_WORLD_LOD_MEDIUM;
    return AETHER_WORLD_LOD_HIGH;
}

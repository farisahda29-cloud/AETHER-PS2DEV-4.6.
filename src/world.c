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
    w->frame=0;
    w->previous_buttons=0;
}
void aether_world_update(AetherWorld *w,float dt,u16 buttons)
{
    float speed;
    u16 pressed = (u16)(buttons & (u16)(~w->previous_buttons));
    w->player.sprinting = (buttons & AETHER_BTN_R1) ? 1 : 0;
    speed = w->player.sprinting ? 8.0f : 5.0f;
    if (pressed & AETHER_BTN_L1) {
        if (!w->player.apex_mode && w->player.biomass >= 20.0f) {
            w->player.apex_mode = 1;
            w->player.biomass -= 20.0f;
        } else if (w->player.apex_mode) {
            w->player.apex_mode = 0;
        }
    }
    if (pressed & AETHER_BTN_CROSS) {
        w->player.attacking = 1;
        w->player.attack_timer = 0.18f;
        w->player.biomass -= 2.0f;
        if (w->player.biomass < 0.0f) w->player.biomass = 0.0f;
    }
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
    w->player.position.x+=w->player.velocity.x*dt;
    w->player.position.z+=w->player.velocity.z*dt;
    if(w->player.position.x < -7.0f) w->player.position.x=-7.0f;
    if(w->player.position.x >  7.0f) w->player.position.x= 7.0f;
    if(w->player.position.z < -5.0f) w->player.position.z=-5.0f;
    if(w->player.position.z >  5.0f) w->player.position.z= 5.0f;
    if(dx!=0.0f || dz!=0.0f) w->player.yaw=dx;
    w->camera.target.x=w->player.position.x;
    w->camera.target.y=w->player.position.y+1.2f;
    w->camera.target.z=w->player.position.z;
    w->previous_buttons=buttons;
    w->frame++;
}

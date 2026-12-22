/*
 * AETHER Prototype 1 - first GS scene.
 * Original urban skyline and Xian Nan Lian placeholder silhouette.
 */
#include <tamtypes.h>
#include <kernel.h>
#include <stdio.h>
#include <packet.h>
#include <dma.h>
#include <graph.h>
#include <draw.h>
#include <gs_psm.h>
#include "world.h"
#include "input.h"
#include "xian_model.h"

static AetherWorld g_world;
static framebuffer_t g_frame;
static zbuffer_t g_z;
static packet_t *g_packet;

static void set_color(color_t *c, u8 r, u8 g, u8 b)
{
    c->r = r; c->g = g; c->b = b; c->a = 0x80; c->q = 1.0f;
}

static qword_t *fill_rect(qword_t *q, float x0, float y0, float x1, float y1,
                          u8 r, u8 g, u8 b)
{
    rect_t rect;
    rect.v0.x = x0; rect.v0.y = y0; rect.v0.z = 0x000000;
    rect.v1.x = x1; rect.v1.y = y1; rect.v1.z = 0x000000;
    set_color(&rect.color, r, g, b);
    return draw_rect_filled(q, 0, &rect);
}

static void emit_vertex(qword_t **q, float x, float y, u32 rgba)
{
    xyz_t v;
    v.x = (u16)ftoi4(2048.0f + x - 320.0f);
    v.y = (u16)ftoi4(2048.0f + y - 224.0f);
    v.z = 0x00800000;
    (*q)->dw[0] = rgba;
    (*q)->dw[1] = v.xyz;
    (*q)++;
}

static void emit_triangle(qword_t **q, float x0, float y0,
                          float x1, float y1, float x2, float y2,
                          u32 rgba)
{
    emit_vertex(q, x0, y0, rgba);
    emit_vertex(q, x1, y1, rgba);
    emit_vertex(q, x2, y2, rgba);
}

static void emit_segment(qword_t **q, float x0, float y0,
                         float x1, float y1, float width, u32 rgba)
{
    float dx = x1 - x0;
    float dy = y1 - y0;
    float denom = (dx < 0.0f ? -dx : dx) + (dy < 0.0f ? -dy : dy);
    float ox = 0.0f;
    float oy = width;
    float ax, ay, bx, by;
    if (denom > 0.001f) {
        ox = (-dy / denom) * width;
        oy = ( dx / denom) * width;
    }
    ax = x0 + ox; ay = y0 + oy;
    bx = x0 - ox; by = y0 - oy;
    emit_triangle(q, ax, ay, bx, by, x1 + ox, y1 + oy, rgba);
    emit_triangle(q, bx, by, x1 - ox, y1 - oy, x1 + ox, y1 + oy, rgba);
}

static void draw_xian(qword_t **q, const AetherWorld *world)
{
    AetherXianPose pose;
    prim_t prim;
    color_t base;
    float cx = 320.0f + world->player.position.x * 9.0f;
    float ground = 420.0f;
    float ls, rs, arm, attack, apex;
    apex = world->player.apex_mode ? 1.0f : 0.0f;
    u32 coat = 0xFF171C20;
    u32 dark = 0xFF0B0E12;
    u32 skin = 0xFFB78B73;
    u32 red = 0xFF8E2935;
    aether_xian_pose(world, &pose);
    ls = pose.leg_swing;
    rs = -pose.leg_swing;
    arm = pose.arm_swing;
    attack = pose.attack_extension;
    if (apex > 0.0f) { coat = 0xFF10151D; dark = 0xFF05080D; red = 0xFFD72D4A; }

    prim.type = PRIM_TRIANGLE;
    prim.shading = PRIM_SHADE_FLAT;
    prim.mapping = DRAW_DISABLE;
    prim.fogging = DRAW_DISABLE;
    prim.blending = DRAW_DISABLE;
    prim.antialiasing = DRAW_ENABLE;
    prim.mapping_type = PRIM_MAP_ST;
    prim.colorfix = PRIM_UNFIXED;
    set_color(&base, 255, 255, 255);
    *q = draw_prim_start(*q, 0, &prim, &base);

    /* Legs: hips, knees and boots, animated by the walk/run cycle. */
    emit_segment(q, cx - 5, ground - 88, cx - 7 + ls * 24, ground - 43, 6, coat);
    emit_segment(q, cx - 7 + ls * 24, ground - 43, cx - 12 + ls * 38, ground - 5, 5, dark);
    emit_segment(q, cx + 5, ground - 88, cx + 7 + rs * 24, ground - 43, 6, coat);
    emit_segment(q, cx + 7 + rs * 24, ground - 43, cx + 12 + rs * 38, ground - 5, 5, dark);

    /* Torso, pelvis and shoulder silhouette. */
    emit_segment(q, cx, ground - 119, cx, ground - 76, 15, coat);
    emit_segment(q, cx - 13, ground - 113, cx + 13, ground - 113, 7, dark);
    emit_segment(q, cx - 8, ground - 78, cx + 8, ground - 78, 9, dark);

    /* Arms: right arm extends during the attack state. */
    emit_segment(q, cx - 13, ground - 112, cx - 22 - arm * 25,
                 ground - 86, 5, coat);
    emit_segment(q, cx - 22 - arm * 25, ground - 86,
                 cx - 24 - arm * 35, ground - 63, 4, skin);
    emit_segment(q, cx + 13, ground - 112, cx + 22 + attack * 24 + arm * 20,
                 ground - 88, 5, coat);
    emit_segment(q, cx + 22 + attack * 24 + arm * 20, ground - 88,
                 cx + 24 + attack * 48, ground - 67, 4, skin);

    /* Head and angular hair/face planes. */
    emit_triangle(q, cx - 9, ground - 139, cx + 9, ground - 139,
                  cx + 8, ground - 119, skin);
    emit_triangle(q, cx - 9, ground - 139, cx + 8, ground - 119,
                  cx - 8, ground - 119, skin);
    emit_triangle(q, cx - 11, ground - 139, cx, ground - 151,
                  cx + 11, ground - 139, dark);
    emit_triangle(q, cx - 11, ground - 139, cx - 8, ground - 132,
                  cx - 4, ground - 139, red);

    /* Shoulder accents evoke Xian's biological red-black combat design. */
    emit_triangle(q, cx + 9, ground - 116, cx + 19, ground - 111,
                  cx + 12, ground - 104, red);
    /* Apex Bio-Form: layered mantle, plated chest and asymmetric armor. */
    emit_triangle(q, cx - 14, ground - 116, cx - 27, ground - 101,
                  cx - 20, ground - 74, dark);
    emit_triangle(q, cx - 20, ground - 74, cx - 27, ground - 101,
                  cx - 31, ground - 59, coat);
    emit_triangle(q, cx + 14, ground - 116, cx + 27, ground - 101,
                  cx + 20, ground - 74, dark);
    emit_triangle(q, cx + 20, ground - 74, cx + 27, ground - 101,
                  cx + 31, ground - 59, coat);

    /* Segmented chest plates and glowing sternum channel. */
    emit_triangle(q, cx - 10, ground - 115, cx, ground - 109,
                  cx - 7, ground - 91, 0xFF303A43);
    emit_triangle(q, cx + 10, ground - 115, cx, ground - 109,
                  cx + 7, ground - 91, 0xFF303A43);
    emit_triangle(q, cx - 2, ground - 108, cx + 2, ground - 108,
                  cx + 1, ground - 91, 0xFFB83D4A);
    emit_triangle(q, cx - 2, ground - 108, cx + 1, ground - 91,
                  cx - 1, ground - 91, 0xFF6D1728);

    /* Armored forearm and retractable bio-blade; extends on Cross attack. */
    emit_triangle(q, cx + 20, ground - 91, cx + 30, ground - 83,
                  cx + 26 + attack * 18, ground - 68, 0xFF252D35);
    emit_triangle(q, cx + 26 + attack * 18, ground - 68,
                  cx + 30 + attack * 42, ground - 48,
                  cx + 22 + attack * 37, ground - 65, red);
    emit_triangle(q, cx + 22 + attack * 37, ground - 65,
                  cx + 30 + attack * 42, ground - 48,
                  cx + 27 + attack * 47, ground - 74, 0xFFCE4650);
    emit_triangle(q, cx - 27, ground - 103, cx - 35, ground - 96,
                  cx - 30, ground - 86, 0xFF8E2935);

    /* Reinforced knee guards, shin ridges and angular boot shells. */
    emit_triangle(q, cx - 12 + ls * 38, ground - 43,
                  cx - 5 + ls * 24, ground - 51,
                  cx - 1 + ls * 24, ground - 41, 0xFF414B55);
    emit_triangle(q, cx + 12 + rs * 38, ground - 43,
                  cx + 5 + rs * 24, ground - 51,
                  cx + 1 + rs * 24, ground - 41, 0xFF414B55);
    emit_triangle(q, cx - 15 + ls * 38, ground - 5,
                  cx - 4 + ls * 38, ground - 5,
                  cx - 9 + ls * 38, ground - 13, 0xFF161B22);
    emit_triangle(q, cx + 9 + rs * 38, ground - 5,
                  cx + 15 + rs * 38, ground - 5,
                  cx + 4 + rs * 38, ground - 13, 0xFF161B22);

    /* Apex transformation: crown horns, expanded back mantle and bio-wings. */
    if (apex > 0.0f) {
        emit_triangle(q, cx - 8, ground - 146, cx - 17, ground - 163,
                      cx - 3, ground - 153, 0xFF252D38);
        emit_triangle(q, cx + 8, ground - 146, cx + 17, ground - 163,
                      cx + 3, ground - 153, 0xFF252D38);
        emit_triangle(q, cx - 15, ground - 113, cx - 43, ground - 124,
                      cx - 34, ground - 91, 0xFF161D28);
        emit_triangle(q, cx - 34, ground - 91, cx - 43, ground - 124,
                      cx - 49, ground - 62, 0xFF252D38);
        emit_triangle(q, cx + 15, ground - 113, cx + 43, ground - 124,
                      cx + 34, ground - 91, 0xFF161D28);
        emit_triangle(q, cx + 34, ground - 91, cx + 43, ground - 124,
                      cx + 49, ground - 62, 0xFF252D38);
        emit_triangle(q, cx - 5, ground - 118, cx, ground - 128,
                      cx + 5, ground - 118, 0xFFD72D4A);
        emit_triangle(q, cx - 5, ground - 118, cx + 5, ground - 118,
                      cx, ground - 105, 0xFFFF6976);
        emit_segment(q, cx - 18, ground - 102, cx - 34, ground - 70,
                     3, 0xFFB72B43);
        emit_segment(q, cx + 18, ground - 102, cx + 34, ground - 70,
                     3, 0xFFB72B43);
    }

    /* Small bio-energy vents on shoulder and mantle edges. */
    emit_triangle(q, cx + 18, ground - 112, cx + 24, ground - 108,
                  cx + 20, ground - 102, 0xFFD34C58);
    emit_triangle(q, cx - 25, ground - 98, cx - 29, ground - 88,
                  cx - 23, ground - 84, 0xFFB83D4A);
    *q = draw_prim_end(*q, 2, DRAW_RGBAQ_REGLIST);
}

static void init_graphics(void)
{
    g_frame.width = 640;
    g_frame.height = 448;
    g_frame.mask = 0;
    g_frame.psm = GS_PSM_32;
    g_frame.address = graph_vram_allocate(g_frame.width, g_frame.height,
                                          g_frame.psm, GRAPH_ALIGN_PAGE);

    g_z.enable = 0;
    g_z.address = 0;
    g_z.mask = 0;
    g_z.zsm = 0;

    dma_channel_initialize(DMA_CHANNEL_GIF, 0, 0);
    dma_channel_fast_waits(DMA_CHANNEL_GIF);
    graph_initialize(g_frame.address, g_frame.width, g_frame.height,
                     g_frame.psm, 0, 0);

    /* Reserve enough GIF packet space for the complete city frame. */
    g_packet = packet_init(512, PACKET_NORMAL);
    {
        qword_t *q = g_packet->data;
        q = draw_setup_environment(q, 0, &g_frame, &g_z);
        q = draw_primitive_xyoffset(q, 0, 2048.0f - 320.0f,
                                    2048.0f - 224.0f);
        q = draw_finish(q);
        dma_channel_send_normal(DMA_CHANNEL_GIF, g_packet->data,
                                q - g_packet->data, 0, 0);
        draw_wait_finish();
    }
}

static void render_scene(void)
{
    qword_t *q;
    int i;
    static const int bx[8] = {18, 82, 151, 226, 386, 454, 525, 590};
    static const int bw[8] = {48, 55, 58, 60, 58, 62, 54, 38};
    static const int bh[8] = {115, 165, 132, 190, 148, 205, 160, 120};

    dma_wait_fast();
    q = g_packet->data;
    q = draw_clear(q, 0, 0, 0, 640, 448, 12, 20, 31);

    /* Distant skyline and atmospheric horizon. */
    q = fill_rect(q, 0, 176, 640, 300, 24, 35, 48);
    for (i = 0; i < 8; ++i) {
        int top = 275 - bh[i];
        u8 shade = (u8)(43 + (i * 3));
        q = fill_rect(q, (float)bx[i], (float)top,
                      (float)(bx[i] + bw[i]), 276.0f,
                      shade, (u8)(shade + 8), (u8)(shade + 14));
        q = fill_rect(q, (float)(bx[i] + 5), (float)(top + 12),
                      (float)(bx[i] + bw[i] - 5), (float)(top + 15),
                      105, 126, 137);
        /* Lit windows. */
        q = fill_rect(q, (float)(bx[i] + 8), (float)(top + 28),
                      (float)(bx[i] + 13), (float)(top + 34), 174, 151, 102);
        q = fill_rect(q, (float)(bx[i] + 22), (float)(top + 28),
                      (float)(bx[i] + 27), (float)(top + 34), 174, 151, 102);
    }

    /* Street, sidewalks, lane markings. */
    q = fill_rect(q, 0, 300, 640, 448, 37, 42, 48);
    q = fill_rect(q, 0, 300, 640, 308, 78, 81, 82);
    q = fill_rect(q, 0, 438, 640, 448, 78, 81, 82);
    for (i = 0; i < 6; ++i)
        q = fill_rect(q, (float)(28 + i * 112), 370,
                      (float)(82 + i * 112), 374, 178, 166, 132);

    /* Xian Nan Lian - procedural low-poly articulated character mesh. */
    draw_xian(&q, &g_world);

    /* Original biomass hunters with health bars. */
    for (i=0;i<AETHER_ENEMY_COUNT;i++) if(g_world.enemies[i].active) {
        float ex=320.0f+(g_world.enemies[i].position.x-g_world.player.position.x)*9.0f;
        float ey=405.0f-g_world.enemies[i].position.z*2.0f;
        emit_triangle(&q,ex-9,ey-5,ex,ey-25,ex+9,ey-5,0xFF202A35);
        emit_triangle(&q,ex-9,ey-5,ex+9,ey-5,ex+6,ey+9,0xFF111820);
        emit_triangle(&q,ex-4,ey-15,ex+4,ey-15,ex,ey-8,0xFFE04452);
        q=fill_rect(q,ex-8,ey-31,ex+8,ey-28,35,25,30);
        q=fill_rect(q,ex-7,ey-30,ex-7+(int)(g_world.enemies[i].health*0.14f),ey-29,210,55,65);
    }
    if(g_world.tendril_timer>0.0f) { int ax=320+(int)(g_world.player.position.x*9.0f); emit_segment(&q,ax+18,365,ax+82,350,4,0xFFB92E48); emit_segment(&q,ax+82,350,ax+112,337,2,0xFFE64B60); }
    if(g_world.absorb_timer>0.0f) { int ax=320+(int)(g_world.player.position.x*9.0f); emit_segment(&q,ax-24,370,ax-8,340,3,0xFFCE4355); emit_segment(&q,ax+24,370,ax+8,340,3,0xFFCE4355); }
    /* Target-lock reticle tracks the selected living enemy. */
    if (g_world.lock_on && g_world.target_index < AETHER_ENEMY_COUNT && g_world.enemies[g_world.target_index].active) {
        float tx=320.0f+(g_world.enemies[g_world.target_index].position.x-g_world.player.position.x)*9.0f;
        float ty=405.0f-g_world.enemies[g_world.target_index].position.z*2.0f;
        emit_segment(&q,tx-13,ty-18,tx-7,ty-18,2,0xFFFF5365);
        emit_segment(&q,tx+7,ty-18,tx+13,ty-18,2,0xFFFF5365);
        emit_segment(&q,tx-13,ty-18,tx-13,ty-10,2,0xFFFF5365);
        emit_segment(&q,tx+13,ty-18,tx+13,ty-10,2,0xFFFF5365);
        emit_segment(&q,tx-13,ty+4,tx-7,ty+4,2,0xFFFF5365);
        emit_segment(&q,tx+7,ty+4,tx+13,ty+4,2,0xFFFF5365);
        emit_segment(&q,tx-13,ty+4,tx-13,ty-4,2,0xFFFF5365);
        emit_segment(&q,tx+13,ty+4,tx+13,ty-4,2,0xFFFF5365);
    }
    /* Bio-Dash feedback and cooldown strip. */
    if (g_world.dash_timer > 0.0f) {
        int dx = 320 + (int)(g_world.player.position.x * 9.0f);
        emit_segment(&q, dx - 34, 405, dx - 66, 412, 3, 0xFFB82D4A);
        emit_segment(&q, dx + 34, 405, dx + 66, 412, 3, 0xFFE64B60);
    }
    q = fill_rect(q, 18, 58, 138, 63, 35, 39, 43);
    q = fill_rect(q, 20, 60, 20 + (int)((1.0f - (g_world.dash_cooldown / 0.75f)) * 116.0f), 61,
                  185, 75, 105);
    /* Prototype status bars: health and biomass. */
    q = fill_rect(q, 18, 30, 138, 38, 35, 39, 43);
    q = fill_rect(q, 20, 32, 20 + (int)(g_world.player.health * 1.16f), 36,
                  160, 48, 55);
    q = fill_rect(q, 18, 44, 138, 52, 35, 39, 43);
    q = fill_rect(q, 20, 46, 20 + (int)(g_world.player.biomass * 1.16f), 50,
                  54, 145, 105);
    if (g_world.player.attacking) {
        int ax = 320 + (int)(g_world.player.position.x * 9.0f);
        q = fill_rect(q, (float)(ax + 16), 344, (float)(ax + 47), 350,
                      170, 48, 55);
        q = fill_rect(q, (float)(ax + 26), 334, (float)(ax + 50), 340,
                      220, 105, 80);
    }
    if (g_world.player.apex_mode) {
        q = fill_rect(q, 500, 28, 622, 34, 45, 15, 27);
        q = fill_rect(q, 502, 30, 618, 32, 220, 45, 66);
    }
    /* Minimal HUD identity mark. */
    q = fill_rect(q, 18, 18, 210, 20, 142, 44, 54);
    q = fill_rect(q, 18, 18, 20, 42, 142, 44, 54);
    q = draw_finish(q);
    dma_channel_send_normal(DMA_CHANNEL_GIF, g_packet->data,
                            q - g_packet->data, 0, 0);
    draw_wait_finish();
    graph_wait_vsync();
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    aether_world_init(&g_world);
    init_graphics();
    if (!aether_input_init())
        printf("AETHER: controller unavailable; demo mode.\\n");

    printf("AETHER Prototype 1 - GS scene initialized.\n");
    printf("Xian Nan Lian / original urban block.\n");

    for (;;) {
        aether_world_update(&g_world, 1.0f / 60.0f, aether_input_read());
        render_scene();
    }
    return 0;
}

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

    /* Xian Nan Lian - temporary gameplay-scale silhouette. */
    {
        int px = 320 + (int)(g_world.player.position.x * 9.0f);
        q = fill_rect(q, (float)(px - 15), 330, (float)(px + 15), 390, 14, 18, 24);
        q = fill_rect(q, (float)(px - 11), 313, (float)(px + 11), 337, 18, 23, 30);
        q = fill_rect(q, (float)(px - 19), 350, (float)(px + 19), 363, 25, 31, 39);
        q = fill_rect(q, (float)(px - 13), 387, (float)(px - 3), 421, 10, 13, 18);
        q = fill_rect(q, (float)(px + 3), 387, (float)(px + 13), 421, 10, 13, 18);
        q = fill_rect(q, (float)(px - 10), 319, (float)(px + 10), 322, 117, 42, 48);
    }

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

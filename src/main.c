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
#include "story.h"
#include "skills.h"
#include "regions.h"
#include "language.h"
#include "commerce.h"
#include "video.h"
#include "mc_save.h"
#include "coop_session.h"
#include "appearance.h"
#include "relationship.h"
#include "npc_world.h"
#include "avatar_catalog.h"
#include "economy.h"
#include "indonesia.h"
#include "effects.h"
#include "vehicle_damage.h"
#include "traffic.h"
#include "weather.h"

static AetherWorld g_world;
static AetherEffects g_effects;
static AetherVehicleDamage g_vehicle_damage;
static AetherTraffic g_traffic;
static AetherWeather g_weather;
static u8 g_vehicle_explosion_emitted;
static u32 g_effect_kill_snapshot;
static AetherStory g_story;
static AetherSkillState g_skills;
static AetherRegionState g_regions;
static AetherLanguage g_language;
static AetherCommerce g_commerce;
static AetherEconomy g_economy;
static AetherIndonesiaState g_indonesia;
static float g_economy_clock;
static AetherCoopSession g_coop;
static AetherAppearance g_appearance;
static AetherRelationshipSystem g_relationships;
static u8 g_avatar_active;
static u8 g_avatar_costume;
static u16 g_previous_salon_buttons;
static u8 g_shop_category;
static u8 g_shop_cursor;
static u8 g_vehicle_mode;
static u8 g_home_interior;
static float g_vehicle_x = 2.0f;
static float g_vehicle_z = 3.5f;
static float g_home_return_x;
static float g_home_return_z;
static u16 g_previous_interaction_buttons;
static u16 g_previous_npc_buttons;
static u8 g_near_npc = AETHER_NPC_NONE;
static u8 g_memory_card_ready;
#define AETHER_STARTER_CAR_X 2.0f
#define AETHER_STARTER_CAR_Z 3.5f
static const float s_home_door_x[AETHER_HOME_COUNT] =
    {-12.0f, -3.0f, 8.0f, 17.0f, 19.0f, -18.0f, 9.0f, -10.0f};
static const float s_home_door_z[AETHER_HOME_COUNT] =
    {-13.0f, -16.0f, -11.0f, -6.0f, 9.0f, 7.0f, 14.0f, 12.0f};

static float current_home_x(void)
{
    return g_commerce.current_home < AETHER_HOME_COUNT ?
        s_home_door_x[g_commerce.current_home] : 0.0f;
}
static float current_home_z(void)
{
    return g_commerce.current_home < AETHER_HOME_COUNT ?
        s_home_door_z[g_commerce.current_home] : 0.0f;
}
static framebuffer_t g_frame;
static zbuffer_t g_z;
static packet_t *g_packet;
/* Universal safe video profile: follow the console's ROM region. */
static int g_video_region;
static float g_video_delta;
static u32 g_weather_frame;

static void save_campaign_to_card(void);

typedef struct { float x, y; int valid; } AetherScreenPoint;
static AetherScreenPoint project_city_vertex(float x, float y, float z);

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

/* Compact 5x7 uppercase bitmap font for readable in-game mission text. */
static const u8 s_font5x7[36][7] = {
    {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},
    {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
};

static int font_index(char ch)
{
    if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 'a' + 'A');
    if (ch >= 'A' && ch <= 'Z') return ch - 'A';
    if (ch >= '0' && ch <= '9') return 26 + ch - '0';
    return -1;
}

static qword_t *draw_bitmap_text(qword_t *q, float x, float y,
                                 const char *text, int max_chars,
                                 u8 r, u8 g, u8 b)
{
    int n;
    for (n = 0; text[n] && n < max_chars; n++) {
        int glyph = font_index(text[n]);
        int row, col;
        if (glyph < 0) continue;
        /* Merge vertical pixel runs into one GS rectangle per run. */
        for (col = 0; col < 5; col++) {
            row = 0;
            while (row < 7) {
                int start;
                if (!(s_font5x7[glyph][row] & (1u << (4 - col)))) {
                    row++;
                    continue;
                }
                start = row;
                while (row < 7 &&
                       (s_font5x7[glyph][row] & (1u << (4 - col))))
                    row++;
                q = fill_rect(q, x + (float)(n * 6 + col),
                              y + (float)start,
                              x + (float)(n * 6 + col + 1),
                              y + (float)row, r, g, b);
            }
        }
    }
    return q;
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


/* Screen-space weather uses a fixed particle budget and no per-frame allocation. */
static u32 weather_visual_hash(u32 value)
{
    value ^= value >> 16;
    value *= 0x7feb352du;
    value ^= value >> 15;
    value *= 0x846ca68bu;
    return value ^ (value >> 16);
}

static qword_t *draw_weather_overlay(qword_t *q)
{
    u32 i, count, seed;
    float intensity = g_weather.intensity;
    if (intensity < 0.0f) intensity = 0.0f;
    if (intensity > 1.0f) intensity = 1.0f;
    if (g_weather.type == AETHER_WEATHER_RAIN || g_weather.type == AETHER_WEATHER_STORM) {
        count = 8u + (u32)(intensity * (g_weather.type == AETHER_WEATHER_STORM ? 22.0f : 16.0f));
        if (count > 30u) count = 30u;
        for (i = 0u; i < count; ++i) {
            seed = weather_visual_hash(i * 977u + 0x51u);
            {
                u32 speed = g_weather.type == AETHER_WEATHER_STORM ? 9u : 6u;
                float x = (float)((seed % 640u + g_weather_frame * 2u) % 640u);
                float y = (float)(((seed >> 10) % 448u + g_weather_frame * speed) % 448u);
                float length = g_weather.type == AETHER_WEATHER_STORM ? 11.0f : 7.0f;
                q = fill_rect(q, x, y, x + 1.0f, y + length, 125, 175, 220);
            }
        }
    } else if (g_weather.type == AETHER_WEATHER_SNOW) {
        count = 8u + (u32)(intensity * 18.0f);
        if (count > 26u) count = 26u;
        for (i = 0u; i < count; ++i) {
            seed = weather_visual_hash(i * 1597u + 0xA7u);
            {
                float x = (float)((seed % 640u + g_weather_frame) % 640u);
                float y = (float)(((seed >> 9) % 448u + g_weather_frame * 2u) % 448u);
                q = fill_rect(q, x, y, x + 2.0f, y + 2.0f, 225, 235, 245);
            }
        }
    } else if (g_weather.type == AETHER_WEATHER_FOG) {
        q = fill_rect(q, 0.0f, 120.0f, 640.0f, 185.0f, 115, 125, 135);
        q = fill_rect(q, 0.0f, 265.0f, 640.0f, 315.0f, 105, 115, 125);
    }
    g_weather_frame++;
    return q;
}

static void draw_xian(qword_t **q, const AetherWorld *world)
{
    AetherXianPose pose;
    prim_t prim;
    color_t base;
    AetherScreenPoint player_screen = project_city_vertex(world->player.position.x, world->player.position.y, world->player.position.z);
    float cx = player_screen.valid ? player_screen.x : 320.0f;
    float ground = player_screen.valid ? player_screen.y + 108.0f : 420.0f;
    float ls, rs, arm, attack, apex;
    int is_avatar = (world == &g_world && g_avatar_active);
    apex = world->player.apex_mode ? 1.0f : 0.0f;
    static const u32 skin_palette[6] = {0xFFE7B99A,0xFFD5A17F,0xFFB78B73,0xFF95674F,0xFF704B3B,0xFF493329};
    static const u32 hair_palette[8] = {0xFF17191E,0xFF3B241A,0xFF76502F,0xFFB58A4A,0xFFB9BFC8,0xFF7D2635,0xFF263E65,0xFFEEEEEA};
    u32 coat = 0xFF171C20;
    u32 dark = 0xFF0B0E12;
    u32 skin = skin_palette[g_appearance.skin_tone < 6u ? g_appearance.skin_tone : 2u];
    u32 hair = hair_palette[g_appearance.hair_color < 8u ? g_appearance.hair_color : 0u];
    u32 red = 0xFF8E2935;
    AetherAvatarPalette avatar_palette;
    float build_width = 1.0f + ((float)g_appearance.body_build - 2.0f) * 0.055f;
    if (is_avatar) { avatar_palette = aether_avatar_palette(g_avatar_costume); coat = avatar_palette.primary; dark = avatar_palette.secondary; red = avatar_palette.glow; hair = avatar_palette.hair; }
    aether_xian_pose(world, &pose);
    ls = pose.leg_swing;
    rs = -pose.leg_swing;
    arm = pose.arm_swing;
    attack = pose.attack_extension;
    /* Distinct low-cost silhouettes for jump, mantle and DNA-swing poses. */
    if (world->player.jumping) { ls = 0.78f; rs = -0.78f; arm = 0.82f; }
    if (world->player.parkour || world->player.climbing) { ls = 0.30f; rs = -0.30f; arm = 1.0f; }
    if (world->swinging) { ls = 0.92f; rs = -0.92f; arm = 1.15f; }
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

    if (is_avatar) {
        emit_triangle(q,cx-11,ground-139,cx,ground-151,cx+11,ground-139,avatar_palette.hair);
        emit_segment(q,cx-6,ground-132,cx-2,ground-132,2,0xFF54F4FF);
        emit_segment(q,cx+2,ground-132,cx+6,ground-132,2,0xFF54F4FF);
        emit_triangle(q,cx-5,ground-108,cx,ground-115,cx+5,ground-108,avatar_palette.glow);
        emit_triangle(q,cx-5,ground-108,cx+5,ground-108,cx,ground-98,0xFFB8FFFF);
        emit_segment(q,cx-18,ground-101,cx-29,ground-74,2,0xFF54DFFF);
        emit_segment(q,cx+18,ground-101,cx+29,ground-74,2,0xFF54DFFF);
    }
    /* Legs: hips, knees and boots, animated by the walk/run cycle. */
    emit_segment(q, cx - 5, ground - 88, cx - 7 + ls * 24, ground - 43, 6, coat);
    emit_segment(q, cx - 7 + ls * 24, ground - 43, cx - 12 + ls * 38, ground - 5, 5, dark);
    emit_segment(q, cx + 5, ground - 88, cx + 7 + rs * 24, ground - 43, 6, coat);
    emit_segment(q, cx + 7 + rs * 24, ground - 43, cx + 12 + rs * 38, ground - 5, 5, dark);

    /* Torso, pelvis and shoulder silhouette. */
    emit_segment(q, cx, ground - 119, cx, ground - 76, (int)(15.0f * build_width), coat);
    emit_segment(q, cx - 13 * build_width, ground - 113, cx + 13 * build_width, ground - 113, 7, dark);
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
    if (g_appearance.hair_style == 0u) {
        emit_triangle(q, cx - 11, ground - 139, cx, ground - 151, cx + 11, ground - 139, hair);
    } else if (g_appearance.hair_style < 4u) {
        emit_triangle(q, cx - 12, ground - 138, cx - 3, ground - 154, cx + 11, ground - 139, hair);
        emit_triangle(q, cx - 12, ground - 138, cx - 14, ground - 128, cx - 7, ground - 133, hair);
    } else if (g_appearance.hair_style < 8u) {
        emit_triangle(q, cx - 13, ground - 137, cx, ground - 156, cx + 13, ground - 137, hair);
        emit_triangle(q, cx - 13, ground - 137, cx - 10, ground - 119, cx - 7, ground - 137, hair);
    } else {
        emit_triangle(q, cx - 12, ground - 138, cx, ground - 148, cx + 12, ground - 138, hair);
        emit_triangle(q, cx + 5, ground - 138, cx + 14, ground - 125, cx + 8, ground - 130, hair);
    }
    emit_triangle(q, cx - 11, ground - 139, cx - 8, ground - 132,
                  cx - 4, ground - 139, red);

    /*
     * Face planes: subtle cheek shadow, brow, eyes, nose bridge and mouth.
     * This is a low-cost screen-space character pass, not a photoreal asset.
     */
    emit_triangle(q, cx - 8, ground - 130, cx - 1, ground - 126,
                  cx - 7, ground - 122, 0xFFB98269);
    emit_triangle(q, cx + 8, ground - 130, cx + 1, ground - 126,
                  cx + 7, ground - 122, 0xFFB98269);
    emit_segment(q, cx - 6, ground - 133, cx - 2, ground - 133,
                 1, 0xFF352A27);
    emit_segment(q, cx + 2, ground - 133, cx + 6, ground - 133,
                 1, 0xFF352A27);
    emit_segment(q, cx - 5, ground - 131, cx - 2, ground - 131,
                 2, 0xFFE8E2D8);
    emit_segment(q, cx + 2, ground - 131, cx + 5, ground - 131,
                 2, 0xFFE8E2D8);
    emit_segment(q, cx - 1, ground - 132, cx, ground - 127,
                 1, 0xFFE6B59A);
    emit_triangle(q, cx - 1, ground - 127, cx + 2, ground - 127,
                  cx + 1, ground - 125, 0xFF9B6856);
    emit_segment(q, cx - 3, ground - 122, cx + 3, ground - 122,
                 1, 0xFF70413D);
    emit_segment(q, cx - 9, ground - 134, cx - 10, ground - 128,
                 2, 0xFFC18B72);
    emit_segment(q, cx + 9, ground - 134, cx + 10, ground - 128,
                 2, 0xFFC18B72);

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
    /* Cloth folds, seams and directional highlights add material depth. */
    emit_segment(q, cx - 7, ground - 112, cx - 4, ground - 96,
                 1, 0xFF59616A);
    emit_segment(q, cx + 7, ground - 112, cx + 4, ground - 96,
                 1, 0xFF59616A);
    emit_segment(q, cx - 6, ground - 82, cx - 10, ground - 70,
                 1, 0xFF3D4650);
    emit_segment(q, cx + 6, ground - 82, cx + 10, ground - 70,
                 1, 0xFF3D4650);
    emit_segment(q, cx - 6 + ls * 24, ground - 45,
                 cx - 8 + ls * 30, ground - 18, 1, 0xFF68717B);
    emit_segment(q, cx + 6 + rs * 24, ground - 45,
                 cx + 8 + rs * 30, ground - 18, 1, 0xFF68717B);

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


/* Perspective-projected original city block. Geometry is transformed in software
 * and submitted as GS triangles, keeping the renderer compatible with PS2. */

static AetherScreenPoint project_city_vertex(float x, float y, float z)
{
    AetherScreenPoint p;
    float depth = g_world.camera.position.z - z;
    float focal = 285.0f;
    p.valid = depth > 1.4f;
    if (!p.valid) { p.x = p.y = 0.0f; return p; }
    p.x = 320.0f + (x - g_world.camera.position.x) * focal / depth;
    p.y = 310.0f - (y + depth * 0.19f) * focal / depth;
    return p;
}

static void emit_city_quad(qword_t **q, AetherScreenPoint a,
                           AetherScreenPoint b, AetherScreenPoint c,
                           AetherScreenPoint d, u32 color)
{
    if (!a.valid || !b.valid || !c.valid || !d.valid) return;
    emit_triangle(q,a.x,a.y,b.x,b.y,c.x,c.y,color);
    emit_triangle(q,a.x,a.y,c.x,c.y,d.x,d.y,color);
}

static void draw_city_3d(qword_t **q)
{
    int i;
    /* Perspective road plane and converging lane guides. */
    emit_triangle(q,0,250,640,250,640,448,0xFF242B34);
    emit_triangle(q,0,250,640,448,0,448,0xFF303943);
    emit_segment(q,320,252,320,448,2,0xFF77736B);
    emit_segment(q,294,254,170,448,2,0xFF555E66);
    emit_segment(q,346,254,470,448,2,0xFF555E66);

    /* Buildings are authored as box meshes with perspective and depth cues. */
    for (i=0;i<AETHER_BUILDING_COUNT;i++) {
        const AetherBuilding *b=&g_world.buildings[i];
        AetherWorldLod lod=aether_world_building_lod(&g_world,(u8)i,
            g_world.player.position.x,g_world.player.position.z);
        float x0=b->center.x-b->half_extent.x, x1=b->center.x+b->half_extent.x;
        float z0=b->center.z-b->half_extent.z, z1=b->center.z+b->half_extent.z;
        float y0=0.0f, y1=b->center.y+b->half_extent.y;
        if (b->collapse_stage>=3u) y1=0.45f;
        else if (b->collapse_stage==2u) y1=0.9f;
        else if (b->collapse_stage==1u) y1*=0.88f;
        AetherScreenPoint a=project_city_vertex(x0,y0,z1);
        AetherScreenPoint bb=project_city_vertex(x1,y0,z1);
        AetherScreenPoint c=project_city_vertex(x1,y1,z1);
        AetherScreenPoint d=project_city_vertex(x0,y1,z1);
        AetherScreenPoint e=project_city_vertex(x1,y0,z0);
        AetherScreenPoint ff=project_city_vertex(x1,y1,z0);
        AetherScreenPoint h=project_city_vertex(x0,y1,z0);
        u32 near_col=0xFF394957, side_col=0xFF202D39, roof_col=0xFF65717A;
        if (lod==AETHER_WORLD_LOD_CULLED) continue;
        if (b->collapse_stage==1u) { near_col=0xFF76513D; side_col=0xFF49352D; }
        if (b->collapse_stage>=2u) { near_col=0xFF514B46; side_col=0xFF393633; roof_col=0xFF665D55; }
        int row,col;
        if (i & 1) { near_col=0xFF46515B; side_col=0xFF29343F; }
        emit_city_quad(q,a,bb,c,d,near_col);
        emit_city_quad(q,bb,e,ff,c,side_col);
        emit_city_quad(q,d,c,ff,h,roof_col);
        /* Repeating windows are omitted on damaged/collapsed structures. */
        for(row=1;row<(lod==AETHER_WORLD_LOD_HIGH?5:3) && b->collapse_stage==0u;row++) {
            float wy=(float)row*(y1/5.5f);
            for(col=0;col<(lod==AETHER_WORLD_LOD_HIGH?2:1);col++) {
                float wx=x0+(x1-x0)*(0.28f+(float)col*0.42f);
                AetherScreenPoint w0=project_city_vertex(wx,wy,z1+0.012f);
                AetherScreenPoint w1=project_city_vertex(wx+0.45f,wy,z1+0.012f);
                AetherScreenPoint w2=project_city_vertex(wx+0.45f,wy+0.48f,z1+0.012f);
                AetherScreenPoint w3=project_city_vertex(wx,wy+0.48f,z1+0.012f);
                emit_city_quad(q,w0,w1,w2,w3,0xFFB49A68);
            }
        }
    }
}


static qword_t *draw_city_npcs(qword_t *q)
{
    u8 i;
    for (i = 0; i < AETHER_NPC_COUNT; ++i) {
        const AetherNpcProfile *npc = aether_npc_profile(i);
        AetherScreenPoint p;
        float scale, body, height;
        if (!npc) continue;
        p = project_city_vertex(npc->x, 1.0f, npc->z);
        if (!p.valid) continue;
        scale = 285.0f / (g_world.camera.position.z - npc->z);
        if (scale > 32.0f) scale = 32.0f;
        if (scale < 2.0f) continue;
        body = 4.0f * scale / 10.0f;
        height = 18.0f * scale / 10.0f;
        emit_triangle(&q, p.x - body, p.y + 7.0f, p.x, p.y - height,
                      p.x + body, p.y + 7.0f,
                      i == g_near_npc ? 0xFFB85A43 : 0xFF527A91);
        q = fill_rect(q, p.x - body * 0.55f, p.y - height - 5.0f,
                      p.x + body * 0.55f, p.y - height + 1.0f,
                      210, 177, 150);
        if (i == g_near_npc)
            emit_segment(&q, p.x - 7.0f, p.y - height - 10.0f,
                         p.x + 7.0f, p.y - height - 10.0f,
                         2.0f, 0xFFFFC36A);
    }
    if (g_near_npc < AETHER_NPC_COUNT) {
        const AetherNpcProfile *npc = aether_npc_profile(g_near_npc);
        const AetherRelationship *relationship =
            &g_relationships.people[g_near_npc];
        char line[48];
        if (npc && relationship->available) {
            q = fill_rect(q, 14, 376, 626, 434, 12, 17, 25);
            q = fill_rect(q, 14, 376, 626, 379, 170, 75, 55);
            q = draw_bitmap_text(q, 24, 385, npc->name, 24, 255, 205, 155);
            snprintf(line, sizeof(line), "AFFINITY %u STAGE %u",
                     (unsigned)relationship->affinity,
                     (unsigned)relationship->stage);
            q = draw_bitmap_text(q, 24, 398, line, 32, 205, 220, 230);
            q = draw_bitmap_text(q, 24, 411,
                "CROSS KIND L1 FLIRT R1 SORRY L2 INSULT", 44, 220, 225, 235);
            q = draw_bitmap_text(q, 24, 423,
                "TRIANGLE DATE 150AC CIRCLE CONSENT", 40, 220, 225, 235);
        }
    }
    return q;
}

static void init_graphics(void)
{
    /* Select the console's detected NTSC/PAL profile and safe interlaced output. */
    g_video_region = aether_video_region();
    g_video_delta = aether_video_fixed_step(g_video_region);
    g_frame.width = 640;
    g_frame.height = 448;
    g_frame.mask = 0;
    /* 16-bit color halves the GS framebuffer footprint versus 32-bit. */
    g_frame.psm = GS_PSM_16;
    g_frame.address = graph_vram_allocate(g_frame.width, g_frame.height,
                                          g_frame.psm, GRAPH_ALIGN_PAGE);

    g_z.enable = 0;
    g_z.address = 0;
    g_z.mask = 0;
    g_z.zsm = 0;

    dma_channel_initialize(DMA_CHANNEL_GIF, 0, 0);
    dma_channel_fast_waits(DMA_CHANNEL_GIF);
    if (!aether_video_initialize(g_frame.address, g_frame.width,
                                 g_frame.height, g_frame.psm)) {
        printf("AETHER: video initialization failed.\
");
    }

    /* Reserve enough GIF packet space for the complete city frame. */
    g_packet = packet_init(4096, PACKET_NORMAL);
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


static u8 shop_item_count(void)
{
    if (g_shop_category == 0) return AETHER_CLOTHING_COUNT;
    if (g_shop_category == 1) return AETHER_VEHICLE_COUNT;
    if (g_shop_category == 2) return AETHER_HOME_COUNT;
    if (g_shop_category == 3) return AETHER_SKILL_COUNT;
    return AETHER_CITY_ASSET_COUNT + 1u;
}

static const char *shop_item_name(u8 id, u32 *price)
{
    if (g_shop_category == 0) {
        const AetherClothingDef *d = aether_commerce_clothing(id);
        *price = d ? d->price : 0;
        return d ? d->name : "UNKNOWN";
    }
    if (g_shop_category == 1) {
        const AetherVehicleDef *d = aether_commerce_vehicle(id);
        *price = d ? d->price : 0;
        return d ? d->name : "UNKNOWN";
    }
    if (g_shop_category == 2) {
        const AetherHomeDef *d = aether_commerce_home(id);
        *price = d ? d->price : 0;
        return d ? d->name : "UNKNOWN";
    }
    if (g_shop_category == 4) {
        if (id == AETHER_CITY_ASSET_COUNT) {
            *price = 0u;
            return "BANK COLLECT";
        } else {
            const AetherCityAssetDef *d = aether_economy_asset(id);
            *price = aether_economy_upgrade_cost(id, g_economy.level[id]);
            return d ? d->name : "UNKNOWN";
        }
    }
    {
        const AetherSkillDef *d = aether_skills_get(id);
        *price = d ? d->cost : 0;
        return d ? d->name : "UNKNOWN";
    }
}

static void shop_confirm_selection(void)
{
    u8 id = g_shop_cursor;
    int changed = 0;
    if (g_shop_category == 0) {
        if (aether_commerce_buy_clothing(&g_commerce, id)) {
            (void)aether_commerce_equip_clothing(&g_commerce, id);
            changed = 1;
        }
    } else if (g_shop_category == 1) {
        if (aether_commerce_buy_vehicle(&g_commerce, id)) {
            (void)aether_commerce_select_vehicle(&g_commerce, id);
            changed = 1;
        }
    } else if (g_shop_category == 2) {
        if (aether_commerce_buy_home(&g_commerce, id)) {
            (void)aether_commerce_set_home(&g_commerce, id);
            changed = 1;
        }
    } else if (g_shop_category == 3) {
        changed = aether_skills_unlock(&g_skills, id);
    } else if (id == AETHER_CITY_ASSET_COUNT) {
        changed = aether_economy_collect_bank(&g_economy, &g_commerce.credits) > 0u;
    } else {
        changed = aether_economy_renovate(&g_economy, &g_commerce.credits, id);
    }
    if (changed) save_campaign_to_card();
}

static qword_t *draw_shop_menu(qword_t *q)
{
    char line[48];
    u32 price = 0;
    const char *name = shop_item_name(g_shop_cursor, &price);
    const char *category = g_shop_category == 0 ? "CLOTHING" :
                           (g_shop_category == 1 ? "VEHICLES" :
                           (g_shop_category == 2 ? "HOMES" :
                           (g_shop_category == 3 ? "SKILLS" : "CITY RENOVATION")));
    q = fill_rect(q, 132, 108, 508, 338, 12, 17, 25);
    q = fill_rect(q, 132, 108, 508, 112, 155, 42, 58);
    q = draw_bitmap_text(q, 150, 122, "AETHER CITY MARKET", 24, 245, 235, 225);
    q = draw_bitmap_text(q, 150, 140, category, 18, 255, 185, 105);
    q = draw_bitmap_text(q, 150, 164, name, 38, 235, 240, 245);
    if (g_shop_category == 3)
        snprintf(line, sizeof(line), "COST %lu SP", (unsigned long)price);
    else
        snprintf(line, sizeof(line), "PRICE %lu AC", (unsigned long)price);
    q = draw_bitmap_text(q, 150, 184, line, 30, 255, 190, 110);
    if (g_shop_category == 3)
        snprintf(line, sizeof(line), "SKILL POINTS %u", (unsigned)g_skills.skill_points);
    else
        snprintf(line, sizeof(line), "WALLET %lu AC", (unsigned long)g_commerce.credits);
    q = draw_bitmap_text(q, 150, 198, line, 30, 130, 225, 175);
    snprintf(line, sizeof(line), "ITEM %02u / %02u",
             (unsigned)(g_shop_cursor + 1), (unsigned)shop_item_count());
    q = draw_bitmap_text(q, 150, 220, line, 24, 195, 205, 220);
    if (g_shop_category == 4) {
        snprintf(line, sizeof(line), "BANK %lu AC / DAY %lu", (unsigned long)g_economy.bank_balance, (unsigned long)g_economy.daily_income);
        q = draw_bitmap_text(q, 150, 234, line, 24, 130, 225, 175);
        if (g_shop_cursor < AETHER_CITY_ASSET_COUNT) snprintf(line, sizeof(line), "RENOVATION LEVEL %u / 3", (unsigned)g_economy.level[g_shop_cursor]);
        else snprintf(line, sizeof(line), "COLLECT CITY INCOME");
        q = draw_bitmap_text(q, 150, 250, line, 24, 235, 215, 150);
    }
    q = draw_bitmap_text(q, 150, 274, "UP DOWN SELECT ITEM", 28, 220, 225, 235);
    q = draw_bitmap_text(q, 150, 288, "LEFT RIGHT CHANGE CATEGORY", 34, 220, 225, 235);
    q = draw_bitmap_text(q, 150, 302, "CROSS RENOVATE / COLLECT", 24, 220, 225, 235);
    q = draw_bitmap_text(q, 150, 316, "CIRCLE OR L3 CLOSE", 28, 220, 225, 235);
    return q;
}

static void update_shop_menu(u16 buttons, u16 *previous_buttons)
{
    u16 pressed = (u16)(buttons & (u16)(~*previous_buttons));
    if (pressed & AETHER_BTN_L3)
        g_commerce.menu_open = (u8)!g_commerce.menu_open;
    if (g_commerce.menu_open) {
        if (pressed & AETHER_BTN_UP) {
            if (g_shop_cursor == 0) g_shop_cursor = (u8)(shop_item_count() - 1);
            else g_shop_cursor--;
        }
        if (pressed & AETHER_BTN_DOWN) {
            g_shop_cursor = (u8)((g_shop_cursor + 1) % shop_item_count());
        }
        if (pressed & AETHER_BTN_LEFT) {
            g_shop_category = (u8)((g_shop_category + 4) % 5);
            g_shop_cursor = 0;
        }
        if (pressed & AETHER_BTN_RIGHT) {
            g_shop_category = (u8)((g_shop_category + 1) % 5);
            g_shop_cursor = 0;
        }
        if (pressed & AETHER_BTN_CROSS) shop_confirm_selection();
        if (pressed & AETHER_BTN_CIRCLE) g_commerce.menu_open = 0;
    }
    *previous_buttons = buttons;
}


static float distance_sq(float ax, float az, float bx, float bz)
{
    float dx = ax - bx, dz = az - bz;
    return dx * dx + dz * dz;
}


static int update_npc_interaction(u16 buttons)
{
    u16 pressed = (u16)(buttons & (u16)(~g_previous_npc_buttons));
    int consumed = 0;
    u8 nearest = AETHER_NPC_NONE;
    g_previous_npc_buttons = buttons;
    if (!g_home_interior && !g_vehicle_mode && !g_commerce.menu_open)
        nearest = aether_npc_nearest(g_world.player.position.x,
                                     g_world.player.position.z);
    g_near_npc = nearest;
    if (nearest >= AETHER_NPC_COUNT) return 0;
    if (pressed & AETHER_BTN_CROSS) {
        consumed = 1;
        if (aether_npc_apply_action(&g_relationships, nearest,
                AETHER_NPC_ACTION_KIND, &g_commerce.credits))
            save_campaign_to_card();
    } else if (pressed & AETHER_BTN_L1) {
        consumed = 1;
        if (aether_npc_apply_action(&g_relationships, nearest,
                AETHER_NPC_ACTION_FLIRT, &g_commerce.credits))
            save_campaign_to_card();
    } else if (pressed & AETHER_BTN_R1) {
        consumed = 1;
        if (aether_npc_apply_action(&g_relationships, nearest,
                AETHER_NPC_ACTION_APOLOGIZE, &g_commerce.credits))
            save_campaign_to_card();
    } else if (pressed & AETHER_BTN_L2) {
        consumed = 1;
        if (aether_npc_apply_action(&g_relationships, nearest,
                AETHER_NPC_ACTION_INSULT, &g_commerce.credits))
            save_campaign_to_card();
    } else if (pressed & AETHER_BTN_TRIANGLE) {
        consumed = 1;
        if (aether_npc_apply_action(&g_relationships, nearest,
                AETHER_NPC_ACTION_DATE, &g_commerce.credits))
            save_campaign_to_card();
    } else if (pressed & AETHER_BTN_CIRCLE) {
        consumed = 1;
        if (aether_npc_apply_action(&g_relationships, nearest,
                AETHER_NPC_ACTION_CONSENT, &g_commerce.credits))
            save_campaign_to_card();
    }
    return consumed;
}

static int aether_near_vehicle(void)
{
    return distance_sq(g_world.player.position.x, g_world.player.position.z,
                       g_vehicle_x, g_vehicle_z) < 5.0f;
}

static int aether_near_home(void)
{
    return distance_sq(g_world.player.position.x, g_world.player.position.z,
                       current_home_x(), current_home_z()) < 7.0f;
}

/* R3 is contextual: enter/exit a vehicle or home; otherwise it remains glide. */
static int update_world_interaction(u16 buttons)
{
    u16 pressed = (u16)(buttons & (u16)(~g_previous_interaction_buttons));
    int consumed_r3 = 0;
    if (pressed & AETHER_BTN_R3) {
        if (g_vehicle_mode) {
            g_vehicle_mode = 0;
            g_world.player.position.x = g_vehicle_x + 1.4f;
            g_world.player.position.z = g_vehicle_z;
            g_world.player.velocity.x = g_world.player.velocity.z = 0.0f;
            consumed_r3 = 1;
        } else if (g_home_interior) {
            g_home_interior = 0;
            g_world.player.position.x = g_home_return_x;
            g_world.player.position.z = g_home_return_z;
            g_world.player.position.y = 0.0f;
            consumed_r3 = 1;
        } else if (aether_near_vehicle() &&
                   g_commerce.selected_vehicle != AETHER_NO_SELECTION) {
            if (g_vehicle_damage.state != AETHER_VEHICLE_INTACT) {
                if (aether_vehicle_repair(&g_vehicle_damage,
                        &g_commerce.credits, 250u)) {
                    g_vehicle_explosion_emitted = 0u;
                    save_campaign_to_card();
                }
            } else if (aether_vehicle_can_drive(&g_vehicle_damage)) {
                g_vehicle_mode = 1;
            }
            consumed_r3 = 1;
        } else if (aether_near_home() &&
                   g_commerce.current_home != AETHER_NO_SELECTION) {
            g_home_return_x = g_world.player.position.x;
            g_home_return_z = g_world.player.position.z;
            g_home_interior = 1;
            g_world.player.position.x = 0.0f;
            g_world.player.position.y = 0.0f;
            g_world.player.position.z = 0.0f;
            g_world.player.velocity.x = g_world.player.velocity.z = 0.0f;
            consumed_r3 = 1;
        }
    }
    g_previous_interaction_buttons = buttons;
    return consumed_r3;
}

static void update_vehicle_driving(u16 buttons, float dt)
{
    const AetherVehicleDef *vehicle =
        aether_commerce_vehicle(g_commerce.selected_vehicle);
    float dx = 0.0f, dz = 0.0f;
    float speed = vehicle ? vehicle->speed * 8.0f : 8.0f;
    float next_x, next_z;
    int impact = 0;
    if (g_vehicle_damage.state == AETHER_VEHICLE_EXPLODED) {
        g_vehicle_mode = 0u;
        g_world.player.position.x = g_vehicle_x + 1.4f;
        g_world.player.position.y = 0.0f;
        g_world.player.position.z = g_vehicle_z;
        g_world.player.velocity.x = g_world.player.velocity.z = 0.0f;
        return;
    }
    if (!aether_vehicle_can_drive(&g_vehicle_damage)) {
        g_world.player.velocity.x = g_world.player.velocity.z = 0.0f;
        return;
    }
    if (g_vehicle_damage.state == AETHER_VEHICLE_DAMAGED) speed *= 0.72f;
    if (buttons & AETHER_BTN_LEFT) dx -= 1.0f;
    if (buttons & AETHER_BTN_RIGHT) dx += 1.0f;
    if (buttons & AETHER_BTN_UP) dz -= 1.0f;
    if (buttons & AETHER_BTN_DOWN) dz += 1.0f;
    if (buttons & AETHER_BTN_R1) speed *= 1.35f;
    if (dx != 0.0f && dz != 0.0f) { dx *= 0.7071f; dz *= 0.7071f; }
    next_x = g_vehicle_x + dx * speed * dt;
    next_z = g_vehicle_z + dz * speed * dt;
    if (next_x < -22.0f || next_x > 22.0f ||
        next_z < -22.0f || next_z > 22.0f) impact = 1;
    if (next_x < -22.0f) next_x = -22.0f;
    if (next_x >  22.0f) next_x = 22.0f;
    if (next_z < -22.0f) next_z = -22.0f;
    if (next_z >  22.0f) next_z = 22.0f;
    if (aether_world_vehicle_collision(&g_world,next_x,next_z,1.1f) ||
        aether_traffic_collision(&g_traffic,next_x,next_z,1.1f)) {
        impact = 1;
        next_x = g_vehicle_x;
        next_z = g_vehicle_z;
    }
    g_vehicle_x = next_x;
    g_vehicle_z = next_z;
    if (impact)
        (void)aether_vehicle_damage_apply(&g_vehicle_damage, speed * 2.5f);
    g_world.player.position.x = g_vehicle_x;
    g_world.player.position.y = 0.0f;
    g_world.player.position.z = g_vehicle_z;
    g_world.player.velocity.x = dx * speed;
    g_world.player.velocity.z = dz * speed;
    if (dx != 0.0f || dz != 0.0f) g_world.player.yaw = dx;
    g_world.camera.target.x = g_vehicle_x;
    g_world.camera.target.y = 1.0f;
    g_world.camera.target.z = g_vehicle_z;
    g_world.camera.position.x = g_vehicle_x;
    g_world.camera.position.y = 5.0f;
    g_world.camera.position.z = g_vehicle_z + 11.0f;
    g_world.previous_buttons = (u16)(buttons & (u16)(~AETHER_BTN_R3));
    g_world.frame++;
}

static void update_home_interior(u16 buttons, float dt)
{
    float dx = 0.0f, dz = 0.0f;
    if (buttons & AETHER_BTN_LEFT) dx -= 1.0f;
    if (buttons & AETHER_BTN_RIGHT) dx += 1.0f;
    if (buttons & AETHER_BTN_UP) dz -= 1.0f;
    if (buttons & AETHER_BTN_DOWN) dz += 1.0f;
    if (dx != 0.0f && dz != 0.0f) { dx *= 0.7071f; dz *= 0.7071f; }
    g_world.player.position.x += dx * 3.5f * dt;
    g_world.player.position.z += dz * 3.5f * dt;
    if (g_world.player.position.x < -4.0f) g_world.player.position.x = -4.0f;
    if (g_world.player.position.x >  4.0f) g_world.player.position.x =  4.0f;
    if (g_world.player.position.z < -3.0f) g_world.player.position.z = -3.0f;
    if (g_world.player.position.z >  3.0f) g_world.player.position.z =  3.0f;
    g_world.camera.target.x = g_world.player.position.x;
    g_world.camera.target.y = 1.0f;
    g_world.camera.target.z = g_world.player.position.z;
    g_world.camera.position.x = g_world.player.position.x;
    g_world.camera.position.y = 4.0f;
    g_world.camera.position.z = g_world.player.position.z + 9.0f;
    g_world.previous_buttons = (u16)(buttons & (u16)(~AETHER_BTN_R3));
    g_world.frame++;
}

static qword_t *draw_coop_partner(qword_t *q)
{
    AetherScreenPoint p;
    float s;
    AetherWorld player2_world;
    if (!g_coop.enabled || g_home_interior) return q;
    /* Reuse the authored Xian skeletal silhouette for the second operative. */
    player2_world = g_world;
    player2_world.player = g_coop.player2;
    draw_xian(&q, &player2_world);
    p = project_city_vertex(g_coop.player2.position.x, 1.0f,
                            g_coop.player2.position.z);
    if (!p.valid) return q;
    s = 10.0f / (g_world.camera.position.z - g_coop.player2.position.z);
    if (s < 0.3f) s = 0.3f;
    if (s > 1.4f) s = 1.4f;
    /* Cyan diamond is Player 2 until the full second character mesh is integrated. */
    emit_triangle(&q, p.x, p.y - 16.0f*s, p.x + 9.0f*s, p.y,
                  p.x, p.y + 13.0f*s, 0xFF39D9E6);
    emit_triangle(&q, p.x, p.y - 16.0f*s, p.x - 9.0f*s, p.y,
                  p.x, p.y + 13.0f*s, 0xFF168AAB);
    q = fill_rect(q, 500, 78, 622, 85, 35, 39, 43);
    q = fill_rect(q, 502, 80, 502 + (int)(116.0f * g_coop.player2.health / 100.0f), 83,
                  55, 175, 195);
    q = fill_rect(q, 500, 90, 622, 97, 35, 39, 43);
    q = fill_rect(q, 502, 92, 502 + (int)(116.0f * g_coop.player2.biomass / 100.0f), 95,
                  70, 150, 115);
    q = draw_bitmap_text(q, 500, 102, "P2 D PAD MOVE", 20, 205, 225, 235);
    q = draw_bitmap_text(q, 500, 112, "CROSS ATTACK", 20, 205, 225, 235);
    q = draw_bitmap_text(q, 500, 122, "TRIANGLE BIO", 20, 205, 225, 235);
    if (g_coop.out_of_range) {
        float dx = g_coop.player2.position.x - g_world.player.position.x;
        float dz = g_coop.player2.position.z - g_world.player.position.z;
        float ax = dx < 0.0f ? -dx : dx;
        float az = dz < 0.0f ? -dz : dz;
        float ex = 320.0f + dx * 5.0f;
        float ey = 224.0f + dz * 3.0f;
        if (ex < 24.0f) ex = 24.0f;
        if (ex > 616.0f) ex = 616.0f;
        if (ey < 72.0f) ey = 72.0f;
        if (ey > 400.0f) ey = 400.0f;
        if (ax >= az) {
            float sign = dx >= 0.0f ? 1.0f : -1.0f;
            emit_triangle(&q, ex + sign * 13.0f, ey,
                          ex - sign * 8.0f, ey - 9.0f,
                          ex - sign * 8.0f, ey + 9.0f, 0xFFFFBE55);
        } else {
            float sign = dz >= 0.0f ? 1.0f : -1.0f;
            emit_triangle(&q, ex, ey + sign * 13.0f,
                          ex - 9.0f, ey - sign * 8.0f,
                          ex + 9.0f, ey - sign * 8.0f, 0xFFFFBE55);
        }
        q = draw_bitmap_text(q, 490, 420, "P2 OUT OF RANGE", 20, 255, 190, 105);
    }
    return q;
}

static qword_t *draw_owned_vehicle(qword_t *q)
{
    const AetherVehicleDef *vehicle =
        aether_commerce_vehicle(g_commerce.selected_vehicle);
    float vx = g_vehicle_mode ? g_vehicle_x : AETHER_STARTER_CAR_X;
    float vz = g_vehicle_mode ? g_vehicle_z : AETHER_STARTER_CAR_Z;
    AetherScreenPoint p;
    float scale;
    if (!vehicle || g_home_interior) return q;
    p = project_city_vertex(vx, 0.35f, vz);
    if (!p.valid) return q;
    scale = 11.0f / (g_world.camera.position.z - vz);
    if (scale < 0.25f || scale > 2.2f) return q;
    if (vehicle->type == AETHER_VEHICLE_MOTORCYCLE) {
        q = fill_rect(q, p.x - 17.0f*scale, p.y + 7.0f*scale,
                      p.x - 9.0f*scale, p.y + 15.0f*scale, 12, 15, 20);
        q = fill_rect(q, p.x + 9.0f*scale, p.y + 7.0f*scale,
                      p.x + 17.0f*scale, p.y + 15.0f*scale, 12, 15, 20);
        q = fill_rect(q, p.x - 12.0f*scale, p.y + 2.0f*scale,
                      p.x + 12.0f*scale, p.y + 8.0f*scale, 165, 42, 58);
        q = fill_rect(q, p.x - 3.0f*scale, p.y - 5.0f*scale,
                      p.x + 5.0f*scale, p.y + 4.0f*scale, 40, 48, 58);
    } else {
        q = fill_rect(q, p.x - 23.0f*scale, p.y + 4.0f*scale,
                      p.x - 13.0f*scale, p.y + 14.0f*scale, 10, 13, 18);
        q = fill_rect(q, p.x + 13.0f*scale, p.y + 4.0f*scale,
                      p.x + 23.0f*scale, p.y + 14.0f*scale, 10, 13, 18);
        q = fill_rect(q, p.x - 27.0f*scale, p.y - 1.0f*scale,
                      p.x + 27.0f*scale, p.y + 9.0f*scale, 135, 35, 52);
        q = fill_rect(q, p.x - 15.0f*scale, p.y - 9.0f*scale,
                      p.x + 15.0f*scale, p.y - 1.0f*scale, 48, 68, 82);
    }
    return q;
}

static qword_t *draw_home_interior(qword_t *q)
{
    q = fill_rect(q, 0, 0, 640, 448, 18, 25, 35);
    q = fill_rect(q, 28, 34, 612, 350, 48, 58, 67);
    q = fill_rect(q, 28, 34, 612, 42, 155, 43, 58);
    q = fill_rect(q, 28, 350, 612, 448, 31, 37, 43);
    q = fill_rect(q, 52, 80, 230, 220, 31, 43, 54);
    q = fill_rect(q, 410, 78, 570, 190, 30, 42, 50);
    q = fill_rect(q, 250, 250, 390, 286, 80, 57, 48);
    q = fill_rect(q, 265, 225, 375, 252, 100, 72, 57);
    q = draw_bitmap_text(q, 52, 54,
        aether_commerce_home(g_commerce.current_home)->name, 32, 245, 235, 225);
    q = draw_bitmap_text(q, 52, 94, "WARDROBE", 16, 235, 200, 145);
    q = draw_bitmap_text(q, 52, 112, "SALON D-PAD HAIR STYLE", 24, 220, 190, 145);
    q = draw_bitmap_text(q, 52, 124, "UP COLOR DOWN SKIN L1 BODY R1 FACE", 34, 220, 190, 145);
    q = draw_bitmap_text(q, 52, 136, "COST HAIR 180 DYE 260 SKIN 350", 32, 220, 190, 145);
    q = draw_bitmap_text(q, 52, 148, "BODY 500 FACE 420 CREDITS", 28, 220, 190, 145);
    q = draw_bitmap_text(q, 425, 94, "GARAGE", 16, 235, 200, 145);
    q = draw_bitmap_text(q, 260, 306, "RECOVERY AND SAFEHOUSE", 28, 220, 225, 235);
    q = draw_bitmap_text(q, 52, 372, "D PAD EXPLORE ROOM", 24, 220, 225, 235);
    q = draw_bitmap_text(q, 52, 390, "R3 EXIT HOME", 18, 255, 185, 105);
    return q;
}


static void save_campaign_to_card(void)
{
    AetherSaveData data;
    if (!g_memory_card_ready) return;
    data.mission_index = g_story.mission_index;
    data.total_kills = g_world.total_kills;
    data.credits = g_commerce.credits;
    data.clothing_owned = g_commerce.clothing_owned;
    data.vehicles_owned = g_commerce.vehicles_owned;
    data.homes_owned = g_commerce.homes_owned;
    data.equipped_clothing = g_commerce.equipped_clothing;
    data.selected_vehicle = g_commerce.selected_vehicle;
    data.current_home = g_commerce.current_home;
    data.garage_capacity = g_commerce.garage_capacity;
    data.player_x = g_world.player.position.x;
    data.player_y = g_world.player.position.y;
    data.player_z = g_world.player.position.z;
    data.health = g_world.player.health;
    data.biomass = g_world.player.biomass;
    data.appearance = g_appearance;
    data.relationships = g_relationships;
    data.avatar_active = g_avatar_active;
    data.avatar_costume = g_avatar_costume;
    data.skill_unlocked_mask = g_skills.unlocked_mask;
    data.economy = g_economy;
    data.indonesia = g_indonesia;
    data.vehicle_health = (u8)(g_vehicle_damage.health + 0.5f);
    data.vehicle_state = g_vehicle_damage.state;
    data.campaign_complete = g_story.campaign_complete;
    data.mission_kill_progress = 0u;
    if (!g_story.campaign_complete) {
        const AetherStoryMission *current = aether_story_current(&g_story);
        u32 progress = g_world.total_kills >= g_story.mission_start_kills ?
            g_world.total_kills - g_story.mission_start_kills : 0u;
        if (progress > current->required_kills) progress = current->required_kills;
        data.mission_kill_progress = (u8)progress;
    }
    (void)aether_mc_save_write(&data);
}

static void load_campaign_from_card(void)
{
    AetherSaveData data;
    if (!g_memory_card_ready || !aether_mc_save_read(&data)) return;
    if (data.mission_index >= AETHER_STORY_MISSION_COUNT) return;
    g_story.mission_index = data.mission_index;
    g_story.mission_start_kills = data.total_kills >= data.mission_kill_progress ?
        data.total_kills - data.mission_kill_progress : data.total_kills;
    g_story.confirmed_kills = data.total_kills;
    g_story.campaign_complete = data.campaign_complete;
    g_story.mission_changed = 1;
    g_world.total_kills = data.total_kills;
    g_world.player.position.x = data.player_x;
    g_world.player.position.y = data.player_y;
    g_world.player.position.z = data.player_z;
    g_world.player.health = data.health;
    g_world.player.biomass = data.biomass;
    if (aether_appearance_valid(&data.appearance)) g_appearance = data.appearance;
    g_relationships = data.relationships;
    g_avatar_active = data.avatar_active;
    g_avatar_costume = data.avatar_costume;
    g_skills.unlocked_mask = data.skill_unlocked_mask ? data.skill_unlocked_mask : 1u;
    g_commerce.credits = data.credits;
    g_commerce.clothing_owned = data.clothing_owned;
    g_commerce.vehicles_owned = data.vehicles_owned;
    g_commerce.homes_owned = data.homes_owned;
    g_commerce.equipped_clothing = data.equipped_clothing;
    g_commerce.selected_vehicle = data.selected_vehicle;
    g_commerce.current_home = data.current_home;
    g_commerce.garage_capacity = data.garage_capacity;
    g_commerce.last_rewarded_kill = data.total_kills;
    g_economy = data.economy;
    g_indonesia = data.indonesia;
    aether_vehicle_damage_init(&g_vehicle_damage);
    g_vehicle_damage.health = (float)data.vehicle_health;
    g_vehicle_damage.state = data.vehicle_state;
    if (g_vehicle_damage.state == AETHER_VEHICLE_DISABLED)
        g_vehicle_damage.explosion_timer = 0.75f;
    g_vehicle_damage.hit_cooldown = 0.0f;
    g_vehicle_explosion_emitted = (u8)(g_vehicle_damage.state == AETHER_VEHICLE_EXPLODED);
}

static void render_scene(void)
{
    qword_t *q;
    int i;
    dma_wait_fast();
    q = g_packet->data;
    q = draw_clear(q, 0, 0, 0, 640, 448, 8, 13, 21);
    draw_city_3d(&q);
    for (i=0;i<(int)AETHER_TRAFFIC_COUNT;i++) {
        const AetherTrafficCar *car=&g_traffic.cars[i];
        AetherScreenPoint p;
        if (!car->active) continue;
        p=project_city_vertex(car->x,0.45f,car->z);
        if (p.valid && aether_effects_screen_visible(p.x,p.y,640.0f,448.0f,12.0f))
            q=fill_rect(q,p.x-5.0f,p.y-3.0f,p.x+5.0f,p.y+3.0f,
                car->lane?65:105,car->lane?135:95,car->lane?185:115);
    }
    for (i = 0; i < (int)AETHER_EFFECT_CAPACITY; ++i) {
        const AetherEffect *effect = aether_effects_get(&g_effects, (u32)i);
        AetherScreenPoint ep;
        AetherEffectLod lod;
        float half;
        lod = aether_effects_lod(effect, g_world.player.position.x,
                                 g_world.player.position.y,
                                 g_world.player.position.z);
        if (lod == AETHER_EFFECT_LOD_CULLED) continue;
        ep = project_city_vertex(effect->x, effect->y, effect->z);
        if (!ep.valid || !aether_effects_screen_visible(ep.x, ep.y, 640.0f, 448.0f, 8.0f)) continue;
        half = effect->size * (lod == AETHER_EFFECT_LOD_FULL ? 1.4f : 0.75f);
        if (effect->type == AETHER_EFFECT_FLASH)
            q = fill_rect(q, ep.x-half, ep.y-half, ep.x+half, ep.y+half, 255, 190, 105);
        else if (effect->type == AETHER_EFFECT_SMOKE)
            q = fill_rect(q, ep.x-half, ep.y-half, ep.x+half, ep.y+half, 105, 115, 125);
        else
            q = fill_rect(q, ep.x-half, ep.y-half, ep.x+half, ep.y+half, 190, 105, 75);
    }
    q = draw_weather_overlay(q);
    if(g_world.swinging) {
        AetherScreenPoint p0=project_city_vertex(g_world.player.position.x,g_world.player.position.y+1.0f,g_world.player.position.z);
        AetherScreenPoint p1=project_city_vertex(g_world.player.position.x*0.67f+g_world.swing_anchor.x*0.33f,g_world.player.position.y*0.67f+g_world.swing_anchor.y*0.33f-0.7f,g_world.player.position.z*0.67f+g_world.swing_anchor.z*0.33f);
        AetherScreenPoint p2=project_city_vertex(g_world.player.position.x*0.33f+g_world.swing_anchor.x*0.67f,g_world.player.position.y*0.33f+g_world.swing_anchor.y*0.67f-0.7f,g_world.player.position.z*0.33f+g_world.swing_anchor.z*0.67f);
        AetherScreenPoint p3=project_city_vertex(g_world.swing_anchor.x,g_world.swing_anchor.y,g_world.swing_anchor.z);
        if(p0.valid&&p1.valid&&p2.valid&&p3.valid) {
            emit_segment(&q,p0.x,p0.y,p1.x,p1.y,3,0xFF6FE8D4);
            emit_segment(&q,p1.x,p1.y,p2.x,p2.y,2,0xFFB9FFF2);
            emit_segment(&q,p2.x,p2.y,p3.x,p3.y,3,0xFF6FE8D4);
            q=fill_rect(q,p3.x-3,p3.y-3,p3.x+3,p3.y+3,130,255,225);
        }
    }
    q = draw_city_npcs(q);
    q = draw_coop_partner(q);
    /* Every owned property has a distinct mapped entrance in the city. */
    if (g_commerce.current_home < AETHER_HOME_COUNT && !g_home_interior) {
        AetherScreenPoint home = project_city_vertex(current_home_x(), 0.0f, current_home_z());
        if (home.valid) {
            emit_segment(&q, home.x - 8.0f, home.y, home.x, home.y - 10.0f, 2.0f, 0xFFFFC36A);
            emit_segment(&q, home.x, home.y - 10.0f, home.x + 8.0f, home.y, 2.0f, 0xFFFFC36A);
            emit_segment(&q, home.x - 8.0f, home.y, home.x + 8.0f, home.y, 2.0f, 0xFFFFC36A);
            q = fill_rect(q, home.x - 5.0f, home.y, home.x + 5.0f, home.y + 8.0f, 190, 125, 65);
        }
    }
    /* Active campaign destination beacon: visible in the world, not just a menu bar. */
    if (!g_story.campaign_complete) {
        const AetherStoryMission *mission = aether_story_current(&g_story);
        AetherScreenPoint beacon = project_city_vertex(mission->target_x, 0.0f, mission->target_z);
        if (beacon.valid) {
            float pulse = (g_world.frame % 30 < 15) ? 1.0f : 0.65f;
            emit_segment(&q, beacon.x - 9.0f, beacon.y - 2.0f, beacon.x, beacon.y - 18.0f, 2.0f, 0xFFFFB45A);
            emit_segment(&q, beacon.x, beacon.y - 18.0f, beacon.x + 9.0f, beacon.y - 2.0f, 2.0f, 0xFFFFB45A);
            emit_segment(&q, beacon.x + 9.0f, beacon.y - 2.0f, beacon.x - 9.0f, beacon.y - 2.0f, 2.0f, 0xFFFFB45A);
            if (pulse > 0.0f) emit_segment(&q, beacon.x, beacon.y - 25.0f, beacon.x, beacon.y - 20.0f, 3.0f, 0xFFFFD18A);
        }
    }

    /* Xian is on foot outside; owned vehicles render as driveable world props. */
    if (!g_vehicle_mode && !g_home_interior) draw_xian(&q, &g_world);
    q = draw_owned_vehicle(q);

    /* Original biomass hunters with health bars. */
    for (i=0;i<AETHER_ENEMY_COUNT;i++) if(g_world.enemies[i].active) {
        AetherScreenPoint ep=project_city_vertex(g_world.enemies[i].position.x,1.0f,g_world.enemies[i].position.z);
        float scale=285.0f/(11.0f-(g_world.enemies[i].position.z-g_world.player.position.z));
        float ex=ep.x, ey=ep.y+9.0f*scale/10.0f;
        float body=(g_world.enemies[i].is_boss?10.0f:5.5f)*scale/10.0f, height=(g_world.enemies[i].is_boss?36.0f:(g_world.enemies[i].archetype==2?24.0f:((g_world.enemies[i].archetype==1)?15.0f:18.0f)))*scale/10.0f;
        float maxhp=g_world.enemies[i].max_health;
        u32 enemy_col=g_world.enemies[i].is_boss?0xFF351B38:((g_world.enemies[i].archetype==2)?0xFF4A252C:((g_world.enemies[i].archetype==1)?0xFF263D4C:0xFF202A35));
        u32 core_col=g_world.enemies[i].is_boss?0xFFFF4EDB:((g_world.enemies[i].archetype==2)?0xFFFF8A32:((g_world.enemies[i].archetype==1)?0xFF49D6D0:0xFFE04452));
        if(ep.valid && scale<95.0f) {
            emit_triangle(&q,ex-body,ey,ex,ey-height,ex+body,ey,enemy_col);
            emit_triangle(&q,ex-body,ey,ex+body,ey,ex+body*0.72f,ey+height*0.48f,0xFF111820);
            emit_triangle(&q,ex-body*0.42f,ey-height*0.62f,ex+body*0.42f,ey-height*0.62f,ex,ey-height*0.3f,core_col);
            if(g_world.enemies[i].is_boss){emit_segment(&q,ex-body*1.2f,ey-height*0.75f,ex-body*2.0f,ey-height*1.2f,3,0xFFFF4EDB);emit_segment(&q,ex+body*1.2f,ey-height*0.75f,ex+body*2.0f,ey-height*1.2f,3,0xFFFF4EDB);} else if(g_world.enemies[i].archetype==2){emit_segment(&q,ex-body,ey-height*0.7f,ex-body*1.55f,ey-height*0.95f,2,0xFFFF8A32);emit_segment(&q,ex+body,ey-height*0.7f,ex+body*1.55f,ey-height*0.95f,2,0xFFFF8A32);}
            if(g_world.enemies[i].archetype==1){emit_segment(&q,ex-body,ey-height*0.35f,ex-body*1.4f,ey-height*0.6f,1,0xFF49D6D0);}
            q=fill_rect(q,ex-body,ey-height-7,ex+body,ey-height-4,35,25,30);
            q=fill_rect(q,ex-body+1,ey-height-6,ex-body+1+(int)(body*2.0f*g_world.enemies[i].health/maxhp),ey-height-5,210,55,65);
        }
    }
    if(g_world.tendril_timer>0.0f) { int ax=320+(int)(g_world.player.position.x*9.0f); emit_segment(&q,ax+18,365,ax+82,350,4,0xFFB92E48); emit_segment(&q,ax+82,350,ax+112,337,2,0xFFE64B60); }
    if(g_world.absorb_timer>0.0f) { int ax=320+(int)(g_world.player.position.x*9.0f); emit_segment(&q,ax-24,370,ax-8,340,3,0xFFCE4355); emit_segment(&q,ax+24,370,ax+8,340,3,0xFFCE4355); }
    /* Target-lock reticle tracks the selected living enemy. */
    if (g_world.lock_on && g_world.target_index < AETHER_ENEMY_COUNT && g_world.enemies[g_world.target_index].active) {
        AetherScreenPoint tp=project_city_vertex(g_world.enemies[g_world.target_index].position.x,1.0f,g_world.enemies[g_world.target_index].position.z);
        float tx=tp.x, ty=tp.y;
        if(tp.valid) {
        emit_segment(&q,tx-13,ty-18,tx-7,ty-18,2,0xFFFF5365);
        emit_segment(&q,tx+7,ty-18,tx+13,ty-18,2,0xFFFF5365);
        emit_segment(&q,tx-13,ty-18,tx-13,ty-10,2,0xFFFF5365);
        emit_segment(&q,tx+13,ty-18,tx+13,ty-10,2,0xFFFF5365);
        emit_segment(&q,tx-13,ty+4,tx-7,ty+4,2,0xFFFF5365);
        emit_segment(&q,tx+7,ty+4,tx+13,ty+4,2,0xFFFF5365);
        emit_segment(&q,tx-13,ty+4,tx-13,ty-4,2,0xFFFF5365);
        emit_segment(&q,tx+13,ty+4,tx+13,ty-4,2,0xFFFF5365);
        }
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
    /* Campaign objective progress: one bar per active story milestone. */
    q = fill_rect(q, 250, 18, 390, 25, 28, 32, 39);
    q = fill_rect(q, 252, 20, 252 + (int)(136.0f * aether_story_progress(&g_story, g_world.player.position.x, g_world.player.position.z)), 23,
                  g_story.campaign_complete ? 205 : 170, 75, 95);
    /* Combat progression: combo chain and current enemy wave. */
    q = fill_rect(q, 500, 44, 622, 52, 35, 39, 43);
    q = fill_rect(q, 502, 46, 502 + (int)(g_world.combo_count * 29.0f), 50, 220, 105, 65);
    q = fill_rect(q, 500, 58, 622, 64, 35, 39, 43);
    q = fill_rect(q, 502, 60, 502 + (int)((g_world.wave > 8 ? 8 : g_world.wave) * 14.0f), 62, 85, 145, 180);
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
    /* Visible bilingual campaign HUD: SELECT switches these strings. */
    q = draw_bitmap_text(q, 26, 72,
        g_avatar_active ? "AETHER LUMINOUS ARCHITECT" : "XIAN NAN LIAN",
        27, 220, 225, 232);
    if (g_avatar_active)
        q = draw_bitmap_text(q, 26, 104, "SELECT L1 NEURAL PULSE", 22, 80, 225, 245);
    if (!g_story.campaign_complete) {
        q = draw_bitmap_text(q, 26, 82,
            aether_language_mission_title(g_story.mission_index, &g_language),
            30, 255, 190, 105);
        q = draw_bitmap_text(q, 26, 92,
            aether_language_mission_briefing(g_story.mission_index, &g_language),
            48, 190, 200, 210);
    } else {
        q = draw_bitmap_text(q, 26, 82, "CAMPAIGN COMPLETE", 24, 255, 190, 105);
    }
    if (g_home_interior) { q = draw_home_interior(q); draw_xian(&q, &g_world); }
    if (g_vehicle_mode) {
        q = fill_rect(q, 18, 408, 250, 432, 12, 17, 25);
        q = draw_bitmap_text(q, 28, 414, "DRIVING R3 EXIT", 22, 255, 190, 105);
    } else if (aether_near_vehicle() && !g_home_interior) {
        q = draw_bitmap_text(q, 20, 414, "R3 ENTER VEHICLE", 24, 255, 190, 105);
    } else if (aether_near_home() && !g_home_interior) {
        q = draw_bitmap_text(q, 20, 414, "R3 ENTER HOME", 22, 255, 190, 105);
    }
    if (g_commerce.menu_open) q = draw_shop_menu(q);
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
    aether_effects_init(&g_effects);
    aether_traffic_init(&g_traffic);
    aether_vehicle_damage_init(&g_vehicle_damage);
    aether_weather_init(&g_weather, 0xA37E4u, AETHER_CLIMATE_TEMPERATE);
    g_vehicle_explosion_emitted = 0u;
    g_effect_kill_snapshot = 0u;
    aether_story_init(&g_story);
    aether_skills_init(&g_skills);
    aether_regions_init(&g_regions);
    aether_weather_apply_region(&g_weather, g_regions.current_region);
    aether_language_init(&g_language);
    aether_commerce_init(&g_commerce);
    aether_economy_init(&g_economy);
    aether_indonesia_init(&g_indonesia);
    g_economy_clock = 0.0f;
    aether_coop_session_init(&g_coop);
    aether_appearance_default(&g_appearance);
    aether_relationship_init(&g_relationships);
    aether_npc_register_all(&g_relationships);
    aether_npc_world_init();
    init_graphics();
    if (!aether_input_init())
        printf("AETHER: controller unavailable; demo mode.\
");
    g_memory_card_ready = (u8)aether_mc_save_init();
    if (g_memory_card_ready) load_campaign_from_card();
    g_effect_kill_snapshot = g_world.total_kills;

    printf("AETHER Prototype 1 - GS scene initialized.\\n");
    printf("Xian Nan Lian / original urban block.\\n");

    {
        u16 previous_language_buttons = 0;
        u16 previous_menu_buttons = 0;
        for (;;) {
        u16 buttons = aether_input_read();
        u16 player2_buttons = aether_input_read_port(1);
        if ((buttons & AETHER_BTN_SELECT) && !(previous_language_buttons & AETHER_BTN_SELECT)) {
            if (buttons & AETHER_BTN_TRIANGLE) {
                g_avatar_active = (u8)!g_avatar_active;
                save_campaign_to_card();
            } else if (buttons & AETHER_BTN_LEFT) {
                g_avatar_costume = (u8)((g_avatar_costume + AETHER_AVATAR_COSTUME_COUNT - 1u) % AETHER_AVATAR_COSTUME_COUNT);
                save_campaign_to_card();
            } else if (buttons & AETHER_BTN_RIGHT) {
                g_avatar_costume = (u8)((g_avatar_costume + 1u) % AETHER_AVATAR_COSTUME_COUNT);
                save_campaign_to_card();
            } else if (buttons & AETHER_BTN_L1) {
                if (g_avatar_active) (void)aether_world_neural_pulse(&g_world);
            } else aether_language_toggle(&g_language);
        }
        previous_language_buttons = buttons;
        update_shop_menu(buttons, &previous_menu_buttons);
        /* Home salon controls: D-pad cycles style, color, skin and body. */
        if (g_home_interior && !g_commerce.menu_open) {
            AetherAppearance salon_before = g_appearance;
            u32 credits_before = g_commerce.credits;
            if ((buttons & AETHER_BTN_LEFT) && !(g_previous_salon_buttons & AETHER_BTN_LEFT))
                (void)aether_salon_apply(&g_appearance, &g_commerce.credits, AETHER_SALON_HAIRCUT,
                    (u8)((g_appearance.hair_style + AETHER_HAIR_STYLE_COUNT - 1u) % AETHER_HAIR_STYLE_COUNT), 0u);
            if ((buttons & AETHER_BTN_RIGHT) && !(g_previous_salon_buttons & AETHER_BTN_RIGHT))
                (void)aether_salon_apply(&g_appearance, &g_commerce.credits, AETHER_SALON_HAIRCUT,
                    (u8)((g_appearance.hair_style + 1u) % AETHER_HAIR_STYLE_COUNT), 0u);
            if ((buttons & AETHER_BTN_UP) && !(g_previous_salon_buttons & AETHER_BTN_UP))
                (void)aether_salon_apply(&g_appearance, &g_commerce.credits, AETHER_SALON_DYE,
                    (u8)((g_appearance.hair_color + 1u) % AETHER_HAIR_COLOR_COUNT), 0u);
            if ((buttons & AETHER_BTN_DOWN) && !(g_previous_salon_buttons & AETHER_BTN_DOWN))
                (void)aether_salon_apply(&g_appearance, &g_commerce.credits, AETHER_SALON_SKIN,
                    (u8)((g_appearance.skin_tone + 1u) % 6u), 0u);
            if ((buttons & AETHER_BTN_L1) && !(g_previous_salon_buttons & AETHER_BTN_L1))
                (void)aether_salon_apply(&g_appearance, &g_commerce.credits, AETHER_SALON_BODY,
                    (u8)((g_appearance.body_build + 1u) % AETHER_BODY_BUILD_COUNT), 0u);
            if ((buttons & AETHER_BTN_R1) && !(g_previous_salon_buttons & AETHER_BTN_R1))
                (void)aether_salon_apply(&g_appearance, &g_commerce.credits, AETHER_SALON_FACE,
                    (u8)((g_appearance.face_shape + 1u) % AETHER_FACE_SHAPE_COUNT), g_appearance.face_detail);
            if (credits_before != g_commerce.credits ||
                salon_before.hair_style != g_appearance.hair_style ||
                salon_before.hair_color != g_appearance.hair_color ||
                salon_before.face_shape != g_appearance.face_shape ||
                salon_before.skin_tone != g_appearance.skin_tone ||
                salon_before.body_build != g_appearance.body_build ||
                salon_before.face_detail != g_appearance.face_detail)
                save_campaign_to_card();
        }
        g_previous_salon_buttons = buttons;
        {
            int vehicle_exploded = aether_vehicle_damage_update(
                &g_vehicle_damage, g_video_delta);
            int npc_consumed;
            if (vehicle_exploded && !g_vehicle_explosion_emitted) {
                aether_effects_burst(&g_effects, g_vehicle_x, 0.6f, g_vehicle_z);
                g_vehicle_explosion_emitted = 1u;
            }
            aether_weather_update(&g_weather, g_video_delta);
            aether_traffic_update(&g_traffic, g_video_delta);
            if (!g_home_interior && !g_vehicle_mode && !g_commerce.menu_open)
                aether_npc_world_update(g_video_delta, g_economy_clock);
            npc_consumed = update_npc_interaction(buttons);
            int interaction_consumed = update_world_interaction(buttons);
            if (g_commerce.menu_open) {
                aether_world_update(&g_world, g_video_delta, 0);
            } else if (g_vehicle_mode) {
                update_vehicle_driving(buttons, g_video_delta);
            } else if (g_home_interior) {
                update_home_interior(buttons, g_video_delta);
            } else {
                u16 world_buttons = npc_consumed ? 0 :
                    (interaction_consumed ?
                    (u16)(buttons & (u16)(~AETHER_BTN_R3)) : buttons);
                g_world.skill_mask = g_skills.unlocked_mask;
                if (buttons & AETHER_BTN_SELECT)
                    world_buttons = (u16)(world_buttons & (u16)~(AETHER_BTN_SELECT|AETHER_BTN_L1|AETHER_BTN_LEFT|AETHER_BTN_RIGHT|AETHER_BTN_TRIANGLE));
                aether_world_update(&g_world, g_video_delta, world_buttons);
            }
        }
        if (!g_commerce.menu_open && !g_home_interior && !g_vehicle_mode &&
            aether_input_port_ready(1)) {
            aether_coop_session_update(&g_coop, &g_world,
                g_world.player.position.x, g_world.player.position.z,
                player2_buttons, g_video_delta);
        } else {
            g_coop.enabled = 0;
        }
        if (g_world.total_kills > g_effect_kill_snapshot) {
            u32 new_kills = g_world.total_kills - g_effect_kill_snapshot;
            while (new_kills-- > 0u)
                aether_effects_burst(&g_effects, g_world.player.position.x,
                                     g_world.player.position.y + 0.7f,
                                     g_world.player.position.z);
            g_effect_kill_snapshot = g_world.total_kills;
        }
        aether_effects_update(&g_effects, g_video_delta);
        aether_story_update(&g_story, g_world.total_kills, g_world.player.position.x, g_world.player.position.z);
        if (g_story.mission_changed) save_campaign_to_card();
        aether_skills_update(&g_skills, g_world.total_kills);
        aether_regions_update(&g_regions, g_story.mission_index);
        if (g_regions.region_changed)
            aether_weather_apply_region(&g_weather, g_regions.current_region);
        aether_commerce_update_rewards(&g_commerce, g_world.total_kills);
        g_economy_clock += g_video_delta;
        if (g_economy_clock >= 300.0f) {
            u8 home_count = 0u, home_bit;
            g_economy_clock -= 300.0f;
            for (home_bit=0u; home_bit<AETHER_HOME_COUNT; ++home_bit)
                if (g_commerce.homes_owned & (1u << home_bit)) home_count++;
            aether_economy_advance_day(&g_economy);
            { u32 rent=aether_economy_property_rent(home_count);
              g_commerce.credits = (0xFFFFFFFFu-g_commerce.credits<rent)?0xFFFFFFFFu:g_commerce.credits+rent; }
            save_campaign_to_card();
        }
        render_scene();
        /* NTSC uses a 60 Hz simulation step; PAL uses 50 Hz. Output is safely
           interlaced for broad cable/TV compatibility. This is not 120 Hz output. */
        }
    }
    return 0;
}

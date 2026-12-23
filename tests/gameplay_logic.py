#!/usr/bin/env python3
"""Host-side regression tests for core AETHER gameplay systems."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix="aether-gameplay-test-") as td:
    td = Path(td)
    (td / "tamtypes.h").write_text(
        "#ifndef TEST_TAMTYPES_H\n#define TEST_TAMTYPES_H\n"
        "#include <stdint.h>\ntypedef uint8_t u8; typedef int8_t s8; typedef uint16_t u16; typedef uint32_t u32;\n"
        "#endif\n"
    )
    (td / "test.c").write_text(r"""
#include <assert.h>
#include <stdio.h>
#include "world.h"
#include "story.h"
#include "commerce.h"
#include "skills.h"
#include "regions.h"
#include "language.h"
#include "save.h"
#include "coop_camera.h"
#include "coop_session.h"
#include "appearance.h"
#include "relationship.h"
#include "npc_world.h"
#include "content_catalog.h"
#include "economy.h"
#include "indonesia.h"
#include "effects.h"
#include "vehicle_damage.h"
#include "traffic.h"
#include "weather.h"

int main(void) {
    AetherWorld w;
    AetherEffects effects;
    AetherEffects stagger_effects;
    AetherEffects saturated_effects;
    AetherVehicleDamage vehicle_damage;
    u32 effect_i;
    volatile float effect_zero = 0.0f;
    AetherWorld pulse_world;
    AetherWorld skill_world;
    AetherStory story;
    AetherCommerce shop;
    AetherEconomy economy;
    AetherIndonesiaState indonesia;
    u32 economy_wallet = 60000u;
    AetherSkillState skills;
    AetherRegionState regions;
    AetherLanguage language;
    AetherSaveData save_in, save_out;
    AetherCoopCameraState camera;
    AetherCoopSession coop;
    AetherAppearance appearance, presets[AETHER_APPEARANCE_PRESET_COUNT];
    AetherRelationshipSystem relationships;
    AetherRelationshipSystem npc_relationships;
    u32 npc_wallet = 900u;
    u32 relationship_wallet = 1200u;
    u32 salon_wallet = 2000u;
    u8 save_image[AETHER_SAVE_SIZE];
    u8 legacy_image[64];
    u8 version3_image[AETHER_SAVE_SIZE];
    u8 version5_image[AETHER_SAVE_SIZE];
    u32 legacy_checksum;
    {
        AetherWeather a,b;
        aether_weather_init(&a,1234u,AETHER_CLIMATE_ALPINE);
        /* Exhaustively validate all 38 province IDs against metadata and climate presets. */
        {
            u8 province_id;
            for (province_id = 0u; province_id < AETHER_ID_PROVINCE_COUNT; ++province_id) {
                const AetherIndonesiaProvince *province = aether_indonesia_province(province_id);
                AetherClimate expected = (province_id == 32u || province_id == 35u ||
                    province_id == 36u) ? AETHER_CLIMATE_ALPINE : AETHER_CLIMATE_TROPICAL;
                assert(province != 0);
                assert(province->id == province_id);
                assert(province->province != 0 && province->province[0] != '\0');
                assert(aether_weather_climate_for_province(province_id) == expected);
                aether_weather_apply_province(&a, province_id);
                assert(a.climate == expected);
            }
            assert(aether_indonesia_province(AETHER_ID_PROVINCE_COUNT) == 0);
            assert(aether_weather_climate_for_province(AETHER_ID_PROVINCE_COUNT) ==
                   AETHER_CLIMATE_TEMPERATE);
            assert(aether_weather_climate_for_province(255u) == AETHER_CLIMATE_TEMPERATE);
            /* The sentinel means "no active province": do not reset current climate. */
            aether_weather_apply_province(&a, AETHER_ID_NO_PROVINCE);
            assert(a.climate == AETHER_CLIMATE_TROPICAL);
        }
        assert(aether_weather_climate_for_region(0u)==AETHER_CLIMATE_TROPICAL);
        assert(aether_weather_climate_for_region(1u)==AETHER_CLIMATE_TROPICAL);
        assert(aether_weather_climate_for_region(2u)==AETHER_CLIMATE_TEMPERATE);
        assert(aether_weather_climate_for_region(3u)==AETHER_CLIMATE_ALPINE);
        assert(aether_weather_climate_for_region(4u)==AETHER_CLIMATE_TEMPERATE);
        assert(aether_weather_climate_for_region(255u)==AETHER_CLIMATE_TEMPERATE);
        aether_weather_apply_region(&a,0u);assert(a.climate==AETHER_CLIMATE_TROPICAL);
        aether_weather_apply_region(&a,1u);assert(a.climate==AETHER_CLIMATE_TROPICAL);
        aether_weather_apply_region(&a,3u);assert(a.climate==AETHER_CLIMATE_ALPINE);
        /* Exercise the actual campaign-region progression and climate hand-off. */
        {
            AetherRegionState rs;
            aether_regions_init(&rs);
            assert(rs.current_region==0u && rs.region_changed);
            aether_weather_apply_region(&a,rs.current_region);
            assert(a.climate==AETHER_CLIMATE_TROPICAL);
            aether_regions_update(&rs,10u);
            assert(rs.current_region==1u && rs.region_changed);
            aether_weather_apply_region(&a,rs.current_region);
            assert(a.climate==AETHER_CLIMATE_TROPICAL);
            aether_regions_update(&rs,20u);
            assert(rs.current_region==2u && rs.region_changed);
            aether_weather_apply_region(&a,rs.current_region);
            assert(a.climate==AETHER_CLIMATE_TEMPERATE);
            aether_regions_update(&rs,30u);
            assert(rs.current_region==3u && rs.region_changed);
            aether_weather_apply_region(&a,rs.current_region);
            assert(a.climate==AETHER_CLIMATE_ALPINE);
        }
        aether_weather_apply_region(&a,255u);assert(a.climate==AETHER_CLIMATE_ALPINE);
        aether_weather_apply_region(0,3u);
        aether_weather_apply_province(&a,255u);assert(a.climate==AETHER_CLIMATE_ALPINE);
        aether_weather_init(&b,4321u,(AetherClimate)-1);
        assert(b.climate==AETHER_CLIMATE_TEMPERATE&&b.temperature_c==18.0f);
        aether_weather_set_climate(&b,(AetherClimate)-1);
        assert(b.climate==AETHER_CLIMATE_TEMPERATE);
        aether_weather_init(&b,1234u,AETHER_CLIMATE_ALPINE);
        aether_weather_force(&a,AETHER_WEATHER_SNOW);aether_weather_force(&b,AETHER_WEATHER_SNOW);
        assert(a.type==AETHER_WEATHER_SNOW&&aether_weather_is_precipitating(&a));
        aether_weather_update(&a,10.0f);aether_weather_update(&b,0.25f);
        assert(a.snow_cover>0.0f&&a.snow_cover<=1.0f&&a.snow_cover==b.snow_cover);
        aether_weather_set_climate(&a,AETHER_CLIMATE_TROPICAL);assert(a.type==AETHER_WEATHER_RAIN);
        aether_weather_set_climate(&a,(AetherClimate)-1);assert(a.climate==AETHER_CLIMATE_TROPICAL);
        aether_weather_force(&a,AETHER_WEATHER_SNOW);assert(a.type!=AETHER_WEATHER_SNOW);
        aether_weather_force(&a,AETHER_WEATHER_CLEAR);assert(!aether_weather_is_precipitating(&a));
        aether_weather_update(&a,-1.0f);aether_weather_update(&a,11.0f);
        assert(a.snow_cover>=0.0f&&a.snow_cover<=1.0f);
        /* NaN and infinity must be ignored without mutating deterministic state. */
        {
            volatile float zero = 0.0f;
            float nan_step = zero / zero;
            float infinite_step = 1.0f / zero;
            AetherWeather before = a;
            aether_weather_update(&a, nan_step);
            aether_weather_update(&a, infinite_step);
            assert(a.type == before.type && a.climate == before.climate);
            assert(a.intensity == before.intensity && a.wind == before.wind);
            assert(a.temperature_c == before.temperature_c);
            assert(a.snow_cover == before.snow_cover);
            assert(a.transition_seconds == before.transition_seconds);
            assert(a.remaining_seconds == before.remaining_seconds);
            assert(a.random_state == before.random_state);
        }
    }
    /* Deterministic weather stress: long runs, climate changes and invalid inputs. */
    {
        AetherWeather wa, wb;
        u32 wi;
        aether_weather_init(&wa, 0xA37E4u, AETHER_CLIMATE_ALPINE);
        aether_weather_init(&wb, 0xA37E4u, AETHER_CLIMATE_ALPINE);
        for (wi = 0u; wi < 5000u; ++wi) {
            float step = (wi % 7u == 0u) ? 0.25f : 0.016f;
            aether_weather_update(&wa, step);
            aether_weather_update(&wb, step);
            assert(wa.type == wb.type && wa.random_state == wb.random_state);
            assert(wa.snow_cover >= 0.0f && wa.snow_cover <= 1.0f);
            assert(wa.intensity >= 0.0f && wa.intensity <= 1.0f);
            assert(wa.wind >= 0.0f && wa.wind <= 1.0f);
            assert(wa.temperature_c >= -20.0f && wa.temperature_c <= 40.0f);
            assert(wa.remaining_seconds >= 0.0f);
            assert(wa.transition_seconds >= 0.0f);
        }
        aether_weather_set_climate(&wa, AETHER_CLIMATE_TROPICAL);
        assert(wa.climate == AETHER_CLIMATE_TROPICAL);
        aether_weather_force(&wa, AETHER_WEATHER_SNOW);
        assert(wa.type != AETHER_WEATHER_SNOW);
        aether_weather_force(&wa, (AetherWeatherType)-1);
        assert(wa.type != (AetherWeatherType)-1);
        aether_weather_set_climate(&wa, (AetherClimate)-1);
        assert(wa.climate == AETHER_CLIMATE_TROPICAL);
        aether_weather_update(&wa, -1.0f);
        aether_weather_update(&wa, 11.0f);
        aether_weather_update(&wa, 0.0f / effect_zero);
        assert(wa.snow_cover >= 0.0f && wa.snow_cover <= 1.0f);
        assert(aether_weather_is_precipitating(0) == 0);
        aether_weather_init(&wa, 7u, AETHER_CLIMATE_TROPICAL);
        aether_weather_init(&wb, 7u, AETHER_CLIMATE_TROPICAL);
        for (wi = 0u; wi < 5000u; ++wi) {
            aether_weather_update(&wa, 0.02f);
            aether_weather_update(&wb, 0.02f);
            assert(wa.type == wb.type && wa.random_state == wb.random_state);
            assert(wa.snow_cover == 0.0f);
        }
    }
    aether_vehicle_damage_init(&vehicle_damage);
    assert(vehicle_damage.health == 100.0f);
    assert(aether_vehicle_can_drive(&vehicle_damage));
    assert(aether_vehicle_damage_apply(&vehicle_damage, 30.0f));
    assert(vehicle_damage.health == 70.0f && vehicle_damage.state == AETHER_VEHICLE_DAMAGED);
    assert(!aether_vehicle_damage_apply(&vehicle_damage, 20.0f)); /* impact cooldown */
    for (int vd = 0; vd < 8; ++vd) (void)aether_vehicle_damage_update(&vehicle_damage, 0.1f);
    assert(aether_vehicle_damage_apply(&vehicle_damage, 200.0f));
    assert(vehicle_damage.health == 0.0f && vehicle_damage.state == AETHER_VEHICLE_DISABLED);
    assert(!aether_vehicle_can_drive(&vehicle_damage));
    for (int vd = 0; vd < 9; ++vd) assert(!aether_vehicle_damage_update(&vehicle_damage, 1.0f));
    assert(aether_vehicle_damage_update(&vehicle_damage, 1.0f));
    assert(vehicle_damage.state == AETHER_VEHICLE_EXPLODED);
    assert(!aether_vehicle_can_drive(&vehicle_damage));
    aether_vehicle_damage_reset(&vehicle_damage);
    assert(vehicle_damage.state == AETHER_VEHICLE_INTACT && aether_vehicle_can_drive(&vehicle_damage));
    assert(!aether_vehicle_damage_apply(&vehicle_damage, -1.0f));
    assert(!aether_vehicle_damage_apply(0, 10.0f));
    /* Reject non-finite damage and corrupt vehicle state without mutation. */
    aether_vehicle_damage_reset(&vehicle_damage);
    assert(!aether_vehicle_damage_apply(&vehicle_damage, 1.0f / effect_zero));
    assert(vehicle_damage.health == 100.0f && vehicle_damage.state == AETHER_VEHICLE_INTACT);
    vehicle_damage.health = 0.0f / effect_zero;
    assert(!aether_vehicle_damage_apply(&vehicle_damage, 10.0f));
    assert(vehicle_damage.health != vehicle_damage.health);
    vehicle_damage.health = 100.0f;
    vehicle_damage.state = (u8)255u;
    assert(!aether_vehicle_damage_apply(&vehicle_damage, 10.0f));
    assert(!aether_vehicle_damage_update(&vehicle_damage, 0.1f));
    aether_vehicle_damage_reset(&vehicle_damage);
    assert(!aether_vehicle_damage_update(0, 0.1f));
    /* Contradictory state/health pairs must never be drivable or mutate. */
    aether_vehicle_damage_reset(&vehicle_damage);
    vehicle_damage.health = 0.0f;
    assert(!aether_vehicle_can_drive(&vehicle_damage));
    assert(!aether_vehicle_damage_apply(&vehicle_damage, 10.0f));
    assert(!aether_vehicle_damage_update(&vehicle_damage, 0.1f));
    vehicle_damage.state = AETHER_VEHICLE_DAMAGED;
    assert(!aether_vehicle_can_drive(&vehicle_damage));
    assert(!aether_vehicle_damage_update(&vehicle_damage, 0.1f));
    vehicle_damage.state = AETHER_VEHICLE_DISABLED;
    vehicle_damage.health = 10.0f;
    assert(!aether_vehicle_can_drive(&vehicle_damage));
    assert(!aether_vehicle_damage_apply(&vehicle_damage, 1.0f));
    assert(!aether_vehicle_damage_update(&vehicle_damage, 0.1f));
    vehicle_damage.state = AETHER_VEHICLE_EXPLODED;
    assert(!aether_vehicle_can_drive(&vehicle_damage));
    aether_vehicle_damage_reset(&vehicle_damage);
    aether_effects_init(&effects);
    assert(aether_effects_active_count(&effects) == 0u);
    aether_effects_burst(&effects, 0.0f, 1.0f, 0.0f);
    assert(aether_effects_active_count(&effects) == 10u);
    /* Half-pool update scheduling carries exact elapsed time across frames. */
    {
        const AetherEffect *first;
        const AetherEffect *second;
        u32 si;
        aether_effects_init(&stagger_effects);
        for (si = 0u; si < 17u; ++si)
            assert(aether_effects_spawn(&stagger_effects, AETHER_EFFECT_DEBRIS,
                (float)si, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.5f));
        first = aether_effects_get(&stagger_effects, 0u);
        second = aether_effects_get(&stagger_effects, 16u);
        assert(first != 0 && second != 0);
        aether_effects_update(&stagger_effects, 0.05f);
        assert(first->age == 0.05f);
        assert(second->age == 0.0f && second->pending_dt == 0.05f);
        aether_effects_update(&stagger_effects, 0.05f);
        assert(second->age == 0.1f && second->pending_dt == 0.0f);
        assert(first->age == 0.05f && first->pending_dt == 0.05f);
        aether_effects_update(&stagger_effects, 0.05f);
        assert(first->age > 0.149f && first->age < 0.151f);
    }
    for (effect_i = 0u; effect_i < 200u; ++effect_i)
        (void)aether_effects_spawn(&effects, AETHER_EFFECT_DEBRIS,
            (float)effect_i * 3.0f, 1.0f, 20.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.5f);
    assert(aether_effects_active_count(&effects) <= AETHER_EFFECT_CAPACITY);
    assert(effects.dropped_visuals + effects.merged_visuals > 0u);
    aether_effects_update(&effects, 5.0f);
    assert(aether_effects_active_count(&effects) <= AETHER_EFFECT_CAPACITY);
    aether_effects_update(&effects, -1.0f);
    aether_effects_update(&effects, 0.0f / effect_zero);
    assert(aether_effects_get(&effects, AETHER_EFFECT_CAPACITY) == 0);
    aether_effects_init(&effects);
    assert(aether_effects_active_count(&effects) == 0u);
    /* Overflow telemetry must saturate rather than wrap after extreme uptime. */
    aether_effects_init(&saturated_effects);
    saturated_effects.dropped_visuals = 0xFFFFFFFFu;
    for (effect_i = 0u; effect_i < AETHER_EFFECT_CAPACITY; ++effect_i)
        assert(aether_effects_spawn(&saturated_effects, AETHER_EFFECT_DEBRIS,
            (float)effect_i * 10.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f));
    assert(!aether_effects_spawn(&saturated_effects, AETHER_EFFECT_DEBRIS,
        1000.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f));
    assert(saturated_effects.dropped_visuals == 0xFFFFFFFFu);
    aether_effects_init(&saturated_effects);
    saturated_effects.merged_visuals = 0xFFFFFFFFu;
    for (effect_i = 0u; effect_i < AETHER_EFFECT_CAPACITY; ++effect_i)
        assert(aether_effects_spawn(&saturated_effects, AETHER_EFFECT_SMOKE,
            0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f));
    assert(aether_effects_spawn(&saturated_effects, AETHER_EFFECT_SMOKE,
        0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f));
    assert(saturated_effects.merged_visuals == 0xFFFFFFFFu);
    aether_relationship_init(&relationships);
    aether_relationship_init(&npc_relationships);
    aether_npc_register_all(&npc_relationships);
    aether_npc_world_init();
    assert(aether_npc_nearest(-10.0f, -10.0f) == 0u);
    {
        const AetherNpcProfile *before = aether_npc_profile(0u);
        float start_x = before->x, start_z = before->z;
        volatile float npc_zero_dt = 0.0f;
        aether_npc_world_update(0.1f, 0.0f);
        assert(aether_npc_profile(0u)->x != start_x || aether_npc_profile(0u)->z != start_z);
        assert(aether_npc_profile(0u)->x >= -AETHER_NPC_QUERY_LIMIT &&
               aether_npc_profile(0u)->x <= AETHER_NPC_QUERY_LIMIT);
        assert(aether_npc_profile(0u)->z >= -AETHER_NPC_QUERY_LIMIT &&
               aether_npc_profile(0u)->z <= AETHER_NPC_QUERY_LIMIT);
        {
            float phase_x = aether_npc_profile(0u)->x;
            float phase_z = aether_npc_profile(0u)->z;
            int si;
            for (si = 0; si < 100; ++si) aether_npc_world_update(0.1f, 150.0f);
            assert(aether_npc_profile(0u)->x != phase_x || aether_npc_profile(0u)->z != phase_z);
            for (si = 0; si < 100; ++si) aether_npc_world_update(0.1f, 250.0f);
            assert(aether_npc_profile(0u)->x >= -AETHER_NPC_QUERY_LIMIT && aether_npc_profile(0u)->x <= AETHER_NPC_QUERY_LIMIT);
            assert(aether_npc_profile(0u)->z >= -AETHER_NPC_QUERY_LIMIT && aether_npc_profile(0u)->z <= AETHER_NPC_QUERY_LIMIT);
        }

        start_x = aether_npc_profile(0u)->x;
        start_z = aether_npc_profile(0u)->z;
        aether_npc_world_update(-0.1f, 0.0f);
        aether_npc_world_update(npc_zero_dt / npc_zero_dt, 0.0f);
        aether_npc_world_update(2.0f, 0.0f);
        assert(aether_npc_profile(0u)->x == start_x &&
               aether_npc_profile(0u)->z == start_z);
    }
    assert(aether_npc_nearest(0.0f, 0.0f) == AETHER_NPC_NONE);
    /* Invalid world coordinates must never select an arbitrary NPC. */
    {
        volatile float npc_zero = 0.0f;
        float npc_nan = npc_zero / npc_zero;
        float npc_inf = 1.0f / npc_zero;
        assert(aether_npc_nearest(npc_nan, -10.0f) == AETHER_NPC_NONE);
        assert(aether_npc_nearest(-10.0f, npc_nan) == AETHER_NPC_NONE);
        assert(aether_npc_nearest(npc_inf, 0.0f) == AETHER_NPC_NONE);
        assert(aether_npc_nearest(0.0f, -npc_inf) == AETHER_NPC_NONE);
        assert(aether_npc_nearest(1000.0f, 0.0f) == AETHER_NPC_NONE);
        assert(aether_npc_nearest(0.0f, -1000.0f) == AETHER_NPC_NONE);
    }
    /* NPC billboard scale rejects invalid depth and clamps near-camera size. */
    assert(aether_npc_render_scale(20.0f, 10.0f) == 28.5f);
    assert(aether_npc_render_scale(10.0f, 5.0f) == 32.0f);
    assert(aether_npc_render_scale(300.0f, 0.0f) == 0.0f);
    assert(aether_npc_render_scale(1.0f, 1.0f) == 0.0f);
    assert(aether_npc_render_scale(0.0f/0.0f, 0.0f) == 0.0f);
    assert(aether_npc_render_scale(1.0f/0.0f, 0.0f) == 0.0f);
    assert(aether_npc_render_scale(10.0f, -5000.0f) == 0.0f);
    assert(aether_npc_profile(0u) != 0);
    assert(aether_npc_profile(AETHER_NPC_COUNT) == 0);
    assert(!aether_npc_apply_action(&npc_relationships, AETHER_NPC_COUNT,
                                    AETHER_NPC_ACTION_KIND, &npc_wallet));
    assert(!aether_npc_apply_action(&npc_relationships, 0u,
                                    (AetherNpcAction)99, &npc_wallet));
    assert(aether_npc_apply_action(&npc_relationships, 0u, AETHER_NPC_ACTION_KIND, &npc_wallet));
    for (int ni = 0; ni < 10; ++ni)
        assert(aether_npc_apply_action(&npc_relationships, 0u, AETHER_NPC_ACTION_KIND, &npc_wallet));
    assert(npc_relationships.people[0].affinity >= 40u);
    assert(aether_npc_apply_action(&npc_relationships, 0u, AETHER_NPC_ACTION_DATE, &npc_wallet));
    assert(npc_wallet == 750u && npc_relationships.dates_completed == 1u);
    assert(!aether_npc_apply_action(&npc_relationships, 0u, AETHER_NPC_ACTION_CONSENT, &npc_wallet));
    assert(!aether_relationship_register(&relationships, 0u, 17u));
    assert(aether_relationship_register(&relationships, 0u, 21u));
    assert(aether_relationship_dialogue(&relationships, 0u, AETHER_DIALOGUE_KIND));
    assert(!aether_relationship_dialogue(&relationships, 0u, AETHER_DIALOGUE_FLIRT));
    for (int ri = 0; ri < 9; ++ri)
        assert(aether_relationship_dialogue(&relationships, 0u, AETHER_DIALOGUE_KIND));
    assert(relationships.people[0].affinity >= 40u);
    assert(aether_relationship_date(&relationships, 0u, &relationship_wallet, AETHER_DATE_GREAT));
    assert(relationship_wallet == 1050u && relationships.dates_completed == 1u);
    while (relationships.people[0].affinity < 80u)
        assert(aether_relationship_date(&relationships, 0u, &relationship_wallet, AETHER_DATE_GREAT));
    assert(relationships.people[0].stage >= AETHER_RELATIONSHIP_DATING);
    assert(!aether_relationship_fade_to_black_allowed(&relationships, 0u));
    assert(aether_relationship_set_consent(&relationships, 0u, 1));
    assert(aether_relationship_fade_to_black_allowed(&relationships, 0u));
    assert(aether_relationship_set_consent(&relationships, 0u, 0));
    assert(!aether_relationship_fade_to_black_allowed(&relationships, 0u));
    aether_appearance_default(&appearance);
    assert(aether_appearance_valid(&appearance));
    assert(aether_salon_price(AETHER_SALON_HAIRCUT) == 180u);
    assert(aether_salon_apply(&appearance, &salon_wallet, AETHER_SALON_HAIRCUT, 7u, 0u));
    assert(appearance.hair_style == 7u && salon_wallet == 1820u);
    assert(aether_salon_apply(&appearance, &salon_wallet, AETHER_SALON_DYE, 4u, 0u));
    assert(appearance.hair_color == 4u && salon_wallet == 1560u);
    assert(aether_salon_apply(&appearance, &salon_wallet, AETHER_SALON_FACE, 3u, 2u));
    assert(appearance.face_shape == 3u && appearance.face_detail == 2u);
    assert(aether_salon_apply(&appearance, &salon_wallet, AETHER_SALON_BODY, 4u, 0u));
    assert(appearance.body_build == 4u && salon_wallet == 640u);
    assert(aether_salon_price(AETHER_SALON_SKIN) == 350u);
    assert(aether_salon_apply(&appearance, &salon_wallet, AETHER_SALON_SKIN, 5u, 0u));
    assert(appearance.skin_tone == 5u && salon_wallet == 290u);
    aether_appearance_save_preset(&appearance, presets, 1u);
    aether_appearance_default(&appearance);
    assert(aether_appearance_load_preset(&appearance, presets, 1u));
    assert(appearance.hair_style == 7u && appearance.body_build == 4u);
    assert(!aether_salon_apply(&appearance, &salon_wallet, AETHER_SALON_HAIRCUT, 99u, 0u));
    salon_wallet = 0u;
    assert(!aether_salon_apply(&appearance, &salon_wallet, AETHER_SALON_BODY, 2u, 0u));
    assert(appearance.body_build == 4u && salon_wallet == 0u);
    assert(!aether_appearance_set_hair_color(&appearance, 99u));
    aether_coop_camera_init(&camera, (AetherCoopCameraMode)99);
    assert(camera.mode == AETHER_COOP_CAMERA_AUTO);
    assert(camera.layout == AETHER_COOP_LAYOUT_SHARED);
    aether_coop_camera_init(&camera, AETHER_COOP_CAMERA_AUTO);
    assert(aether_coop_camera_update(&camera, 0, 0, 10, 0) == AETHER_COOP_LAYOUT_SHARED);
    assert(aether_coop_camera_update(&camera, 0, 0, 18, 0) == AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
    assert(aether_coop_camera_update(&camera, 0, 0, 15, 0) == AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
    assert(aether_coop_camera_update(&camera, 0, 0, 13, 0) == AETHER_COOP_LAYOUT_SHARED);
    aether_coop_camera_set_mode(&camera, AETHER_COOP_CAMERA_SPLIT);
    assert(aether_coop_camera_update(&camera, 0, 0, 1, 1) == AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
    aether_coop_camera_set_mode(&camera, AETHER_COOP_CAMERA_SHARED);
    assert(aether_coop_camera_update(&camera, 0, 0, 100, 100) == AETHER_COOP_LAYOUT_SHARED);
    {
        volatile float camera_zero = 0.0f;
        float camera_nan = camera_zero / camera_zero;
        aether_coop_camera_set_mode(&camera, AETHER_COOP_CAMERA_SHARED);
        assert(aether_coop_camera_update(&camera, camera_nan, 0, 10000, -10000) ==
               AETHER_COOP_LAYOUT_SHARED);
        aether_coop_camera_set_mode(&camera, AETHER_COOP_CAMERA_AUTO);
        /* NaN becomes zero; the two finite far-away coordinates still trigger AUTO split. */
        assert(aether_coop_camera_update(&camera, camera_nan, 0, 10000, -10000) ==
               AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
    }
    /* Direct camera API also bounds infinities and repairs corrupt policy state. */
    {
        volatile float zero = 0.0f;
        float infinity = 1.0f / zero;
        aether_coop_camera_init(&camera, AETHER_COOP_CAMERA_AUTO);
        assert(aether_coop_camera_update(&camera, infinity, 0.0f,
                                         -infinity, 0.0f) ==
               AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
        camera.split_distance = -1.0f;
        camera.merge_distance = 999.0f;
        camera.layout = (AetherCoopCameraLayout)99;
        assert(aether_coop_camera_update(&camera, 0.0f, 0.0f,
                                         1.0f, 1.0f) ==
               AETHER_COOP_LAYOUT_SHARED);
        assert(camera.split_distance == 18.0f);
        assert(camera.merge_distance == 9.0f);
        assert(camera.layout == AETHER_COOP_LAYOUT_SHARED);
        /* Custom split thresholds must always retain a smaller merge threshold. */
        camera.split_distance = 10.0f;
        camera.merge_distance = 20.0f;
        camera.layout = AETHER_COOP_LAYOUT_SPLIT_VERTICAL;
        assert(aether_coop_camera_update(&camera, 0.0f, 0.0f,
                                         6.0f, 0.0f) ==
               AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
        assert(camera.merge_distance == 5.0f);
        assert(aether_coop_camera_update(&camera, 0.0f, 0.0f,
                                         4.0f, 0.0f) ==
               AETHER_COOP_LAYOUT_SHARED);
        camera.mode = (AetherCoopCameraMode)99;
        assert(aether_coop_camera_update(&camera, 0.0f, 0.0f,
                                         20.0f, 0.0f) ==
               AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
        assert(camera.mode == AETHER_COOP_CAMERA_AUTO);
    }

    aether_coop_session_init(&coop);
    assert(coop.player2.attack_timer == 0.0f);
    assert(!coop.player2.jumping && !coop.player2.parkour);
    assert(coop.player2.parkour_target_y == 0.0f);
    /* Corrupted Player 2 state must be normalized before camera/combat math. */
    {
        volatile float zero = 0.0f;
        float invalid = zero / zero;
        float infinity = 1.0f / zero;
        aether_world_init(&w);
        coop.player2.position.x = invalid;
        coop.player2.position.y = invalid;
        coop.player2.position.z = infinity;
        coop.player2.velocity.y = infinity;
        coop.player2.health = infinity;
        coop.player2.biomass = invalid;
        coop.player2.attack_timer = invalid;
        coop.player2.yaw = invalid;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0, 1.0f / 60.0f);
        assert(coop.player2.position.x == 0.0f);
        assert(coop.player2.position.y == 0.0f);
        assert(coop.player2.position.z == 42.0f);
        assert(coop.player2.velocity.y == 42.0f);
        assert(coop.player2.health == 100.0f);
        assert(coop.player2.biomass == 0.0f);
        assert(coop.player2.attack_timer == 0.0f);
        assert(coop.player2.yaw == 0.0f);
        assert(w.camera.target.x == 0.0f && w.camera.target.z == 21.0f);
        /* NaN health is treated as downed instead of leaking through comparisons. */
        coop.player2.health = invalid;
        coop.respawn_timer = 0.0f;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0, 1.0f / 60.0f);
        assert(coop.player2.health == 0.0f);
        assert(coop.respawn_timer > 2.9f && coop.respawn_timer <= 3.0f);

        /* An infinite timer must not trap Player 2 in an endless downed state. */
        aether_coop_session_init(&coop);
        aether_world_init(&w);
        coop.respawn_timer = infinity;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0u, 1.0f / 60.0f);
        assert(coop.player2.health == 0.0f);
        assert(coop.respawn_timer > 2.9f && coop.respawn_timer <= 3.0f);

        /* Negative timers are normalized without downing a healthy player. */
        aether_coop_session_init(&coop);
        aether_world_init(&w);
        coop.respawn_timer = -5.0f;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0u, 1.0f / 60.0f);
        assert(coop.player2.health == 100.0f);
        assert(coop.respawn_timer == 0.0f);
    }
    aether_coop_session_init(&coop);
    /* Co-op simulation clamps stalled/invalid frame deltas safely. */
    aether_world_init(&w);
    aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                               AETHER_BTN_RIGHT, 10.0f);
    assert(coop.player2.position.x <= 3.001f);
    assert(coop.player2.position.x >= 2.999f);
    /* Non-finite Player 1 coordinates must not poison the shared camera. */
    {
        volatile float zero = 0.0f;
        float invalid_coordinate = zero / zero;
        aether_world_init(&w);
        aether_coop_session_init(&coop);
        aether_coop_session_update(&coop, &w, invalid_coordinate,
                                   invalid_coordinate, 0, 1.0f / 60.0f);
        assert(w.camera.target.x == 1.25f);
        assert(w.camera.target.z == 0.0f);
        assert(w.camera.position.x == w.camera.target.x);
        assert(w.camera.position.z > w.camera.target.z + 11.0f);
        assert(w.camera.position.z < w.camera.target.z + 13.0f);
        assert(coop.separation < 10.0f);
    }
    {
        float before = coop.player2.position.x;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                                   AETHER_BTN_RIGHT, -1.0f);
        assert(coop.player2.position.x == before);
    }
    {
        /* SHARED policy must never split, even at maximum player separation. */
        aether_world_init(&w);
        aether_coop_session_init(&coop);
        coop.player2.position.x = 42.0f;
        aether_coop_session_update(&coop, &w, -42.0f, 0.0f, 0u, 1.0f / 60.0f);
        assert(coop.camera_policy.mode == AETHER_COOP_CAMERA_SHARED);
        assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SHARED);
        assert(coop.out_of_range == 1u);
        assert(w.camera.position.x == 0.0f);
        assert(w.camera.position.z == 21.0f);
    }
    {
        /* Player 2 attacks are edge-triggered and award a shared campaign kill. */
        aether_world_init(&w);
        aether_coop_session_init(&coop);
        for (int ei = 0; ei < AETHER_ENEMY_COUNT; ++ei) w.enemies[ei].active = 0;
        w.enemies[0].active = 1u;
        w.enemies[0].health = 50.0f;
        w.enemies[0].position.x = coop.player2.position.x;
        w.enemies[0].position.z = coop.player2.position.z;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                                   AETHER_BTN_CROSS, 1.0f / 60.0f);
        assert(w.enemies[0].active && w.enemies[0].health == 15.0f);
        assert(w.total_kills == 0u);
        /* Holding the attack button does not repeat a one-shot attack. */
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                                   AETHER_BTN_CROSS, 1.0f / 60.0f);
        assert(w.enemies[0].health == 15.0f);
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0u, 1.0f / 60.0f);
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                                   AETHER_BTN_CROSS, 1.0f / 60.0f);
        assert(!w.enemies[0].active && w.total_kills == 1u);
    }
    /* Player 2 is downed at zero health, cannot act, and respawns beside Player 1. */
    {
        float downed_x;
        aether_world_init(&w);
        aether_coop_session_init(&coop);
        for (int ei = 0; ei < AETHER_ENEMY_COUNT; ++ei)
            w.enemies[ei].active = 0u;
        w.enemies[0].active = 1u;
        w.enemies[0].archetype = 1u;
        w.enemies[0].health = 100.0f;
        w.enemies[0].attack_cooldown = 0.0f;
        /* Keep the enemy inside melee range but outside the zero-distance aggro guard. */
        w.enemies[0].position.x = coop.player2.position.x + 0.75f;
        w.enemies[0].position.z = coop.player2.position.z;
        coop.player2.health = 3.0f;
        coop.player2.sprinting = 1u;
        coop.player2.jumping = 1u;
        coop.player2.parkour = 1u;
        coop.player2.climbing = 1u;
        coop.player2.gliding = 1u;
        coop.player2.wall_running = 1u;
        coop.player2.position.y = 2.0f;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0u, 1.0f / 60.0f);
        assert(coop.player2.health == 0.0f);
        assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SHARED);
        assert(!coop.player2.sprinting && !coop.player2.jumping &&
               !coop.player2.parkour && !coop.player2.climbing &&
               !coop.player2.gliding && !coop.player2.wall_running);
        assert(coop.player2.position.y == 0.0f);
        assert(coop.respawn_timer == 3.0f);
        downed_x = coop.player2.position.x;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                                   AETHER_BTN_RIGHT | AETHER_BTN_CROSS,
                                   0.1f);
        assert(coop.player2.position.x == downed_x);
        assert(coop.player2.health == 0.0f);
        assert(coop.respawn_timer > 0.0f);
        for (int ri = 0; ri < 31; ++ri)
            aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0u, 0.1f);
        assert(coop.respawn_timer == 0.0f);
        assert(coop.player2.health == 100.0f);
        assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SHARED);
        assert(coop.player2.biomass == 50.0f);
        assert(coop.player2.position.x == 2.5f);
        assert(coop.player2.position.z == 0.0f);
        assert(coop.player2.attack_timer == 0.0f);
        assert(!coop.player2.attacking && !coop.player2.apex_mode);
    }
    /* Respawn countdown clamps negative and oversized frame deltas. */
    {
        aether_world_init(&w);
        aether_coop_session_init(&coop);
        coop.player2.health = 0.0f;
        coop.respawn_timer = 1.0f;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0u, -0.5f);
        assert(coop.player2.health == 0.0f);
        assert(coop.respawn_timer == 1.0f);
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f, 0u, 10.0f);
        assert(coop.player2.health == 0.0f);
        assert(coop.respawn_timer > 0.89f && coop.respawn_timer < 0.91f);
        assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SHARED);
    }
    /* Restore the independent co-op fixture for the later movement/combat tests. */
    aether_world_init(&w);
    aether_coop_session_init(&coop);
    /* Co-op input sanitizes NaN time and player coordinates before camera math. */
    {
        volatile float zero = 0.0f;
        float invalid_dt = zero / zero;
        float unchanged_x = coop.player2.position.x;
        aether_coop_session_update(&coop, &w, invalid_dt, 999.0f,
                                   AETHER_BTN_RIGHT, invalid_dt);
        assert(coop.player2.position.x == unchanged_x);
        assert(coop.player2.position.z == 0.0f);
        assert(w.camera.target.x == unchanged_x * 0.5f);
        assert(w.camera.target.z == 21.0f); /* P1 Z clamps to 42; midpoint with P2 Z=0 */
        /* A long frame is capped; P2 remains inside the world boundary. */
        coop.player2.position.x = 41.9f;
        aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                                   AETHER_BTN_RIGHT, 10.0f);
        assert(coop.player2.position.x == AETHER_WORLD_LIMIT);
        assert(w.camera.position.x <= AETHER_WORLD_LIMIT);
        assert(w.camera.position.x >= -AETHER_WORLD_LIMIT);
    }
    aether_world_init(&w);
    aether_coop_session_init(&coop);
    /* World entry points tolerate null; invalid/negative time cannot advance simulation. */
    aether_world_init(0);
    aether_world_update(0, 1.0f / 60.0f, 0u);
    aether_world_init(&w);
    {
        u32 frame_before = w.frame;
        volatile float zero = 0.0f;
        float invalid_dt = zero / zero;
        aether_world_update(&w, invalid_dt, AETHER_BTN_RIGHT);
        assert(w.frame == frame_before);
        assert(w.player.position.x == 0.0f);
        aether_world_update(&w, -1.0f, AETHER_BTN_RIGHT);
        assert(w.frame == frame_before);
        assert(w.player.position.x == 0.0f);
        aether_world_update(&w, 10.0f, AETHER_BTN_RIGHT);
        assert(w.frame > frame_before);
        assert(w.player.position.x < 2.0f); /* 10s stall is capped to 250ms */
    }
    aether_world_init(&w);
    aether_world_init(&pulse_world);
    aether_world_init(&skill_world);
    skill_world.player.health = 50.0f;
    for (int si = 0; si < AETHER_ENEMY_COUNT; ++si) skill_world.enemies[si].active = 0;
    skill_world.skill_mask = (1u << 7) | (1u << 8);
    aether_world_update(&skill_world, 1.0f, AETHER_BTN_RIGHT | AETHER_BTN_R1);
    assert(skill_world.player.health > 50.0f);
    assert(skill_world.player.velocity.x > 9.9f);
    aether_world_init(&skill_world);
    skill_world.skill_mask = (1u << 20);
    skill_world.enemies[0].position.x = 2.0f;
    skill_world.enemies[0].health = 100.0f;
    (void)aether_world_neural_pulse(&skill_world);
    assert(skill_world.player.biomass > 75.0f);
    pulse_world.enemies[0].position.x = 2.0f;
    pulse_world.enemies[0].health = 100.0f;
    assert(aether_world_neural_pulse(&pulse_world) > 0);
    assert(pulse_world.enemies[0].active == 0 && pulse_world.total_kills > 0);
    assert(pulse_world.player.biomass == 75.0f);
    assert(aether_world_neural_pulse(&pulse_world) == 0);
    pulse_world.neural_pulse_cooldown = 0.0f;
    pulse_world.player.biomass = 20.0f;
    assert(aether_world_neural_pulse(&pulse_world) == 0);
    w.enemies[0].position.x = 3.5f; w.enemies[0].position.z = 0.0f;
    w.enemies[0].health = 20.0f;
    w.enemies[1].position.x = 2.6f; w.enemies[1].position.z = 0.0f;
    aether_coop_session_update(&coop, &w, 0.0f, 0.0f,
                               AETHER_BTN_RIGHT, 1.0f/60.0f);
    assert(coop.enabled && coop.player2.position.x > 2.5f);
    assert(coop.player2.health < 100.0f); /* nearest enemy can hit P2 */
    assert(coop.camera_policy.mode == AETHER_COOP_CAMERA_SHARED);
    assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SHARED);
    assert(w.camera.position.z <= 23.0f);
    aether_coop_session_update(&coop, &w, -22.0f, -22.0f,
                               AETHER_BTN_CROSS, 1.0f);
    assert(w.total_kills == 1 && !w.enemies[0].active);
    aether_coop_session_update(&coop, &w, -22.0f, -22.0f,
                               0, 1.0f);
    assert(coop.out_of_range);
    assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SHARED);
    assert(w.camera.position.x >= -22.0f && w.camera.position.x <= 22.0f);

    /* Session updates must preserve all three selectable camera policies. */
    for (int ci = 0; ci < AETHER_ENEMY_COUNT; ++ci) w.enemies[ci].active = 0;
    aether_coop_camera_set_mode(&coop.camera_policy, AETHER_COOP_CAMERA_AUTO);
    aether_coop_session_update(&coop, &w, -22.0f, -22.0f, 0, 0.0f);
    assert(coop.camera_policy.mode == AETHER_COOP_CAMERA_AUTO);
    assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
    assert(coop.out_of_range == 0u); /* AUTO split already gives P2 a viewport. */
    aether_coop_camera_set_mode(&coop.camera_policy, AETHER_COOP_CAMERA_SHARED);
    aether_coop_session_update(&coop, &w, -22.0f, -22.0f, 0, 0.0f);
    assert(coop.camera_policy.mode == AETHER_COOP_CAMERA_SHARED);
    assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SHARED);
    assert(coop.out_of_range == 1u); /* Only shared framing needs the edge warning. */
    aether_coop_camera_set_mode(&coop.camera_policy, AETHER_COOP_CAMERA_SPLIT);
    aether_coop_session_update(&coop, &w, -22.0f, -22.0f, 0, 0.0f);
    assert(coop.camera_policy.mode == AETHER_COOP_CAMERA_SPLIT);
    assert(coop.camera_policy.layout == AETHER_COOP_LAYOUT_SPLIT_VERTICAL);
    assert(coop.out_of_range == 0u);

    aether_world_init(&w);
    assert(AETHER_BUILDING_COUNT == 24);
    assert(w.buildings[AETHER_BUILDING_COUNT-1].center.x == 26.0f);
    assert(w.player.health == 100.0f && w.total_kills == 0 && w.wave == 1);
    assert(w.enemies[0].active && w.enemies[AETHER_ENEMY_COUNT-1].active);
    w.enemies[0].position.x = 1.0f;
    w.enemies[0].position.z = 0.0f;
    aether_world_update(&w, 1.0f/60.0f, AETHER_BTN_CROSS);
    assert(w.enemies[0].health < 100.0f);
    aether_world_update(&w, 1.0f/60.0f, 0);
    aether_world_update(&w, 1.0f/60.0f, AETHER_BTN_CROSS);
    aether_world_update(&w, 1.0f/60.0f, 0);
    aether_world_update(&w, 1.0f/60.0f, AETHER_BTN_CROSS);
    assert(w.total_kills >= 1);
    w.player.position.x = AETHER_WORLD_LIMIT;
    aether_world_update(&w, 1.0f/60.0f, AETHER_BTN_RIGHT);
    assert(w.player.position.x <= AETHER_WORLD_LIMIT);

    /* Every fifth combat wave ends with a three-phase sovereign boss. */
    for (int bi = 0; bi < AETHER_ENEMY_COUNT; ++bi) w.enemies[bi].active = 0;
    w.wave = 4;
    w.wave_delay = 0.01f;
    aether_world_update(&w, 0.02f, 0);
    assert(w.wave == 5);
    assert(w.enemies[AETHER_ENEMY_COUNT-1].active);
    assert(w.enemies[AETHER_ENEMY_COUNT-1].is_boss);
    assert(w.enemies[AETHER_ENEMY_COUNT-1].archetype == 3);
    assert(w.enemies[AETHER_ENEMY_COUNT-1].max_health >= 1100.0f);
    w.enemies[AETHER_ENEMY_COUNT-1].health = w.enemies[AETHER_ENEMY_COUNT-1].max_health * 0.60f;
    w.player.position.x = w.enemies[AETHER_ENEMY_COUNT-1].position.x;
    w.player.position.z = w.enemies[AETHER_ENEMY_COUNT-1].position.z;
    aether_world_update(&w, 1.0f/60.0f, 0);
    assert(w.enemies[AETHER_ENEMY_COUNT-1].phase == 2);
    w.enemies[AETHER_ENEMY_COUNT-1].health = w.enemies[AETHER_ENEMY_COUNT-1].max_health * 0.25f;
    aether_world_update(&w, 1.0f/60.0f, 0);
    assert(w.enemies[AETHER_ENEMY_COUNT-1].phase == 3);

    aether_world_init(&w);
    for(int ji=0;ji<AETHER_ENEMY_COUNT;ji++)w.enemies[ji].active=0;
    aether_world_update(&w,1.0f/60.0f,AETHER_BTN_CROSS);
    assert(w.player.jumping&&w.player.velocity.y>0.0f);
    aether_world_update(&w,1.0f/60.0f,0);
    assert(w.player.position.y>0.0f);
    aether_world_init(&w);
    w.player.position.x=-12.0f;w.player.position.z=-18.0f;
    aether_world_update(&w,1.0f/60.0f,(u16)(AETHER_BTN_R1|AETHER_BTN_R2));
    assert(w.swinging&&w.swing_length>1.0f);
    assert(w.swing_anchor.x>w.player.position.x+1.0f || w.swing_anchor.z>w.player.position.z+1.0f);
    aether_world_update(&w,1.0f/60.0f,(u16)(AETHER_BTN_R1|AETHER_BTN_R2|AETHER_BTN_UP));
    assert(w.swinging);
    aether_world_update(&w,1.0f/60.0f,0);
    assert(!w.swinging);

    /* Structural damage is staged and removes collision after the fall. */
    aether_world_init(&w);
    assert(w.buildings[0].health==180.0f && w.buildings[0].collapse_stage==0u);
    assert(aether_world_damage_building(&w,0u,60.0f));
    assert(w.buildings[0].health==120.0f && w.buildings[0].collapse_stage==0u);
    assert(aether_world_damage_building(&w,0u,120.0f));
    assert(w.buildings[0].collapse_stage==1u && w.buildings[0].health==0.0f);
    assert(!aether_world_damage_building(&w,0u,10.0f));
    /* Long frame deltas are capped at 0.25s; advance enough bounded steps
       to preserve the real 0.75s + 0.65s collapse timeline. */
    for(int ci=0;ci<3;ci++) aether_world_update(&w,0.25f,0u);
    assert(w.buildings[0].collapse_stage==2u);
    for(int ci=0;ci<3;ci++) aether_world_update(&w,0.25f,0u);
    assert(w.buildings[0].collapse_stage==3u);
    assert(!aether_world_damage_building(&w,0u,10.0f));
    assert(!aether_world_damage_building(&w,AETHER_BUILDING_COUNT,10.0f));
    assert(!aether_world_damage_building(&w,0u,-1.0f));
    aether_world_init(&w);
    w.player.position.x=w.buildings[22].center.x;
    w.player.position.z=w.buildings[22].center.z;
    (void)aether_world_neural_pulse(&w);
    assert(w.buildings[22].health<=90.0f || w.buildings[22].collapse_stage>0u);

    /* Corrupt runtime coordinates/resources are normalized before physics. */
    aether_world_init(&w);
    w.player.position.x=0.0f/0.0f;
    w.player.position.y=0.0f/0.0f;
    w.player.position.z=1.0f/0.0f;
    w.player.velocity.x=1.0f/0.0f;
    w.player.velocity.y=0.0f/0.0f;
    w.player.velocity.z=-1.0f/0.0f;
    w.player.yaw=0.0f/0.0f;
    w.player.health=0.0f/0.0f;
    w.player.biomass=1.0f/0.0f;
    aether_world_update(&w,0.0f,0u);
    assert(w.player.position.x==0.0f && w.player.position.y==0.0f);
    assert(w.player.position.z==AETHER_WORLD_LIMIT);
    assert(w.player.velocity.x==32.0f && w.player.velocity.y==0.0f);
    assert(w.player.velocity.z==-32.0f && w.player.yaw==0.0f);
    assert(w.player.health==0.0f && w.player.biomass==100.0f);
    assert(w.frame==1u);

    /* Facade sprint starts a mantle; the climb reaches a rooftop. */
    aether_world_init(&w);
    w.player.position.x=-17.0f; w.player.position.z=-18.0f;
    aether_world_update(&w,0.10f,(u16)(AETHER_BTN_R1|AETHER_BTN_RIGHT));
    assert(w.player.parkour || w.player.climbing || w.player.position.y>0.0f);
    for(int pi=0;pi<40;pi++)
        aether_world_update(&w,1.0f/30.0f,(u16)(AETHER_BTN_R1|AETHER_BTN_RIGHT));
    assert(w.player.position.y>=9.0f);

    /* Roofs support landing, jumping, and walking off their edges. */
    aether_world_init(&w);
    w.player.position.x=-12.0f; w.player.position.z=-18.0f;
    w.player.position.y=10.2f; w.player.velocity.y=-4.0f; w.player.jumping=1;
    aether_world_update(&w,0.10f,0);
    assert(w.player.position.y==10.0f && !w.player.jumping);
    aether_world_update(&w,1.0f/60.0f,AETHER_BTN_CROSS);
    assert(w.player.jumping && w.player.velocity.y>0.0f);
    aether_world_update(&w,1.0f/60.0f,0);
    assert(w.player.position.y>10.0f);

    /* A non-parkour approach cannot pass through a building facade. */
    aether_world_init(&w);
    w.player.position.x=-17.0f; w.player.position.z=-18.0f;
    aether_world_update(&w,0.10f,AETHER_BTN_RIGHT);
    aether_world_update(&w,0.10f,AETHER_BTN_RIGHT);
    assert(w.player.position.x<=-16.40f);

    /* Public story APIs reject null callers and contain corrupt mission indices. */
    aether_story_init(0);
    aether_story_update(0, 0u, 0.0f, 0.0f);
    assert(aether_story_current(0) == 0);
    assert(aether_story_progress(0, 0.0f, 0.0f) == 0.0f);
    aether_story_init(&story);
    story.mission_index = 0xFFFFFFFFu;
    assert(aether_story_current(&story) != 0);
    assert(aether_story_progress(&story, 0.0f, 0.0f) == 0.0f);
    aether_story_update(&story, 0u, 0.0f, 0.0f);
    assert(story.campaign_complete);
    assert(story.mission_index == AETHER_STORY_MISSION_COUNT - 1u);

    /* Campaign runtime flags are canonicalized even on invalid-coordinate frames. */
    aether_story_init(&story);
    story.campaign_complete = 2u;
    story.mission_start_kills = 99u;
    aether_story_update(&story, 3u, 1.0f / effect_zero, 0.0f);
    assert(story.campaign_complete == 1u);
    assert(story.mission_start_kills == 3u);
    assert(!story.mission_changed && !story.target_reached);

    /* A reset kill counter cannot soft-lock the current mission quota. */
    aether_story_init(&story);
    story.mission_start_kills = 99u;
    aether_story_update(&story, 0u, 0.0f, 0.0f);
    assert(story.mission_start_kills == 0u);
    assert(story.mission_index == 0u && !story.mission_changed);
    {
        const AetherStoryMission *mission = aether_story_current(&story);
        aether_story_update(&story, mission->required_kills,
                            mission->target_x, mission->target_z);
        assert(story.mission_index == 1u && story.mission_changed);
    }

    /* NaN/infinite/out-of-range player coordinates cannot complete a mission
       or poison the HUD progress calculation, even after the kill quota. */
    aether_story_init(&story);
    {
        const AetherStoryMission *mission = aether_story_current(&story);
        float nan_value = effect_zero / effect_zero;
        float inf_value = 1.0f / effect_zero;
        aether_story_update(&story, mission->required_kills, nan_value, mission->target_z);
        assert(story.mission_index == 0u && !story.mission_changed);
        assert(aether_story_progress(&story, nan_value, mission->target_z) == 0.0f);
        aether_story_update(&story, mission->required_kills, inf_value, mission->target_z);
        assert(story.mission_index == 0u && !story.mission_changed);
        assert(aether_story_progress(&story, inf_value, mission->target_z) == 0.0f);
        aether_story_update(&story, mission->required_kills, 1000001.0f, mission->target_z);
        assert(story.mission_index == 0u && !story.mission_changed);
        assert(aether_story_progress(&story, 1000001.0f, mission->target_z) == 0.0f);
        aether_story_update(&story, mission->required_kills, mission->target_x, mission->target_z);
        assert(story.mission_index == 1u && story.mission_changed);
    }

    aether_story_init(&story);
    assert(aether_story_current(&story)->required_kills == 3);
    aether_story_update(&story, 3, aether_story_current(&story)->target_x, aether_story_current(&story)->target_z);
    assert(story.mission_index == 1 && story.mission_changed);
    /* Mission quotas are local, not ever-growing campaign-wide kill totals. */
    aether_story_update(&story, 3, 0.0f, -4.0f);
    assert(story.mission_index == 1 && !story.mission_changed);
    aether_story_update(&story, 6, aether_story_current(&story)->target_x, aether_story_current(&story)->target_z);
    assert(story.mission_index == 2 && story.mission_changed);
    /* Drive every authored milestone in order, including final completion. */
    aether_story_init(&story);
    for (u32 mission_i = 0u; mission_i < AETHER_STORY_MISSION_COUNT; ++mission_i) {
        const AetherStoryMission *mission = aether_story_current(&story);
        u32 completed_kills = story.mission_start_kills + mission->required_kills;
        aether_story_update(&story, completed_kills, mission->target_x, mission->target_z);
        if (mission_i + 1u < AETHER_STORY_MISSION_COUNT)
            assert(story.mission_index == mission_i + 1u && story.mission_changed);
    }
    assert(story.campaign_complete);
    assert(story.mission_index == AETHER_STORY_MISSION_COUNT - 1u);
    assert(aether_story_progress(&story, 0.0f, 0.0f) == 1.0f);

    aether_economy_init(&economy);
    assert(aether_economy_upgrade_cost(0u, 0u) == 2500u);
    assert(aether_economy_renovate(&economy, &economy_wallet, 0u));
    assert(economy_wallet == 57500u && economy.level[0] == 1u);
    assert(aether_economy_renovate(&economy, &economy_wallet, 0u));
    assert(economy.level[0] == 2u);
    aether_economy_advance_day(&economy);
    assert(economy.daily_income == 420u && economy.bank_balance == 420u);
    aether_economy_advance_day(&economy);
    assert(economy.bank_balance == 840u);
    assert(aether_economy_collect_bank(&economy, &economy_wallet) == 840u);
    assert(economy_wallet == 53340u && economy.bank_balance == 0u);
    {
        AetherEconomy edge_economy;
        u32 edge_wallet = 0xFFFFFFFAu;
        aether_economy_init(&edge_economy);
        edge_economy.bank_balance = 100u;
        assert(aether_economy_collect_bank(&edge_economy, &edge_wallet) == 5u);
        assert(edge_wallet == 0xFFFFFFFFu && edge_economy.bank_balance == 95u);
        assert(aether_economy_collect_bank(&edge_economy, &edge_wallet) == 0u);
        assert(edge_economy.bank_balance == 95u);
        edge_economy.level[0] = 255u;
        edge_economy.day = 0xFFFFFFFFu;
        aether_economy_advance_day(&edge_economy);
        assert(edge_economy.level[0] == 0u && edge_economy.daily_income == 0u);
        assert(edge_economy.day == 0xFFFFFFFFu);
    }
    assert(aether_economy_property_rent(2u) == 180u);
    assert(!aether_economy_renovate(&economy, &economy_wallet, 99u));
    aether_commerce_init(&shop);
    assert(shop.credits == 8000);
    assert(aether_commerce_buy_clothing(&shop, 1));
    assert(shop.credits == 6800 && aether_commerce_equip_clothing(&shop, 1));
    assert(shop.vehicles_owned == 1u && shop.selected_vehicle == 0);
    assert(shop.homes_owned == 1u && shop.current_home == 0);
    assert(aether_commerce_select_vehicle(&shop, 0));
    aether_commerce_update_rewards(&shop, 50);
    assert(shop.credits == 12800);
    assert(aether_commerce_buy_vehicle(&shop, 1));
    assert(shop.selected_vehicle == 1);
    assert(!aether_commerce_buy_vehicle(&shop, 8)); /* garage is full */
    assert(aether_commerce_buy_home(&shop, 0)); /* starter home is owned */
    assert(shop.current_home == 0 && shop.garage_capacity == 2);
    aether_commerce_mission_reward(&shop, 40000);
    assert(aether_commerce_buy_home(&shop, 1));
    assert(shop.current_home == 1 && shop.garage_capacity == 4);
    aether_commerce_mission_reward(&shop, 20000);
    assert(aether_commerce_buy_vehicle(&shop, 8));
    assert(shop.selected_vehicle == 8 && (shop.vehicles_owned & (1u << 8)));
    assert(aether_commerce_vehicle(8)->type == AETHER_VEHICLE_CAR);
    assert(aether_commerce_vehicle(16)->type == AETHER_VEHICLE_MOTORCYCLE);
    assert(aether_commerce_home(7)->garage_slots == 8);
    assert(aether_commerce_clothing(15)->price > 0);

    /* Wallet arithmetic saturates instead of wrapping to zero. */
    shop.credits = 0xFFFFFFF0u;
    aether_commerce_mission_reward(&shop, 100u);
    assert(shop.credits == 0xFFFFFFFFu);
    shop.credits = 0xFFFFFFF0u;
    shop.last_rewarded_kill = 0u;
    aether_commerce_update_rewards(&shop, 0xFFFFFFFFu);
    assert(shop.credits == 0xFFFFFFFFu);
    aether_commerce_mission_reward(0, 100u);
    aether_commerce_update_rewards(0, 10u);
    assert(!aether_commerce_buy_clothing(0, 1u));
    assert(!aether_commerce_equip_clothing(0, 1u));
    assert(!aether_commerce_buy_vehicle(0, 1u));
    assert(!aether_commerce_select_vehicle(0, 1u));
    assert(!aether_commerce_buy_home(0, 1u));
    assert(!aether_commerce_set_home(0, 1u));
    aether_commerce_init(0);

    /* Skill APIs must reject null state and saturate their u16 point balance. */
    aether_skills_init(0);
    aether_skills_update(0, 0xFFFFFFFFu);
    assert(!aether_skills_unlock(0, 0u));
    aether_skills_init(&skills);
    assert(!aether_skills_unlock(&skills, 1u)); /* locked and insufficient kills */
    aether_skills_update(&skills, 0xFFFFFFFFu);
    assert(skills.skill_points == 0xFFFFu);
    aether_skills_update(&skills, 30);
    assert(aether_skills_unlock(&skills, 2));
    assert(skills.unlocked_mask & (1u << 2));
    aether_skills_update(&skills, 300u);
    assert(aether_skills_get(23u) != 0);
    assert(aether_skills_unlock(&skills, 23u));
    assert(skills.unlocked_mask & (1u << 23));
    assert(!aether_skills_unlock(&skills, 24u));

    /* Province catalogue integrity: all 38 entries are addressable and stable. */
    {
        u32 province_i;
        for (province_i = 0u; province_i < AETHER_ID_PROVINCE_COUNT; ++province_i) {
            const AetherIndonesiaProvince *province =
                aether_indonesia_province((u8)province_i);
            assert(province != 0);
            assert(province->id == province_i);
            assert(province->region < AETHER_ID_REGION_COUNT);
            assert(province->province != 0 && province->province[0] != '\0');
            assert(province->capital != 0 && province->capital[0] != '\0');
            assert(province->signature_location != 0 &&
                   province->signature_location[0] != '\0');
        }
        assert(aether_indonesia_province(AETHER_ID_PROVINCE_COUNT) == 0);
        assert(aether_indonesia_province(AETHER_ID_NO_PROVINCE) == 0);
        assert(aether_indonesia_find(0) == 0);
        assert(aether_indonesia_find("") == 0);
        assert(aether_indonesia_region_name(AETHER_ID_REGION_COUNT) == 0);
    }
    aether_indonesia_init(&indonesia);
    assert(aether_indonesia_province_count() == 38u);
    assert(aether_indonesia_region_name(AETHER_ID_PAPUA) != 0);
    assert(aether_indonesia_province(14u)->capital[0] == 'S');
    assert(aether_indonesia_find("Jawa Timur")->id == 14u);
    assert(aether_indonesia_enter(&indonesia, 14u));
    assert(indonesia.zone_generation == 1u);
    assert(aether_indonesia_enter(&indonesia, 14u));
    assert(indonesia.zone_generation == 1u); /* same zone does not reload */
    assert(aether_indonesia_enter(&indonesia, 32u));
    assert(aether_indonesia_enter(&indonesia, 37u));
    assert(aether_indonesia_is_discovered(&indonesia, 14u));
    assert(aether_indonesia_is_discovered(&indonesia, 37u));
    assert(aether_indonesia_discovered_count(&indonesia) == 3u);
    assert(indonesia.zone_generation == 3u);
    assert(!aether_indonesia_enter(&indonesia, 38u));
    save_in.economy = economy;
    /* Exercise every persisted business level and all economy counters. */
    for (int ei = 0; ei < AETHER_CITY_ASSET_COUNT; ++ei)
        save_in.economy.level[ei] = (u8)(ei % (AETHER_CITY_MAX_LEVEL + 1));
    save_in.economy.bank_balance = 0x87654321u;
    save_in.economy.daily_income = 0x12345678u;
    save_in.economy.day = 0x10203040u;
    save_in.indonesia = indonesia;
    save_in.vehicle_health = 73u;
    save_in.vehicle_state = 1u;
    save_in.campaign_complete = 1u;
    save_in.mission_kill_progress = 2u;

    aether_regions_init(&regions);
    aether_regions_update(&regions, 20);
    assert(regions.current_region == 2 && regions.region_changed);
    aether_regions_update(&regions, 0xFFFFFFFFu);
    assert(regions.current_region == AETHER_REGION_COUNT - 1u);
    assert(aether_region_get(AETHER_REGION_COUNT) == 0);
    aether_regions_init(0);
    aether_regions_update(0, 0xFFFFFFFFu);

    aether_language_init(&language);
    assert(aether_language_mission_title(0, &language)[0] != '\0');
    aether_language_toggle(&language);
    assert(language.current == AETHER_LANGUAGE_ENGLISH);
    assert(aether_language_mission_briefing(49, &language)[0] != '\0');

    save_in.mission_index = 12; save_in.total_kills = 37; save_in.credits = 54321;
    save_in.avatar_active = 1u; save_in.avatar_costume = 3u;
    save_in.skill_unlocked_mask = (1u | (1u << 2) | (1u << 23));
    save_in.clothing_owned = 0x0085u; save_in.vehicles_owned = 0x00010021u;
    save_in.homes_owned = 0x05u; save_in.equipped_clothing = 2;
    save_in.selected_vehicle = 16; save_in.current_home = 2;
    save_in.garage_capacity = 5; save_in.player_x = -3.5f;
    save_in.player_y = 2.0f; save_in.player_z = 8.25f;
    save_in.health = 87.5f; save_in.biomass = 61.0f;
    aether_appearance_default(&save_in.appearance);
    aether_relationship_init(&save_in.relationships);
    assert(aether_relationship_register(&save_in.relationships, 0u, 22u));
    save_in.relationships.people[0].affinity = 48u;
    save_in.relationships.people[0].stage = AETHER_RELATIONSHIP_FRIEND;
    save_in.relationships.public_reputation = 73u;
    save_in.relationships.dates_completed = 2u;
    save_in.appearance.hair_style = 7u;
    save_in.appearance.skin_tone = 5u;
    assert(aether_save_encode(&save_in, save_image, sizeof(save_image)));
    assert(aether_save_decode(save_image, sizeof(save_image), &save_out));
    assert(save_out.mission_index == save_in.mission_index);
    assert(save_out.total_kills == save_in.total_kills);
    assert(save_out.credits == save_in.credits);
    assert(save_out.vehicles_owned == save_in.vehicles_owned);
    assert(save_out.player_x == save_in.player_x && save_out.health == save_in.health);
    assert(save_out.appearance.hair_style == 7u && save_out.appearance.skin_tone == 5u);
    assert(save_out.relationships.people[0].affinity == 48u);
    assert(save_out.relationships.public_reputation == 73u && save_out.relationships.dates_completed == 2u);
    assert(save_out.avatar_active == 1u && save_out.avatar_costume == 3u);
    assert(save_out.skill_unlocked_mask == save_in.skill_unlocked_mask);
    for (int ei = 0; ei < AETHER_CITY_ASSET_COUNT; ++ei)
        assert(save_out.economy.level[ei] == save_in.economy.level[ei]);
    assert(save_out.economy.bank_balance == save_in.economy.bank_balance);
    assert(save_out.economy.daily_income == save_in.economy.daily_income);
    assert(save_out.economy.day == save_in.economy.day);
    assert(save_out.indonesia.current_province == save_in.indonesia.current_province);
    assert(save_out.indonesia.discovered_mask_high == save_in.indonesia.discovered_mask_high);
    assert(aether_indonesia_discovered_count(&save_out.indonesia) == 3u);
    assert(save_out.vehicle_health == 73u && save_out.vehicle_state == 1u);
    save_in.vehicle_health = 101u;
    assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
    save_in.vehicle_health = 0u; save_in.vehicle_state = 0u;
    assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
    save_in.vehicle_state = 2u;
    assert(aether_save_encode(&save_in, save_image, sizeof(save_image)));
    assert(aether_save_decode(save_image, sizeof(save_image), &save_out));
    assert(save_out.vehicle_health == 0u && save_out.vehicle_state == 2u);
    save_in.vehicle_health = 73u; save_in.vehicle_state = 1u;
    assert(aether_save_encode(&save_in, save_image, sizeof(save_image)));
    /* v5 saves predate vehicle state and migrate to a pristine vehicle. */
    for (u32 vi = 0u; vi < AETHER_SAVE_SIZE; ++vi) version3_image[vi] = save_image[vi];
    version3_image[4] = 5u; version3_image[5] = 0u;
    version3_image[152] = 0u; version3_image[153] = 0u;
    legacy_checksum = aether_save_checksum(version3_image, 156u);
    version3_image[156] = (u8)(legacy_checksum & 0xFFu);
    version3_image[157] = (u8)((legacy_checksum >> 8) & 0xFFu);
    version3_image[158] = (u8)((legacy_checksum >> 16) & 0xFFu);
    version3_image[159] = (u8)((legacy_checksum >> 24) & 0xFFu);
    assert(aether_save_decode(version3_image, AETHER_SAVE_SIZE, &save_out));
    assert(save_out.vehicle_health == 100u && save_out.vehicle_state == 0u);
    assert(save_out.campaign_complete == 0u);
    assert(save_out.mission_kill_progress == 0u);
    /* Invalid input and undersized output must not partially overwrite a save image. */
    {
        AetherRelationship *person = &save_in.relationships.people[0];
        u8 original = person->available;
        for (u32 oi = 0u; oi < AETHER_SAVE_SIZE; ++oi) save_image[oi] = 0xA5u;
        person->available = 2u;
        assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
        for (u32 oi = 0u; oi < AETHER_SAVE_SIZE; ++oi) assert(save_image[oi] == 0xA5u);
        person->available = original;
        for (u32 oi = 0u; oi < AETHER_SAVE_SIZE; ++oi) save_image[oi] = 0x5Au;
        assert(!aether_save_encode(&save_in, save_image, sizeof(save_image) - 1u));
        for (u32 oi = 0u; oi < AETHER_SAVE_SIZE; ++oi) assert(save_image[oi] == 0x5Au);
    }
    /* Encoder must enforce the same relationship invariants as the decoder. */
    {
        AetherRelationship *person = &save_in.relationships.people[0];
        u8 original;
        original = person->available; person->available = 2u;
        assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
        person->available = original;
        original = person->consent_given; person->consent_given = 2u;
        assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
        person->consent_given = original;
        original = person->affinity; person->affinity = 101u;
        assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
        person->affinity = original;
        original = person->stage; person->stage = (u8)(AETHER_RELATIONSHIP_PARTNER + 1u);
        assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
        person->stage = original;
    }
    assert(aether_save_encode(&save_in, save_image, sizeof(save_image)));
    { u8 old_complete = save_in.campaign_complete; save_in.campaign_complete = 2u;
      assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
      save_in.campaign_complete = old_complete; }
    /* Failed decodes must leave the caller's previous save state untouched. */
    {
        u8 *save_out_bytes = (u8 *)&save_out;
        for (u32 oi = 0u; oi < (u32)sizeof(save_out); ++oi)
            save_out_bytes[oi] = 0xC3u;
        save_image[18] ^= 0x01u;
        assert(!aether_save_decode(save_image, sizeof(save_image), &save_out));
        for (u32 oi = 0u; oi < (u32)sizeof(save_out); ++oi)
            assert(save_out_bytes[oi] == 0xC3u);
        save_image[18] ^= 0x01u;
        assert(!aether_save_decode(save_image, sizeof(save_image) - 1u, &save_out));
        for (u32 oi = 0u; oi < (u32)sizeof(save_out); ++oi)
            assert(save_out_bytes[oi] == 0xC3u);
        /* A valid checksum must not make semantically invalid state loadable. */
        {
            u8 saved_mission[4];
            u32 checksum;
            for (u32 bi = 0u; bi < 4u; ++bi) saved_mission[bi] = save_image[8u + bi];
            save_image[8] = 50u; save_image[9] = 0u;
            save_image[10] = 0u; save_image[11] = 0u;
            checksum = aether_save_checksum(save_image, 156u);
            save_image[156] = (u8)(checksum & 0xFFu);
            save_image[157] = (u8)((checksum >> 8) & 0xFFu);
            save_image[158] = (u8)((checksum >> 16) & 0xFFu);
            save_image[159] = (u8)((checksum >> 24) & 0xFFu);
            assert(!aether_save_decode(save_image, sizeof(save_image), &save_out));
            for (u32 oi = 0u; oi < (u32)sizeof(save_out); ++oi)
                assert(save_out_bytes[oi] == 0xC3u);
            for (u32 bi = 0u; bi < 4u; ++bi) save_image[8u + bi] = saved_mission[bi];
            checksum = aether_save_checksum(save_image, 156u);
            save_image[156] = (u8)(checksum & 0xFFu);
            save_image[157] = (u8)((checksum >> 8) & 0xFFu);
            save_image[158] = (u8)((checksum >> 16) & 0xFFu);
            save_image[159] = (u8)((checksum >> 24) & 0xFFu);
        }
    }
    /* A checksum-valid image with an invalid relationship flag is rejected. */
    save_image[61] = 2u;
    legacy_checksum = aether_save_checksum(save_image, 156u);
    save_image[156] = (u8)(legacy_checksum & 0xFFu);
    save_image[157] = (u8)((legacy_checksum >> 8) & 0xFFu);
    save_image[158] = (u8)((legacy_checksum >> 16) & 0xFFu);
    save_image[159] = (u8)((legacy_checksum >> 24) & 0xFFu);
    assert(!aether_save_decode(save_image, sizeof(save_image), &save_out));
    assert(aether_save_encode(&save_in, save_image, sizeof(save_image)));
    /* Decoder must reject headers shorter than the fixed 8-byte prefix. */
    assert(!aether_save_decode(legacy_image, 0u, &save_out));
    assert(!aether_save_decode(legacy_image, 3u, &save_out));
    assert(!aether_save_decode(legacy_image, 7u, &save_out));
    /* v2 saves were 64 bytes; migration keeps campaign and appearance data. */
    for (int li = 0; li < 60; ++li) legacy_image[li] = save_image[li];
    legacy_image[4] = 2u; legacy_image[5] = 0u;
    legacy_image[6] = 64u; legacy_image[7] = 0u;
    legacy_checksum = aether_save_checksum(legacy_image, 60u);
    legacy_image[60] = (u8)(legacy_checksum & 0xFFu);
    legacy_image[61] = (u8)((legacy_checksum >> 8) & 0xFFu);
    legacy_image[62] = (u8)((legacy_checksum >> 16) & 0xFFu);
    legacy_image[63] = (u8)((legacy_checksum >> 24) & 0xFFu);
    assert(aether_save_decode(legacy_image, sizeof(legacy_image), &save_out));
    assert(save_out.mission_index == 12u && save_out.credits == 54321u);
    assert(save_out.appearance.hair_style == 7u);
    assert(save_out.relationships.people[0].available == 1u);
    assert(save_out.avatar_active == 0u && save_out.avatar_costume == 0u);
    assert(save_out.skill_unlocked_mask == 1u);
    assert(save_out.campaign_complete == 0u);
    assert(save_out.vehicle_health == 100u && save_out.vehicle_state == 0u);
    assert(save_out.mission_kill_progress == 0u);
    for (u32 vi = 0u; vi < AETHER_SAVE_SIZE; ++vi) version3_image[vi] = save_image[vi];
    version3_image[4] = 3u; version3_image[5] = 0u;
    version3_image[6] = 120u; version3_image[7] = 0u;
    version3_image[58] = 0u; version3_image[59] = 0u;
    legacy_checksum = aether_save_checksum(version3_image, 116u);
    version3_image[116] = (u8)(legacy_checksum & 0xFFu);
    version3_image[117] = (u8)((legacy_checksum >> 8) & 0xFFu);
    version3_image[118] = (u8)((legacy_checksum >> 16) & 0xFFu);
    version3_image[119] = (u8)((legacy_checksum >> 24) & 0xFFu);
    assert(aether_save_decode(version3_image, 120u, &save_out));
    assert(save_out.avatar_active == 0u && save_out.avatar_costume == 0u);
    assert(save_out.skill_unlocked_mask == 1u);
    assert(save_out.campaign_complete == 0u);
    /* v5 keeps economy/world persistence but predates vehicle damage fields. */
    for (u32 v5i = 0u; v5i < AETHER_SAVE_SIZE; ++v5i) version5_image[v5i] = save_image[v5i];
    version5_image[4] = 5u; version5_image[5] = 0u;
    version5_image[152] = 0u; version5_image[153] = 2u;
    legacy_checksum = aether_save_checksum(version5_image, 156u);
    version5_image[156] = (u8)(legacy_checksum & 0xFFu);
    version5_image[157] = (u8)((legacy_checksum >> 8) & 0xFFu);
    version5_image[158] = (u8)((legacy_checksum >> 16) & 0xFFu);
    version5_image[159] = (u8)((legacy_checksum >> 24) & 0xFFu);
    assert(aether_save_decode(version5_image, sizeof(version5_image), &save_out));
    assert(save_out.economy.bank_balance == save_in.economy.bank_balance);
    assert(save_out.indonesia.discovered_mask_low == save_in.indonesia.discovered_mask_low);
    assert(save_out.vehicle_health == 100u && save_out.vehicle_state == 0u);
    save_image[18] ^= 0x40u;
    assert(!aether_save_decode(save_image, sizeof(save_image), &save_out));
    assert(!aether_save_decode(save_image, sizeof(save_image)-1u, &save_out));
    save_in.mission_index = 50;
    assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
    save_in.mission_index = 12;
    save_in.player_x = 0.0f / 0.0f;
    assert(!aether_save_encode(&save_in, save_image, sizeof(save_image)));
    save_in.player_x = -3.5f;
    assert(aether_save_encode(&save_in, save_image, sizeof(save_image)));
    save_image[4] = 99u;
    assert(!aether_save_decode(save_image, sizeof(save_image), &save_out));

    assert(aether_content_total() == AETHER_CONTENT_TOTAL);
    assert(aether_content_total() >= 200u);
    assert(aether_content_count(AETHER_CONTENT_CHARACTER) == 24u);
    assert(aether_content_count(AETHER_CONTENT_COSTUME) == 40u);
    assert(aether_content_count(AETHER_CONTENT_ACTIVITY) == 50u);
    assert(aether_content_count(AETHER_CONTENT_ENEMY) == 30u);
    assert(aether_content_count(AETHER_CONTENT_SKILL) == 24u);
    assert(aether_content_count(AETHER_CONTENT_REWARD) == 32u);
    assert(aether_content_count(AETHER_CONTENT_WORLD_EVENT) == 48u);
    assert(aether_content_get(AETHER_CONTENT_WORLD_EVENT, 47u)->id == 47u);
    assert(aether_content_get(AETHER_CONTENT_WORLD_EVENT, 48u) == 0);
    assert(aether_content_get(AETHER_CONTENT_CHARACTER, 1u)->name[0] == 'A');
    assert(aether_content_get(AETHER_CONTENT_COSTUME, 35u)->name[0] == 'A');
    assert(aether_content_get(AETHER_CONTENT_ACTIVITY, 49u)->name[0] == 'E');
    assert(aether_content_get(AETHER_CONTENT_REWARD, 31u)->id == 31u);
    assert(aether_content_get(AETHER_CONTENT_REWARD, 32u) == 0);
    assert(aether_content_count((AetherContentCategory)99) == 0u);
    /* Fixed-slot traffic moves deterministically and exposes safe collision bounds. */
    {
        AetherTraffic traffic_a,traffic_b;
        u32 ti;
        aether_traffic_init(&traffic_a);
        aether_traffic_init(&traffic_b);
        assert(aether_traffic_collision(&traffic_a,-3.0f,-22.0f,1.0f));
        assert(!aether_traffic_collision(&traffic_a,0.0f,0.0f,1.0f));
        assert(!aether_traffic_collision(&traffic_a,0.0f/0.0f,0.0f,1.0f));
        aether_traffic_update(&traffic_a,0.20f);
        aether_traffic_update(&traffic_b,0.20f);
        assert(traffic_a.frames==1u&&traffic_b.frames==1u);
        for(ti=0;ti<AETHER_TRAFFIC_COUNT;ti++){
            assert(traffic_a.cars[ti].x==traffic_b.cars[ti].x);
            assert(traffic_a.cars[ti].z==traffic_b.cars[ti].z);
            assert(traffic_a.cars[ti].active==1u);
        }
        aether_traffic_update(&traffic_a,10.0f);
        assert(traffic_a.frames==2u);
        assert(!aether_traffic_collision(&traffic_a,0.0f,0.0f,-1.0f));
        {
            AetherTraffic long_run;
            u32 step, i, j;
            aether_traffic_init(&long_run);
            for(i=0u;i<AETHER_TRAFFIC_COUNT;i++)
                for(j=i+1u;j<AETHER_TRAFFIC_COUNT;j++)
                    if(long_run.cars[i].lane==long_run.cars[j].lane)
                        assert(long_run.cars[i].direction==long_run.cars[j].direction);
            for(step=0u;step<1000u;step++) aether_traffic_update(&long_run,0.25f);
            assert(long_run.frames==1000u);
            for(i=0u;i<AETHER_TRAFFIC_COUNT;i++) {
                assert(long_run.cars[i].z>=-42.0f&&long_run.cars[i].z<=42.0f);
                for(j=0u;j<AETHER_TRAFFIC_COUNT;j++) {
                    float gap;
                    if(i==j||long_run.cars[i].lane!=long_run.cars[j].lane)continue;
                    gap=(long_run.cars[j].z-long_run.cars[i].z)*
                        (float)long_run.cars[i].direction;
                    while(gap<0.0f)gap+=84.0f;
                    while(gap>=84.0f)gap-=84.0f;
                    assert(gap>3.0f);
                }
            }
            {
                u32 before=long_run.frames;
                aether_traffic_update(&long_run,-1.0f);
                assert(long_run.frames==before);
                aether_traffic_update(&long_run,0.0f/0.0f);
                assert(long_run.frames==before);
            }
            {
                AetherTraffic invalid_speed;
                float original_z;
                aether_traffic_init(&invalid_speed);
                original_z=invalid_speed.cars[0].z;
                invalid_speed.cars[0].speed=-1.0f;
                aether_traffic_update(&invalid_speed,0.25f);
                assert(invalid_speed.cars[0].z==original_z);
                invalid_speed.cars[0].speed=0.0f/0.0f;
                aether_traffic_update(&invalid_speed,0.25f);
                assert(invalid_speed.cars[0].z==original_z);
                /* Reject finite but physically absurd speeds before a single-wrap
                   update can leave the bounded road interval. */
                invalid_speed.cars[0].speed=4096.0f;
                aether_traffic_update(&invalid_speed,0.25f);
                assert(invalid_speed.cars[0].z==original_z);
                assert(invalid_speed.cars[0].z>=-42.0f&&invalid_speed.cars[0].z<=42.0f);
            }
        }
    }
    /* Corrupt traffic routing metadata is quarantined before leader selection. */
    {
        AetherTraffic corrupt_routes;
        aether_traffic_init(&corrupt_routes);
        corrupt_routes.cars[0].z = 0.0f;
        corrupt_routes.cars[0].speed = 4.0f;
        corrupt_routes.cars[1].z = 5.0f;
        corrupt_routes.cars[1].direction = 0;
        corrupt_routes.cars[2].lane = 255u;
        corrupt_routes.cars[3].active = 2u;
        aether_traffic_update(&corrupt_routes, 0.25f);
        assert(corrupt_routes.cars[0].z == 1.0f);
        assert(corrupt_routes.cars[1].active == 0u);
        assert(corrupt_routes.cars[2].active == 0u);
        assert(corrupt_routes.cars[3].active == 0u);
    }
    /* Collision queries reject invalid active flags and routing metadata,
       even when called before traffic_update has quarantined those cars. */
    {
        AetherTraffic corrupt_collision;
        u32 ci;
        aether_traffic_init(&corrupt_collision);
        for(ci=0u;ci<AETHER_TRAFFIC_COUNT;ci++)
            corrupt_collision.cars[ci].active=0u;
        corrupt_collision.cars[0].active=2u;
        corrupt_collision.cars[0].x=0.0f;
        corrupt_collision.cars[0].z=0.0f;
        corrupt_collision.cars[1].active=1u;
        corrupt_collision.cars[1].lane=255u;
        corrupt_collision.cars[1].x=0.0f;
        corrupt_collision.cars[1].z=0.0f;
        corrupt_collision.cars[2].active=1u;
        corrupt_collision.cars[2].direction=0;
        corrupt_collision.cars[2].x=0.0f;
        corrupt_collision.cars[2].z=0.0f;
        assert(!aether_traffic_collision(&corrupt_collision,0.0f,0.0f,1.0f));
        corrupt_collision.cars[0].active=0u;
        corrupt_collision.cars[1].active=0u;
        corrupt_collision.cars[2].active=0u;
        corrupt_collision.cars[3].active=1u;
        corrupt_collision.cars[3].lane=0u;
        corrupt_collision.cars[3].direction=1;
        corrupt_collision.cars[3].x=0.0f;
        corrupt_collision.cars[3].z=0.0f;
        assert(aether_traffic_collision(&corrupt_collision,0.0f,0.0f,1.0f));
    }
    /* A fast follower must preserve the five-unit gap behind a stopped leader
       in both lane directions, including the road's wraparound coordinates. */
    {
        AetherTraffic following;
        u32 fi;
        int pass;
        for (pass = 0; pass < 2; ++pass) {
            s8 direction = pass == 0 ? 1 : -1;
            float gap;
            aether_traffic_init(&following);
            for (fi = 0u; fi < AETHER_TRAFFIC_COUNT; ++fi)
                following.cars[fi].active = 0u;
            following.cars[0].active = 1u;
            following.cars[0].lane = 0u;
            following.cars[0].direction = direction;
            following.cars[0].z = 0.0f;
            following.cars[0].speed = 0.0f;
            following.cars[1].active = 1u;
            following.cars[1].lane = 0u;
            following.cars[1].direction = direction;
            following.cars[1].z = direction > 0 ? -8.0f : 8.0f;
            following.cars[1].speed = 12.0f;
            aether_traffic_update(&following, 0.25f);
            gap = (following.cars[0].z - following.cars[1].z) *
                  (float)direction;
            while (gap < 0.0f) gap += 84.0f;
            while (gap >= 84.0f) gap -= 84.0f;
            assert(gap >= 4.999f);
            assert(gap <= 5.001f);
        }
    }
    /* Renderer building LOD culls distant geometry without changing simulation state. */
    {
        AetherWorld lod_world;
        u8 lod_id=0u;
        float bx,bz;
        aether_world_init(&lod_world);
        bx=lod_world.buildings[lod_id].center.x;
        bz=lod_world.buildings[lod_id].center.z;
        assert(aether_world_building_lod(&lod_world,lod_id,bx,bz)==AETHER_WORLD_LOD_HIGH);
        assert(aether_world_building_lod(&lod_world,lod_id,bx+25.0f,bz)==AETHER_WORLD_LOD_MEDIUM);
        assert(aether_world_building_lod(&lod_world,lod_id,bx+35.0f,bz)==AETHER_WORLD_LOD_LOW);
        assert(aether_world_building_lod(&lod_world,lod_id,bx+50.0f,bz)==AETHER_WORLD_LOD_CULLED);
        assert(aether_world_building_lod(&lod_world,AETHER_BUILDING_COUNT,bx,bz)==AETHER_WORLD_LOD_CULLED);
        assert(aether_world_building_lod(&lod_world,lod_id,0.0f/0.0f,bz)==AETHER_WORLD_LOD_CULLED);
        assert(aether_world_building_lod(&lod_world,lod_id,1000.0f,bz)==AETHER_WORLD_LOD_CULLED);
        assert(lod_world.buildings[lod_id].health==180.0f);
    }
    /* Vehicle/building collision uses expanded AABBs and releases rubble after collapse. */
    {
        AetherWorld collision_world;
        u32 ci;
        aether_world_init(&collision_world);
        assert(aether_world_vehicle_collision(&collision_world,
            collision_world.buildings[0].center.x,
            collision_world.buildings[0].center.z,1.1f));
        assert(!aether_world_vehicle_collision(&collision_world,0.0f,0.0f,1.1f));
        assert(!aether_world_vehicle_collision(&collision_world,0.0f/0.0f,0.0f,1.1f));
        assert(!aether_world_vehicle_collision(&collision_world,0.0f,0.0f,-1.0f));
        for(ci=0u;ci<AETHER_BUILDING_COUNT;ci++) collision_world.buildings[ci].collapse_stage=2u;
        assert(!aether_world_vehicle_collision(&collision_world,
            collision_world.buildings[0].center.x,
            collision_world.buildings[0].center.z,1.1f));
    }
    /* Vehicle repair is atomic, costs credits, and restores disabled/exploded cars. */
    {
        AetherVehicleDamage repair_vehicle;
        u32 wallet=500u;
        aether_vehicle_damage_init(&repair_vehicle);
        assert(!aether_vehicle_repair(&repair_vehicle,&wallet,250u));
        assert(wallet==500u && repair_vehicle.state==AETHER_VEHICLE_INTACT);
        assert(aether_vehicle_damage_apply(&repair_vehicle,40.0f));
        assert(repair_vehicle.state==AETHER_VEHICLE_DAMAGED);
        assert(!aether_vehicle_repair(&repair_vehicle,&wallet,0u));
        assert(!aether_vehicle_repair(&repair_vehicle,&wallet,600u));
        assert(wallet==500u && repair_vehicle.health==60.0f);
        assert(aether_vehicle_repair(&repair_vehicle,&wallet,250u));
        assert(wallet==250u && repair_vehicle.health==100.0f);
        assert(repair_vehicle.state==AETHER_VEHICLE_INTACT && aether_vehicle_can_drive(&repair_vehicle));
        assert(aether_vehicle_damage_apply(&repair_vehicle,120.0f));
        assert(repair_vehicle.state==AETHER_VEHICLE_DISABLED);
        assert(aether_vehicle_repair(&repair_vehicle,&wallet,250u));
        assert(wallet==0u && repair_vehicle.state==AETHER_VEHICLE_INTACT);
        assert(!aether_vehicle_repair(&repair_vehicle,&wallet,1u));
        assert(wallet==0u);
        assert(!aether_vehicle_repair(&repair_vehicle,0,1u));
        repair_vehicle.state=AETHER_VEHICLE_DAMAGED;
        repair_vehicle.health=0.0f/0.0f;
        wallet=250u;
        assert(!aether_vehicle_repair(&repair_vehicle,&wallet,250u));
        assert(wallet==250u);
        assert(repair_vehicle.health!=repair_vehicle.health);

    }
    /* Screen-space frustum guard keeps off-viewport effects out of the GS packet. */
    assert(aether_effects_screen_visible(0.0f,0.0f,640.0f,448.0f,8.0f));
    assert(aether_effects_screen_visible(-8.0f,456.0f,640.0f,448.0f,8.0f));
    assert(!aether_effects_screen_visible(-8.1f,100.0f,640.0f,448.0f,8.0f));
    assert(!aether_effects_screen_visible(649.0f,100.0f,640.0f,448.0f,8.0f));
    assert(!aether_effects_screen_visible(100.0f,457.0f,640.0f,448.0f,8.0f));
    assert(!aether_effects_screen_visible(100.0f,100.0f,0.0f,448.0f,8.0f));
    assert(!aether_effects_screen_visible(0.0f/0.0f,100.0f,640.0f,448.0f,8.0f));
    /* Corrupt active effect state is culled before it can poison simulation/render data. */
    {
        AetherEffects corrupt;
        aether_effects_init(&corrupt);
        assert(aether_effects_spawn(&corrupt,AETHER_EFFECT_DEBRIS,0,1,0,0,1,0,1,1));
        corrupt.items[0].x=0.0f/0.0f;
        aether_effects_update(&corrupt,0.016f);
        assert(aether_effects_active_count(&corrupt)==0u);
        assert(corrupt.dropped_visuals==1u);
        assert(aether_effects_spawn(&corrupt,AETHER_EFFECT_SMOKE,0,1,0,0,1,0,1,1));
        corrupt.items[1].type=255u;
        aether_effects_update(&corrupt,0.016f);
        /* Slot 1 belongs to the other half of the staggered update pool. */
        assert(aether_effects_active_count(&corrupt)==1u);
        aether_effects_update(&corrupt,0.016f);
        assert(aether_effects_active_count(&corrupt)==0u);
        assert(corrupt.dropped_visuals==2u);
    }
    /* Effects pool remains bounded and rejects invalid or extreme input. */
    {
        AetherEffects fx;
        u32 fi;
        aether_effects_init(&fx);
        assert(!aether_effects_spawn(&fx,(AetherEffectType)-1,0,0,0,0,0,0,1,1));
        assert(!aether_effects_spawn(&fx,AETHER_EFFECT_FLASH,5000,0,0,0,0,0,1,1));
        for(fi=0;fi<AETHER_EFFECT_CAPACITY;fi++)
            assert(aether_effects_spawn(&fx,AETHER_EFFECT_DEBRIS,(float)fi,0,0,0,1,0,1,1));
        assert(aether_effects_active_count(&fx)==AETHER_EFFECT_CAPACITY);
        assert(aether_effects_spawn(&fx,AETHER_EFFECT_DEBRIS,0.5f,0,0,0,1,0,1,1));
        assert(aether_effects_active_count(&fx)==AETHER_EFFECT_CAPACITY);
        assert(fx.merged_visuals==1u);
        assert(!aether_effects_spawn(&fx,AETHER_EFFECT_FLASH,1000,0,0,0,0,0,1,1));
        assert(fx.dropped_visuals==1u);
        {
            const AetherEffect *sample = aether_effects_get(&fx, 0u);
            assert(sample != 0 && sample->active);
            assert(aether_effects_lod(sample, sample->x, sample->y, sample->z) == AETHER_EFFECT_LOD_FULL);
            assert(aether_effects_lod(sample, sample->x + 15.0f, sample->y, sample->z) == AETHER_EFFECT_LOD_CULLED);
            assert(aether_effects_lod(sample, sample->x + 28.0f, sample->y, sample->z) == AETHER_EFFECT_LOD_CULLED);
            assert(aether_effects_lod(sample, sample->x + 31.0f, sample->y, sample->z) == AETHER_EFFECT_LOD_CULLED);
            assert(aether_effects_lod(sample, 5000.0f, 0.0f, 0.0f) == AETHER_EFFECT_LOD_CULLED);
        }
        aether_effects_update(&fx,0.05f);
        assert(aether_effects_active_count(&fx)<=AETHER_EFFECT_CAPACITY);
        aether_effects_update(&fx,1000.0f);
        assert(aether_effects_active_count(&fx)<=AETHER_EFFECT_CAPACITY);
    }

    /* Combined deterministic stress: all prototype buildings collapse while
       repeated visual bursts compete for the fixed 32-slot effects pool. */
    {
        AetherWorld world_a, world_b;
        AetherEffects fx_a, fx_b;
        u32 bi, burst;
        aether_world_init(&world_a);
        aether_world_init(&world_b);
        aether_effects_init(&fx_a);
        aether_effects_init(&fx_b);
        for (bi=0u; bi<AETHER_BUILDING_COUNT; ++bi) {
            assert(aether_world_damage_building(&world_a,(u8)bi,180.0f));
            assert(aether_world_damage_building(&world_b,(u8)bi,180.0f));
            assert(world_a.buildings[bi].collapse_stage==1u);
            assert(world_b.buildings[bi].collapse_stage==1u);
        }
        for (burst=0u; burst<24u; ++burst) {
            float x=(float)(burst%6u)*2.0f;
            float z=(float)(burst/6u)*2.0f;
            aether_effects_burst(&fx_a,x,1.0f,z);
            aether_effects_burst(&fx_b,x,1.0f,z);
        }
        assert(aether_effects_active_count(&fx_a)<=AETHER_EFFECT_CAPACITY);
        assert(aether_effects_active_count(&fx_b)==aether_effects_active_count(&fx_a));
        assert(fx_a.merged_visuals>0u && fx_a.dropped_visuals>0u);
        assert(fx_a.merged_visuals==fx_b.merged_visuals);
        assert(fx_a.dropped_visuals==fx_b.dropped_visuals);
        for (bi=0u; bi<AETHER_EFFECT_CAPACITY; ++bi) {
            const AetherEffect *a=aether_effects_get(&fx_a,bi);
            const AetherEffect *b=aether_effects_get(&fx_b,bi);
            assert(a && b && a->active==b->active && a->type==b->type);
            assert(a->x==b->x && a->y==b->y && a->z==b->z);
            assert(a->age==b->age && a->lifetime==b->lifetime && a->size==b->size);
        }
        for (burst=0u; burst<6u; ++burst) {
            aether_world_update(&world_a,0.25f,0u);
            aether_world_update(&world_b,0.25f,0u);
        }
        for (bi=0u; bi<AETHER_BUILDING_COUNT; ++bi) {
            assert(world_a.buildings[bi].collapse_stage==3u);
            assert(world_b.buildings[bi].collapse_stage==3u);
            assert(world_a.buildings[bi].collapse_stage==world_b.buildings[bi].collapse_stage);
        }
        assert(world_a.frame==world_b.frame);
        aether_effects_update(&fx_a,0.10f);
        aether_effects_update(&fx_b,0.10f);
        assert(aether_effects_active_count(&fx_a)==aether_effects_active_count(&fx_b));
    }
    puts("PASS: gameplay, effect LOD, 24-building collapse and deterministic burst stress");
    return 0;
}
""")
    sources = [
        "src/world.c", "src/story.c", "src/commerce.c",
        "src/skills.c", "src/regions.c", "src/language.c", "src/save.c",
        "src/coop_camera.c", "src/coop_session.c", "src/appearance.c", "src/relationship.c", "src/npc_world.c", "src/content_catalog.c", "src/economy.c", "src/indonesia.c", "src/effects.c", "src/vehicle_damage.c", "src/traffic.c", "src/weather.c"
    ]
    subprocess.run([
        "cc", "-std=c99", "-Wall", "-Wextra", "-Werror",
        "-I", str(td), "-I", str(root / "src"),
        *[str(root / source) for source in sources],
        str(td / "test.c"), "-o", str(td / "test")
    ], check=True)
    subprocess.run([str(td / "test")], check=True)

# Keep the effect hot-path allocation-free: effects use fixed storage only.
effects_source = (root / "src/effects.c").read_text(encoding="utf-8")
for allocator in ("malloc(", "calloc(", "realloc(", "free("):
    assert allocator not in effects_source, f"unexpected heap allocator in effects.c: {allocator}"

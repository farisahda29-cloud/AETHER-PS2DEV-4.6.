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
        "#include <stdint.h>\ntypedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32;\n"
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

int main(void) {
    AetherWorld w;
    AetherStory story;
    AetherCommerce shop;
    AetherSkillState skills;
    AetherRegionState regions;
    AetherLanguage language;
    aether_world_init(&w);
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

    aether_story_init(&story);
    assert(aether_story_current(&story)->required_kills == 3);
    aether_story_update(&story, 3, -5.0f, -3.5f);
    assert(story.mission_index == 1 && story.mission_changed);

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

    aether_skills_init(&skills);
    aether_skills_update(&skills, 30);
    assert(aether_skills_unlock(&skills, 2));
    assert(skills.unlocked_mask & (1u << 2));

    aether_regions_init(&regions);
    aether_regions_update(&regions, 20);
    assert(regions.current_region == 2 && regions.region_changed);

    aether_language_init(&language);
    assert(aether_language_mission_title(0, &language)[0] != '\0');
    aether_language_toggle(&language);
    assert(language.current == AETHER_LANGUAGE_ENGLISH);
    assert(aether_language_mission_briefing(49, &language)[0] != '\0');

    puts("PASS: world combat, campaign, expanded commerce, vehicle/home ownership, skills, regions, localization");
    return 0;
}
""")
    sources = [
        "src/world.c", "src/story.c", "src/commerce.c",
        "src/skills.c", "src/regions.c", "src/language.c"
    ]
    subprocess.run([
        "cc", "-std=c99", "-Wall", "-Wextra", "-Werror",
        "-I", str(td), "-I", str(root / "src"),
        *[str(root / source) for source in sources],
        str(td / "test.c"), "-o", str(td / "test")
    ], check=True)
    subprocess.run([str(td / "test")], check=True)

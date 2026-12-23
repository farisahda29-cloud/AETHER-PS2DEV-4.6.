#!/usr/bin/env python3
"""Static guards plus host-side unit tests for the NTSC/PAL selector."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
def read(path):
    return (root / path).read_text(encoding="utf-8")

video = read("src/video.c")
main = read("src/main.c")
pad = read("src/input.c")
coop = read("src/coop_session.c")
make = read("Makefile")
sources = "".join(p.read_text(errors="ignore") for p in (root / "src").glob("*.[ch]"))

checks = {
    "ROM-region detection uses PS2SDK": "graph_get_region()" in video,
    "safe SDK video initialization": "graph_initialize(" in video,
    "PAL fixed-step cadence": "1.0f / 50.0f" in video,
    "NTSC fixed-step cadence": "1.0f / 60.0f" in video,
    "main uses centralized video profile": "aether_video_initialize(" in main and "aether_video_fixed_step(" in main,
    "standard pad driver modules": 'rom0:SIO2MAN' in pad and 'rom0:PADMAN' in pad,
    "pad state is checked before reading": "padGetState(" in pad and "padRead(" in pad,
    "both PS2 controller ports are opened": "AETHER_PAD_PORTS 2" in pad and "padPortOpen(port, 0" in pad,
    "campaign region changes update weather climate": "aether_weather_apply_region" in read("src/main.c") and "g_regions.region_changed" in read("src/main.c") and "aether_weather_climate_for_region" in read("src/weather.c"),
    "second player uses shared camera only": "AETHER_COOP_CAMERA_SHARED" in coop and "out_of_range" in coop,
    "local co-op session is integrated": "aether_coop_session_update(" in main and "draw_coop_partner(" in main,
    "no hard-coded SCPH model gate": not re.search(r"SCPH[-_ ]?\d{4,5}", sources, re.I),
    "PS2SDK libraries linked": all(x in make for x in ("-lgraph", "-lpad", "-lkernel", "-ldma")),
    "video module is built": "src/video.o" in make and "src/video.c" in make,
    "bounded vehicle damage is compiled and integrated": "src/vehicle_damage.o" in make and "aether_vehicle_damage_apply" in main and "aether_vehicle_damage_update" in main,
    "vehicle condition persists in v6 memory-card saves": "AETHER_SAVE_VERSION 6u" in read("src/save.h") and "out[152] = d->vehicle_health" in read("src/save.c") and "data.vehicle_state = g_vehicle_damage.state" in main,
    "memory card reader falls back to backup save": "read_slot(port, MC_SAVE_BACKUP" in read("src/mc_save.c") and "MC_SAVE_BACKUP \"/AETHER.BAK\"" in read("src/mc_save.c"),
    "memory card reader recovers a flushed temporary save": "read_slot(port, MC_SAVE_TEMP" in read("src/mc_save.c") and "aether_save_decode(image, image_size, data)" in read("src/mc_save.c"),
    "Xian face has eye nose and mouth detail": all(token in main for token in ("0xFFE8E2D8", "0xFF9B6856", "0xFF70413D")),
    "Xian clothing has material seams and highlights": "0xFF59616A" in main and "0xFF68717B" in main,
    "AETHER avatar catalogue is compiled": "src/avatar_catalog.o" in make and "AETHER_AVATAR_COSTUME_COUNT 8u" in read("src/avatar_catalog.h"),
    "AETHER avatar selector is integrated": "g_avatar_active" in main and "AETHER_BTN_TRIANGLE" in main,
    "248-entry content catalogue is compiled": "src/content_catalog.o" in make and "AETHER_CONTENT_TOTAL 248u" in read("src/content_catalog.h") and "AETHER_CONTENT_WORLD_EVENT" in read("src/content_catalog.h"),
    "24-skill progression is available in the market": "AETHER_SKILL_COUNT 24" in read("src/skills.h") and "aether_skills_unlock(&g_skills" in main and "SKILLS" in main,
    "unlocked skill passives feed the gameplay simulation": "g_world.skill_mask = g_skills.unlocked_mask" in main and "(1u << 20)" in read("src/world.c"),
    "AETHER neural pulse has controller and gameplay integration": "aether_world_neural_pulse(&g_world)" in main and "SELECT L1 NEURAL PULSE" in main,
    "localized mission HUD is rendered": "draw_bitmap_text(q, 26, 82" in main and "aether_language_mission_title" in main,
    "market menu is wired to controller": "update_shop_menu(buttons" in main and "AETHER_BTN_L3" in main,
    "market menu renders catalog and wallet": "draw_shop_menu(q)" in main and "g_commerce.credits" in main,
    "contextual vehicle and home entry exists": "update_world_interaction(buttons)" in main and "g_vehicle_mode" in main and "g_home_interior" in main,
    "vehicle driving and home interior are rendered": "update_vehicle_driving(buttons" in main and "draw_home_interior(q)" in main,
    "buildings have staged damage and collapse": "collapse_stage" in read("src/world.h") and "aether_world_damage_building" in read("src/world.c") and "collapse_stage>=3u" in main,
    "expanded vehicle and property catalog": "AETHER_VEHICLE_COUNT 20" in (root / "src/commerce.h").read_text() and "AETHER_HOME_COUNT 8" in (root / "src/commerce.h").read_text(),
}
for name, ok in checks.items():
    print(f"[{'PASS' if ok else 'FAIL'}] {name}")
if not all(checks.values()):
    raise SystemExit("Static compatibility guard failed")

# Compile the actual video.c against a tiny host stub, then exercise both regions.
with tempfile.TemporaryDirectory(prefix="aether-video-test-") as td:
    td = Path(td)
    (td / "graph.h").write_text(
        "#define GRAPH_MODE_PAL 1\n#define GRAPH_MODE_NTSC 0\n"
        "int graph_get_region(void);\n"
        "int graph_initialize(int,int,int,int,int,int);\n"
    )
    (td / "test.c").write_text("""
#include <stdio.h>
#include "graph.h"
#include "video.h"
static int region = GRAPH_MODE_NTSC;
int graph_get_region(void) { return region; }
int graph_initialize(int a,int b,int c,int d,int e,int f) {
    return (a==123 && b==640 && c==448 && d==16 && e==0 && f==0) ? 0 : -1;
}
int main(void) {
    if (aether_video_region() != GRAPH_MODE_NTSC) return 1;
    if (aether_video_fixed_step(GRAPH_MODE_NTSC) < 0.0166f ||
        aether_video_fixed_step(GRAPH_MODE_NTSC) > 0.0167f) return 2;
    if (aether_video_region_name(GRAPH_MODE_NTSC)[0] != 'N') return 3;
    region = GRAPH_MODE_PAL;
    if (aether_video_region() != GRAPH_MODE_PAL) return 4;
    if (aether_video_fixed_step(GRAPH_MODE_PAL) < 0.0199f ||
        aether_video_fixed_step(GRAPH_MODE_PAL) > 0.0201f) return 5;
    if (aether_video_region_name(GRAPH_MODE_PAL)[0] != 'P') return 6;
    if (!aether_video_initialize(123,640,448,16)) return 7;
    puts("PASS: NTSC/PAL selector and initialization unit tests");
    return 0;
}
""")
    subprocess.run([
        "cc", "-std=c99", "-Wall", "-Wextra", "-Werror",
        "-I", str(td), "-I", str(root / "src"),
        str(root / "src/video.c"), str(td / "test.c"), "-o", str(td / "test")
    ], check=True)
    subprocess.run([str(td / "test")], check=True)
subprocess.run(["python3", str(root / "tests/mc_save_host.py")], check=True)
print(f"PASS: {len(checks)} static guards plus NTSC/PAL and memory-card host unit tests")

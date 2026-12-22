#!/usr/bin/env python3
"""Static compatibility guards; these are not substitutes for console tests."""
from pathlib import Path
import re
root = Path(__file__).resolve().parents[1]
def read(path):
    return (root / path).read_text(encoding="utf-8")
video = read("src/video.c")
video_h = read("src/video.h")
main = read("src/main.c")
pad = read("src/input.c")
make = read("Makefile")
checks = {
    "ROM-region detection uses PS2SDK": "graph_get_region()" in video,
    "safe SDK video initialization": "graph_initialize(" in video,
    "PAL fixed-step cadence": "1.0f / 50.0f" in video,
    "NTSC fixed-step cadence": "1.0f / 60.0f" in video,
    "main uses centralized video profile": "aether_video_initialize(" in main and "aether_video_fixed_step(" in main,
    "standard pad driver modules": 'rom0:SIO2MAN' in pad and 'rom0:PADMAN' in pad,
    "pad state is checked before reading": "padGetState(" in pad and "padRead(" in pad,
    "no hard-coded SCPH model gate in runtime source": not re.search(r"SCPH[-_ ]?\\d{4,5}", "".join(p.read_text(errors="ignore") for p in (root / "src").glob("*.[ch]")), re.I),
    "PS2SDK libraries linked": all(x in make for x in ("-lgraph", "-lpad", "-lkernel", "-ldma")),
    "video module is built": "src/video.o" in make and "src/video.c" in make,
}
failed = [name for name, ok in checks.items() if not ok]
for name, ok in checks.items():
    print(f"[{'PASS' if ok else 'FAIL'}] {name}")
if failed:
    raise SystemExit("Compatibility smoke checks failed: " + "; ".join(failed))
print(f"PASS: {len(checks)} static compatibility guards")

#!/usr/bin/env python3
"""Run the complete host gameplay regression suite with UndefinedBehaviorSanitizer."""
from pathlib import Path
import os
import shlex
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
REAL_CC = shutil.which("cc")
if not REAL_CC:
    raise SystemExit("C compiler 'cc' is required for the UBSan gameplay suite")

with tempfile.TemporaryDirectory(prefix="aether-ubsan-") as temp_dir:
    temp = Path(temp_dir)
    wrapper = temp / "cc"
    wrapper.write_text(
        "#!/bin/sh\nexec "
        + shlex.quote(REAL_CC)
        + " -fsanitize=undefined -fno-sanitize-recover=all "
          "-fno-omit-frame-pointer \"$@\"\n",
        encoding="utf-8",
    )
    wrapper.chmod(0o755)
    env = os.environ.copy()
    env["PATH"] = str(temp) + os.pathsep + env.get("PATH", "")
    env["UBSAN_OPTIONS"] = "halt_on_error=1:print_stacktrace=1"
    subprocess.run(
        [sys.executable, str(ROOT / "tests" / "gameplay_logic.py")],
        cwd=ROOT,
        env=env,
        check=True,
    )

print("PASS: full host gameplay regression suite under UndefinedBehaviorSanitizer")

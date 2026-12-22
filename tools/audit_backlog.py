#!/usr/bin/env python3
"""Validate the AETHER engineering backlog's IDs, declared total, and status labels.

This checks the integrity of the register only. It does not prove that a task's
implementation or acceptance criteria have been completed.
"""
from collections import Counter
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
BACKLOG = ROOT / "docs" / "MASTER_WORK_BACKLOG_1000.md"
text = BACKLOG.read_text(encoding="utf-8")

header = re.search(r">\s*\*\*Currently registered:\s*([\d,]+)\s+detailed engineering work items\.?\*\*", text)
target = re.search(r">\s*\*\*Target:\s*([\d,]+)\s+engineering work items\.?\*\*", text)
if not header or not target:
    raise SystemExit("ERROR: registered total or engineering target not found")
declared_total = int(header.group(1).replace(",", ""))
target_total = int(target.group(1).replace(",", ""))

pattern = re.compile(
    r"^\s*-\s+\[[ xX]\]\s+\*\*AET-(\d{4})\*\*.*?"
    r"\*\*Status:\*\*\s*(TODO|IN PROGRESS|BLOCKED|DONE)\b",
    re.MULTILINE,
)
entries = [(int(match.group(1)), match.group(2)) for match in pattern.finditer(text)]
ids = [item_id for item_id, _ in entries]
counts = Counter(status for _, status in entries)

errors = []
if len(ids) != declared_total:
    errors.append(f"declared total {declared_total} != parsed entries {len(ids)}")
if target_total < declared_total:
    errors.append(f"target total {target_total} is below registered entries {declared_total}")
if len(ids) != len(set(ids)):
    errors.append("duplicate AET IDs found")
if ids:
    expected = list(range(min(ids), max(ids) + 1))
    if sorted(ids) != expected:
        errors.append("AET IDs are not a contiguous sequence")
    if min(ids) != 1:
        errors.append(f"first AET ID is {min(ids)}, expected 1")
else:
    errors.append("no AET entries found")

print(f"Backlog register: {len(ids)} detailed entries (declared {declared_total})")
print(f"Long-term engineering target: {target_total} (remaining to define: {max(0, target_total - len(ids))})")
print("Status labels: " + ", ".join(
    f"{status}={counts.get(status, 0)}"
    for status in ("TODO", "IN PROGRESS", "BLOCKED", "DONE")
))
print("NOTE: status labels are bookkeeping, not implementation proof.")

if errors:
    for error in errors:
        print(f"ERROR: {error}", file=sys.stderr)
    raise SystemExit(1)
print("Backlog integrity: PASS")

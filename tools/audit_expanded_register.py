#!/usr/bin/env python3
"""Audit every generated AETHER work-register record and its decomposition."""
import gzip, json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build" / "work-register"
mp = OUT / "REGISTER_MANIFEST.json"
if not mp.is_file():
    raise SystemExit("ERROR: missing generated manifest; run tools/generate_work_register.py")
manifest = json.loads(mp.read_text(encoding="utf-8"))
errors, ids, keys = [], set(), set()
total = 0
for shard in manifest.get("shards", []):
    path = OUT / shard["file"]
    if not path.is_file():
        errors.append("missing shard: " + path.name)
        continue
    count = 0
    with gzip.open(path, "rt", encoding="utf-8") as stream:
        for n, line in enumerate(stream, 1):
            try:
                item = json.loads(line)
            except Exception as exc:
                errors.append(f"{path.name}:{n}: invalid JSON: {exc}")
                continue
            required = ("id","workstream","focus_area","engineering_layer","deliverable","phase","scenario","title","acceptance","acceptance_metric","verification","status","evidence")
            if any(k not in item for k in required):
                errors.append(f"{path.name}:{n}: required field missing")
                continue
            if item["id"] in ids:
                errors.append("duplicate ID: " + item["id"])
            ids.add(item["id"])
            key = tuple(item[k] for k in ("workstream","focus_area","engineering_layer","deliverable","phase","scenario"))
            if key in keys:
                errors.append("duplicate decomposition key: " + repr(key))
            keys.add(key)
            if item["status"] != "TODO" or item["evidence"] is not None:
                errors.append("new item not initialized TODO: " + item["id"])
            if not all(isinstance(item[k], str) and item[k].strip() for k in ("title","acceptance","verification")):
                errors.append("empty task definition: " + item["id"])
            if not isinstance(item["acceptance_metric"], dict) or not item["acceptance_metric"]:
                errors.append("missing measurable acceptance metric: " + item["id"])
            if not item["id"].startswith("AETX-"):
                errors.append("invalid generated ID: " + item["id"])
            count += 1
    if count != shard["items"]:
        errors.append(f"{path.name}: manifest {shard['items']} != actual {count}")
    total += count
if total != 226875: errors.append(f"generated total {total} != 226875")
if len(ids) != 226875: errors.append(f"unique IDs {len(ids)} != 226875")
if len(keys) != 226875: errors.append(f"unique task keys {len(keys)} != 226875")
if manifest.get("total_registered") != 228125: errors.append("manifest total_registered != 228125")
if manifest.get("legacy_detailed_items") != 1250: errors.append("manifest legacy count != 1250")
if errors:
    for error in errors[:100]: print("ERROR:", error, file=sys.stderr)
    raise SystemExit(f"Expanded register audit FAILED: {len(errors)} error(s)")
print(f"Expanded register audit: PASS ({total:,} unique generated tasks)")
print("Legacy entries: 1,250; total registered engineering items: 228,125")

# AETHER Prototype 1 — 228,125 Engineering Work Register

The 1,250 legacy entries are retained. The generated expansion contains 226,875 additional distinct engineering tasks, for exactly 228,125 registered items.

## Exact decomposition

Each of the 25 workstreams receives:
- 5 named focus areas;
- 3 engineering layers: data contract, public API, runtime behavior;
- 5 deliverable classes: specification, implementation, automated test, integration fixture, measurement record;
- 11 lifecycle phases: requirements, architecture, implementation, integration, positive test, negative test, boundary test, performance test, resource test, compatibility test, documentation;
- 11 verification scenarios: nominal, minimum, maximum, zero, invalid enum, missing input, corrupt state, repeat/reset, resource pressure, interruption/recovery, regression.

Each workstream therefore expands to 5 × 3 × 5 × 11 × 11 = 9,075 distinct tasks. Across 25 workstreams: 226,875 generated tasks. Together with the existing 1,250 entries: 228,125.

## Task identity and measurability

Every generated record has its own AETX ID and unique six-part decomposition key: workstream, focus area, engineering layer, deliverable, lifecycle phase, and verification scenario. Every record includes a title, acceptance rule, numeric acceptance metric, verification method, status, and evidence field. Scenario metrics include minimum/maximum boundary cases, zero partial mutations, 100% enum coverage, at least three corruption fixtures, 100 reset cycles with zero leaks, at least 100 performance samples with zero budget overruns, 100% operation-boundary fault injection, and 100% relevant regression-test pass rate.

Performance tasks require at least 100 measured samples and a p95 budget comparison. Resource tasks require measured peak usage against a declared cap. Compatibility tasks require host regression and PS2 cross-compile evidence.

## Honest status policy

All generated items start as TODO. Registration does not implement a task or prove it passed. DONE requires integration, passing acceptance checks, and reproducible evidence. Physical PS2 tasks remain blocked until real-console evidence exists.

## Regenerate and audit

    python3 tools/generate_work_register.py
    python3 tools/audit_expanded_register.py

CI publishes the complete compressed JSONL register, manifest, and summary as the aether-228125-engineering-register artifact. The 1,250-entry Markdown backlog remains the legacy human-readable index.

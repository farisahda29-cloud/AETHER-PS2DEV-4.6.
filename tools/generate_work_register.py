#!/usr/bin/env python3
"""Deterministically expand the AETHER engineering register into auditable atomic work items."""
import gzip, json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build" / "work-register"
LEGACY_COUNT = 1250
DOMAINS = [
("BOOT_PLATFORM", ["EE startup and kernel handoff","IOP module startup and RPC","controller and peripheral initialization","video mode and display bootstrap","reset shutdown and fatal recovery"]),
("RENDERER", ["GS command submission and synchronization","geometry transform clipping and projection","materials textures and palette handling","visibility lighting and effects","frame pacing and render-state ownership"]),
("WORLD_STREAMING", ["region selection and transition triggers","zone package loading and validation","asset residency eviction and reuse","portal boundary and traversal state","streaming fallback and recovery"]),
("CITY_ENVIRONMENT", ["road blocks intersections and sidewalks","building shells interiors and landmarks","terrain coastlines and elevation","vegetation props and environmental detail","collision navigation and world bounds"]),
("PLAYER_XIAN", ["Xian movement locomotion and traversal","animation pose and transition graph","health stamina and damage response","camera targeting and player feedback","character equipment appearance and progression"]),
("COMBAT", ["melee hit detection and combo windows","ranged and area attack resolution","enemy targeting and threat selection","damage mitigation stagger and recovery","combat encounter pacing and rewards"]),
("BIOPOWER", ["biomass acquisition and consumption","ability unlock and upgrade rules","ability activation cooldown and cancellation","morph effects and transformation state","power balance limits and exploit prevention"]),
("ENEMY_AI", ["enemy perception and awareness","navigation pursuit and obstacle response","archetype behavior and decision state","group coordination and encounter roles","boss phases telegraphs and recovery"]),
("CIVILIAN_NPCS", ["civilian spawn density and lifecycle","daily schedules and destination selection","crowd navigation and avoidance","dialogue interaction and reaction state","rescue panic evacuation and safety"]),
("MISSIONS_STORY", ["campaign mission state and progression","objective triggers and completion rules","dialogue branching and character flags","cutscene sequencing and skip recovery","checkpoint fail retry and reward flow"]),
("VEHICLES", ["vehicle spawn ownership and persistence","handling steering acceleration and braking","collision suspension and damage","entry exit and passenger interaction","traffic behavior and vehicle recovery"]),
("DESTRUCTION", ["damage accumulation and material response","structural collapse stages and timing","debris generation lifetime and collision","vehicle damage propagation and repair","destruction persistence and performance caps"]),
("DYNAMIC_WEATHER", ["regional climate selection and transitions","rain snow wind and visibility simulation","surface wetness and environmental response","weather effects rendering and audio","weather save state and deterministic recovery"]),
("AUDIO", ["sound bank loading and validation","3D positioning attenuation and priority","music state transitions and mixing","voice dialogue subtitles and localization","voice allocation limits and recovery"]),
("UI_ACCESSIBILITY", ["HUD status and gameplay indicators","menus navigation and input focus","map inventory and mission screens","settings remapping and accessibility","feedback errors and pause overlays"]),
("SAVE_MEMORY_CARD", ["save schema version and migration","memory-card discovery and file selection","atomic write and interrupted-save recovery","corruption detection and safe defaults","slot UI backup and compatibility"]),
("LOCAL_COOP", ["second controller input and ownership","player-two simulation and combat parity","shared camera zoom and out-of-range indicator","shared-screen HUD and split-mode selection","join leave revive and session recovery"]),
("NETWORK_MULTIPLAYER", ["session discovery and connection lifecycle","authoritative state and replication","latency interpolation and reconciliation","disconnect reconnect and host migration","security validation and abuse limits"]),
("ECONOMY_INTERACTIONS", ["wallet bank and transaction accounting","shops pricing inventory and purchases","property ownership renovation and income","NPC service dialogue and interaction rules","transaction persistence rollback and audit"]),
("CONTENT_PROGRESSION", ["unlock requirements and progression flags","skills rewards and milestone grants","collectibles discovery and completion","difficulty pacing and adaptive challenge","new-game plus and endgame state"]),
("LOCALIZATION", ["language selection and fallback","string catalogs and encoding","font glyph coverage and layout","localized audio subtitles and timing","translation QA and overflow handling"]),
("PERFORMANCE_MEMORY", ["EE CPU frame-time and hot paths","VU1 GS throughput and synchronization","main RAM and scratchpad budgets","IOP memory audio and streaming pressure","profiling telemetry and regression thresholds"]),
("ASSET_PIPELINE", ["source asset validation and naming","model mesh rig and animation conversion","texture palette compression and packaging","audio conversion and bank generation","build manifests hashes and reproducibility"]),
("QA_COMPATIBILITY", ["unit integration and regression harness","NTSC PAL video and timing matrix","controller memory-card and peripheral matrix","emulator hardware discrepancy tracking","crash reproduction triage and release gates"]),
("RELEASE_DISTRIBUTION", ["version metadata and build provenance","ELF packaging and integrity checks","disc image layout and boot configuration","release notes licensing and attribution","installation smoke test and rollback package"]),
]
LAYERS = ["data_contract", "public_api", "runtime_behavior"]
DELIVERABLES = ["specification", "implementation", "automated_test", "integration_fixture", "measurement_record"]
PHASES = [
("requirements", "Write a verifiable requirement with preconditions, observable result, and numeric limit."),
("architecture", "Record the owning module, caller/callee edges, state ownership, and failure path."),
("implementation", "Implement this slice; compile the affected target and record changed symbols."),
("integration", "Connect the slice to its real caller; prove the call path with an integration assertion."),
("positive_test", "Add and pass one deterministic normal-path test for the named scenario."),
("negative_test", "Add and pass one rejection/recovery test for the named invalid or failure scenario."),
("boundary_test", "Exercise the exact lower and upper boundary and assert no out-of-range state."),
("performance_test", "Record at least 100 measured samples and compare p95 against the declared budget."),
("resource_test", "Measure peak memory/object use under this scenario and assert it stays within the declared cap."),
("compatibility_test", "Run applicable host regression and PS2 cross-compile checks; record both outcomes."),
("documentation", "Publish usage, limits, failure behavior, test command, and evidence reference."),
]
SCENARIOS = [
("nominal", "valid representative input produces the documented result"),
("minimum", "minimum supported value is accepted without underflow"),
("maximum", "maximum supported value is accepted without overflow"),
("zero", "zero or empty input follows the documented safe behavior"),
("invalid_enum", "unknown enum or identifier is rejected or mapped to the documented fallback"),
("missing_input", "null, absent, or truncated input is rejected without partial mutation"),
("corrupt_state", "corrupt persisted or runtime state is detected and safely recovered"),
("repeat_reset", "100 repeated init-update-reset cycles produce no state leak"),
("resource_pressure", "configured worst-case load remains within explicit CPU and memory caps"),
("interruption", "interruption at each exposed operation boundary leaves recoverable state"),
("regression", "existing behavior remains unchanged outside the declared feature delta"),
]
SCENARIO_ACCEPTANCE = {
    "nominal": ("At least 1 deterministic assertion passes; observed state equals the documented expected state.", {"assertions_min": 1, "unexpected_failures_max": 0}),
    "minimum": ("The exact minimum supported input is tested and accepted; underflow count is 0.", {"minimum_boundary_cases_min": 1, "underflows_max": 0}),
    "maximum": ("The exact maximum supported input is tested and accepted; overflow count is 0.", {"maximum_boundary_cases_min": 1, "overflows_max": 0}),
    "zero": ("At least 1 zero/empty-input test passes and verifies the documented fallback with no invalid mutation.", {"zero_input_cases_min": 1, "invalid_mutations_max": 0}),
    "invalid_enum": ("Every declared enum value plus at least 1 unknown value is tested; unknown values are rejected or mapped to the documented fallback.", {"declared_enum_values_covered_percent": 100, "unknown_values_tested_min": 1}),
    "missing_input": ("Null, absent, and truncated-input cases are tested; rejected operations leave output/state byte-for-byte unchanged.", {"missing_input_cases_min": 3, "partial_mutations_max": 0}),
    "corrupt_state": ("At least 3 corruption fixtures are detected; recovery stays within valid state bounds.", {"corruption_fixtures_min": 3, "out_of_bounds_recoveries_max": 0}),
    "repeat_reset": ("100 init-update-reset cycles complete with no retained allocations, stale handles, or state drift.", {"cycles": 100, "leaked_allocations_max": 0, "state_drift_max": 0}),
    "resource_pressure": ("At least 100 samples are collected; p95 frame/operation time and peak memory remain within the subsystem budgets.", {"samples_min": 100, "p95_budget_overruns_max": 0, "memory_budget_overruns_max": 0}),
    "interruption": ("Fault injection is performed at every exposed operation boundary; each run recovers or returns the documented safe error without corruption.", {"operation_boundaries_injected_percent": 100, "corrupted_recoveries_max": 0}),
    "regression": ("The complete relevant regression suite passes with zero new failures compared with the recorded baseline.", {"relevant_regression_tests_pass_percent": 100, "new_failures_max": 0}),
}

def build():
    OUT.mkdir(parents=True, exist_ok=True)
    manifest = {
        "register": "AETHER Prototype 1 engineering work register",
        "total_registered": 228125,
        "legacy_detailed_items": LEGACY_COUNT,
        "generated_detailed_items": 226875,
        "formula": "25 workstreams * 5 focus areas * 3 engineering layers * 5 deliverables * 11 lifecycle phases * 11 scenarios",
        "dimensions": {
            "workstreams": len(DOMAINS), "focus_areas_per_workstream": 5,
            "engineering_layers": LAYERS, "deliverable_classes": DELIVERABLES,
            "lifecycle_phases": [x[0] for x in PHASES],
            "verification_scenarios": [x[0] for x in SCENARIOS],
        },
        "status_policy": "All generated items start TODO; registration is not implementation evidence.",
        "id_range": ["AETX-001251", "AETX-228125"],
        "shards": [],
    }
    next_id = LEGACY_COUNT + 1
    total = 0
    for domain, areas in DOMAINS:
        shard_name = domain.lower() + ".jsonl.gz"
        with gzip.open(OUT / shard_name, "wt", encoding="utf-8", newline="\n", compresslevel=9) as stream:
            count = 0
            for area in areas:
                for layer in LAYERS:
                    for deliverable in DELIVERABLES:
                        target = f"{area} / {layer} / {deliverable}"
                        for phase, phase_rule in PHASES:
                            for scenario, scenario_rule in SCENARIOS:
                                item_id = f"AETX-{next_id:06d}"
                                scenario_acceptance, acceptance_metric = SCENARIO_ACCEPTANCE[scenario]
                                record = {
                                    "id": item_id, "workstream": domain, "focus_area": area,
                                    "engineering_layer": layer, "deliverable": deliverable,
                                    "phase": phase, "scenario": scenario,
                                    "title": f"{domain}: {target} — {phase} — {scenario}",
                                    "acceptance": f"{phase_rule} Scenario requirement: {scenario_rule}. Measurable pass condition: {scenario_acceptance}",
                                    "acceptance_metric": acceptance_metric,
                                    "verification": f"Run the subsystem-specific {phase}/{scenario} check; attach commit, exact command, raw result, and reproducible failure details if it fails.",
                                    "status": "TODO", "evidence": None,
                                }
                                stream.write(json.dumps(record, ensure_ascii=False, separators=(",", ":")) + "\n")
                                next_id += 1
                                count += 1
        total += count
        manifest["shards"].append({"workstream": domain, "file": shard_name, "items": count})
    if total != 226875 or next_id != 228126:
        raise SystemExit(f"Expansion count mismatch: {total}, next id {next_id}")
    manifest["generated_detailed_items"] = total
    (OUT / "REGISTER_MANIFEST.json").write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    lines = [
        "# AETHER 228,125-item engineering register", "",
        "- Legacy detailed entries retained: **1,250**",
        f"- Newly expanded atomic entries: **{total:,}**",
        f"- Total registered engineering items: **{1250 + total:,}**",
        "- Generated items are all **TODO**; no implementation or test completion is implied.", "",
        "Each record has a unique ID, workstream, focus area, engineering layer, deliverable, lifecycle phase, scenario, acceptance rule, verification method, and evidence field.", "",
        "## Per-workstream counts", "", "| Workstream | Generated items |", "|---|---:|",
    ]
    lines.extend(f"| {x['workstream']} | {x['items']:,} |" for x in manifest["shards"])
    lines += ["", "Regenerate with tools/generate_work_register.py and audit with tools/audit_expanded_register.py.", ""]
    (OUT / "REGISTER_SUMMARY.md").write_text("\n".join(lines), encoding="utf-8")

if __name__ == "__main__":
    build()

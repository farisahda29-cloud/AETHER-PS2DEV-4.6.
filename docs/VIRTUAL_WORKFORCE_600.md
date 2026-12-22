# AETHER — 600-Worker Virtual Studio Roster

## Workforce model

AETHER now has a **600-slot virtual workforce plan**: 12 departments × 50 role slots each. The roster is machine-readable at `data/virtual_workforce_600.json`.

These are structured role slots for planning and workload allocation. They are **not 600 real employees, 600 autonomous agents, or 600 simultaneous executions**. Actual work still depends on available tools, compute, repository access, and verification.

## Department allocation

| Department | Role slots |
|---|---:|
| Studio Production | 50 |
| Game Design & Narrative | 50 |
| Engine & Platform | 50 |
| Rendering & World | 50 |
| Character & Animation | 50 |
| Gameplay & Combat | 50 |
| AI & Simulation | 50 |
| Audio & UI | 50 |
| Multiplayer & Co-op | 50 |
| Tools & Build Engineering | 50 |
| QA & Compatibility | 50 |
| Release & Documentation | 50 |
| **Total** | **600** |

## Assignment and accountability rules

- Each slot has a stable ID from `AETH-W001` to `AETH-W600`.
- Each slot has a department, role specialization, seniority band, assignment domain, lifecycle focus, responsibilities, and sprint capacity estimate.
- Every engineering task has exactly one accountable owner; collaborators may assist, but ownership is not duplicated.
- Critical changes require a reviewer distinct from the implementer. A role slot cannot approve its own work.
- Slots begin as `UNASSIGNED`; assigning a slot does not mean work has started.
- Tasks only become VERIFIED after implementation and acceptance evidence satisfy the studio Definition of Done.
- Work requiring PS2 hardware or PCSX2 remains unverified until runtime evidence is recorded.

## Seniority distribution per department

| Band | Slots per department | Total |
|---|---:|---:|
| Lead | 5 | 60 |
| Senior | 10 | 120 |
| Engineer | 20 | 240 |
| Associate | 15 | 180 |
| **Total** | **50** | **600** |

## Work allocation model

The 600 slots are distributed across specification, implementation, integration, verification, and optimization, with additional assignment domains spanning runtime systems, content systems, data contracts, tooling, and quality evidence.

Do not interpret estimated capacity points as real throughput until calibrated against completed, reviewed work. Report registered tasks, assigned tasks, in-progress tasks, blocked tasks, and verified tasks separately.

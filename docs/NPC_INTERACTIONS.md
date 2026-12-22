# AETHER NPC Interaction Layer

Eight named adult NPCs are placed in the city block and rendered as lightweight GS silhouettes. Xian can approach within three world units and use contextual controls:

- CROSS: kind dialogue (+ affinity)
- L1: flirt (requires acquaintance)
- R1: apologize
- L2: insult (reduces affinity and public reputation)
- TRIANGLE: date (150 AC; great-date affinity result)
- CIRCLE: toggle consent (only after reaching dating stage)

Successful changes are written through the memory-card save path. Relationship data and NPC interaction logic are covered by host regression tests. Intimacy remains consent-gated and fade-to-black only; no explicit sexual content is rendered. NPCs use lightweight silhouettes and bounded four-waypoint patrols. A prototype 300-second day cycle shifts each NPC between authored home, work, and social patrol centers. This is a lightweight schedule simulation, not full pathfinding, collision avoidance, voiced dialogue, branching quests, or finished character meshes.

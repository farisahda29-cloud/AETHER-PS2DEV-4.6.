# AETHER 4.6 — Realistic Character Art Direction

## Visual target
AETHER targets a grounded, semi-realistic human presentation within PlayStation 2 limits. The goal is believable proportions, readable facial planes, natural pose silhouettes, restrained skin and cloth shading, and consistent animation—not modern photorealism.

## PS2 implementation priorities
1. Keep character geometry and draw calls bounded.
2. Use low-poly anatomical meshes with silhouette-first modeling.
3. Use small paletted or 16-bit textures for skin, hair, and clothing where memory permits.
4. Use baked lighting, vertex colors, and simple material bands rather than expensive real-time shaders.
5. Use a compact facial texture atlas for eyes, brows, nose shadow, and mouth when the asset pipeline is ready.
6. LOD distant NPCs and reduce animation/texture detail outside the near field.
7. Keep Xian, player-two, and NPC rigs compatible with a shared animation skeleton.

## Current implementation status
The current Xian renderer is a screen-space triangle/segment prototype. This change adds low-cost eye, brow, nose, mouth, cheek, ear, clothing seam, and highlight detail. It improves readability but does not create a full 3D human mesh or photoreal textures.

## Required future art pipeline
- Original character base mesh and UV layout.
- Skin/hair/clothing texture atlases with memory budgets.
- Rig and animation clips for locomotion, parkour, combat, swinging, damage, and idle.
- NPC variation using shared rigs and palette/texture variants.
- Capture comparisons at native PS2 resolution on emulator and physical hardware.
- Keep the visual target honest: no photorealism claim until real assets and in-game captures support it.

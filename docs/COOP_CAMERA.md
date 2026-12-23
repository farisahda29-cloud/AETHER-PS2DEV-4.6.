# AETHER Co-op Camera Policy

## Player-facing modes

- **AUTO**: use one shared camera while the players are within the framing threshold; switch to vertical split at 18 world units and merge at 13 units (hysteresis).
- **SHARED**: never split, regardless of player separation. The current local co-op session locks this policy, follows the midpoint, clamps zoom to its safe limit, and sets an out-of-range warning when the players cannot both be framed. The warning is suppressed in AUTO after it switches to split and in forced SPLIT mode.
- **SPLIT**: force the vertical split layout. The policy module supports this mode; a complete production split-screen renderer and independent HUD/viewport path remain future work.

## Implemented

- `src/coop_camera.c` implements mode validation, state normalization, bounded coordinate handling, AUTO hysteresis, and forced SHARED/SPLIT behavior.
- `src/coop_session.c` simulates Player 2 movement and combat, shares the enemy roster and campaign kill count, updates the shared camera, and reports out-of-range separation.
- The active local co-op session deliberately initializes and maintains **SHARED** mode. It does not automatically split when the players separate.
- Host regression coverage exercises mode selection, split/merge thresholds, non-finite coordinates, distant-player warning, bounded zoom, and policy preservation through session updates.

## Remaining work and validation

- Player 2 still uses a placeholder silhouette rather than a final character model and animation set.
- Dedicated co-op enemy aggro, revive, partner-specific mission logic, and co-op boss phases are incomplete.
- AUTO and SPLIT are policy/layout modes; their full production viewport rendering and independent HUD composition are not complete.
- No physical two-controller PS2 soak test or PCSX2 co-op runtime validation is recorded. The host tests establish deterministic logic behavior only; they do not establish final camera composition, performance, or hardware stability.

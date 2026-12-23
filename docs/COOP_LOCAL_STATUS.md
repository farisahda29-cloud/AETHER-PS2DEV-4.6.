# Local co-op implementation status

## Current PS2 local session

- Port 0 remains the solo / Player 1 controller.
- Port 1 is optional; a disconnected second pad does not disable solo play.
- When a stable second pad is present, Player 2 is enabled automatically.
- Player 2 has independent movement, sprint, basic melee, biomass area attack, absorb, and Apex toggle.
- Both players damage the shared enemy roster and contribute to the shared campaign kill count.
- Player 2 enters a three-second downed state at zero health, cannot move or attack while downed, then respawns beside Player 1 with full health and 50 biomass. Host regression covers damage, action lockout, timer completion, and reset state.
- Player 2 uses a separately simulated player state and a second animated character silhouette.
- The camera is hard-locked to SHARED mode while local co-op is active. It follows the midpoint and increases camera distance only up to a fixed safe zoom limit.
- If players move beyond the framing threshold, the view remains shared and displays an out-of-range warning. It never changes to split screen.

## Controls for Player 2

| Input | Action |
|---|---|
| D-pad | Move |
| R1 | Sprint |
| Cross | Melee |
| Triangle | Biomass area attack |
| Circle | Absorb a weakened nearby enemy |
| L1 | Toggle Apex form |

## Not yet complete

- Player 2 currently reuses Xian's silhouette as a placeholder operative model.
- Enemies still primarily target Player 1; teammate revive, partner-specific missions, and co-op boss phases remain to be implemented.
- The current renderer is a shared-screen prototype, not a final split-screen renderer. AUTO and SPLIT are policy modes only.
- No physical two-controller console soak test has been performed.

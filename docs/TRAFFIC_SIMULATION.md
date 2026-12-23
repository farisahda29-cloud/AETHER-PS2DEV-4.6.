# Ambient traffic prototype

## Implemented scope

- Six fixed-capacity traffic slots; no heap allocation in the update path.
- Two parallel lanes with one direction per lane, preventing opposing traffic from sharing a lane.
- Deterministic movement using a snapshot of all vehicle positions per update.
- A 0.25-second maximum simulation step and an 84-unit wraparound road segment.
- Same-lane following checks resolve from a shared position snapshot and clamp follower movement so the 5-unit minimum gap is preserved even when a faster car approaches a stopped leader.
- Player-to-traffic collision query uses bounded axis-aligned extents and rejects invalid inputs.
- Main-loop integration draws traffic through the existing city projection and viewport visibility check.

## Verification

Host regression covers deterministic duplicate simulations, lane direction consistency, 1,000 bounded updates, wraparound coordinate bounds, invalid delta times, invalid vehicle speeds, and player collision input boundaries. CI additionally runs UBSan and the PS2 cross-compiler/ELF verification.

## Explicit limitations

This is an ambient traffic prototype, not a complete traffic system. It does not yet implement junction routing, traffic lights, lane changes, pedestrian interactions, road graph navigation, police/emergency response, or a production vehicle physics/collision solver. The six cars are local prototype entities and do not establish full-city traffic density or performance.

- Regression includes a fast-follower/stopped-leader case that verifies the post-update gap remains at least five units.


## Staggered visual-effect updates

- The 32-slot pool accumulates bounded elapsed time for active effects and processes 16 slots per frame, alternating halves of the pool.
- Each effect receives its complete accumulated simulation delta when serviced; no elapsed time is intentionally discarded during normal operation.
- Visual physics work is therefore spread across two frames. Rendering remains available every frame, so effects in the other half retain their last simulated pose for one additional frame.
- Host regression verifies accumulated delta-time accounting and alternating service. Hardware frame-time improvement still requires PCSX2 and physical-console measurement.


## Effect validation cadence

Invalid active effect records are checked when their half of the fixed pool is serviced. With alternating halves, malformed entries are deactivated no later than the next service of their slot (within two update calls). The host regression explicitly checks this bounded cleanup window.


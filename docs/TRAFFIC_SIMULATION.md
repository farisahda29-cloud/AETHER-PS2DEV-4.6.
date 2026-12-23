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

- Regression constructs a stopped leader and a 12-unit/s follower from an 8-unit starting gap, then verifies the post-update gap is exactly five units (within float tolerance) in both travel directions.

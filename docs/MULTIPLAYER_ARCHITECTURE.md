# AETHER Multiplayer Architecture Plan

## Product rule
Single-player is the primary and complete experience. A player can finish the full campaign offline, with no account, network connection, subscription, or second controller. Multiplayer is an optional extension and must not gate story content.

## Modes
### Solo Campaign
- Full 50-mission story blueprint and open-world progression.
- Full progression and ownership systems.
- Offline by default.

### Co-op
- First target: two players.
- **Full-campaign co-op target:** every main story mission should support either solo play or two-player co-op, including objectives, boss encounters, escort/rescue sequences, and finale missions. Free-roam exploration and side activities can also be shared. A mission must remain completable solo.
- Host-authoritative campaign state; guests receive session-scoped rewards and do not overwrite their own story progress.
- Revive/assist mechanics and role synergies can be added after the core session protocol is stable.

### PvP
- Opt-in arenas and challenge playlists, separate from the solo campaign.
- Ability loadouts use normalized cooldown/damage rules to avoid progression-based unfairness.
- No forced PvP, no invasions in solo mode, and no loss of campaign property or story progress from PvP.

### Social/free roam
- Private invite sessions, vehicle races, traversal time trials, and cooperative world events.
- Public matchmaking is a later service feature, not required for the first multiplayer prototype.

## PS2 implementation stages
1. Preserve the existing single-player executable and test suite as the baseline.
2. Add second-controller detection and two-player gameplay state. Test two-controller local co-op first.
3. Profile split-screen separately: reduce draw distance, active enemies, effects, and per-player scene complexity. If stable split-screen cannot meet the performance budget, use a shared-camera local co-op experiment rather than sacrificing the solo campaign.
4. Introduce a transport interface with offline/local and network implementations kept separate from gameplay rules.
5. Prototype two-console LAN sessions before considering internet matchmaking. Add packet sequence numbers, input/state snapshots, bounded message sizes, timeouts, and host-authoritative validation.
6. Add optional PvP arenas only after co-op synchronization and disconnect recovery are stable.
7. Validate each supported console/network-adapter combination physically.

## Hardware realities
- Two-player local mode needs two controllers; a multitap is only needed for more than two local players.
- PS2 Slim models generally include Ethernet; Fat models require a compatible network adapter. Third-party adapters and network configurations vary.
- Internet multiplayer requires more than the console code: a reachable service/server, session discovery, protocol/security design, and long-term hosting.
- Split-screen doubles some rendering work and is not guaranteed to sustain the solo frame-rate target. Multiplayer gets a separately profiled performance budget.
- The current PS2 prototype has one local player, one camera, and no network stack. None of the multiplayer modes described here should be advertised as playable yet.

## Mission co-op rules
- The host chooses a campaign mission; both players load into the same mission instance.
- Mission objectives, enemy waves, boss phases, and completion state are synchronized.
- Player 2 joins as an original companion operative, not as a second Xian. Story scenes preserve Xian as the protagonist while giving the partner meaningful combat/support actions.
- Scale enemy health/count and encounter pressure for two players without making solo missions artificially harder.
- If one player is downed, the other can revive them within a limited window; if both are downed, restart from the mission checkpoint.
- Both players receive fair mission rewards, but campaign ownership/save data is tracked per profile. The host's save must not overwrite the guest's progress.
- Disconnects should not corrupt mission progress; host can continue solo or pause at a safe checkpoint.

## First practical milestone
Build a two-controller local test: player 1 controls Xian, player 2 controls a second original bio-operative, both can move and fight a small encounter. Keep this in a separate test mode so the existing solo campaign remains unchanged. After that, decide from hardware measurements whether split-screen or shared-camera co-op is the viable PS2 mode.


## Dynamic co-op camera policy
The code-level camera policy lives in `src/coop_camera.c`. AUTO splits at 18 world units and merges at 13 to avoid rapid layout flicker. SHARED and SPLIT force their respective layouts. This policy is a tested decision module only; it is not wired to the renderer until the second player/controller and dual viewport pipeline exist.
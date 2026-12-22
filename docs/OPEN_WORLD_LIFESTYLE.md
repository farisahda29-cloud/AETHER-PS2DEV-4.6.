# AETHER — Open-World Lifestyle & Property Systems

## Clothing and wardrobe
Sixteen outfit entries span casual, tactical, streetwear, formal, and evolution-inspired styles. The first pass tracks ownership and equips a selected outfit; visual character-mesh swaps remain a separate rendering task.

## Cars, motorcycles, dealerships, and garage
The catalog contains 10 cars (compact, sedan, sport coupe, SUV, pickup, interceptor, hyper GT, rally wagon, muscle car, grand tourer) and 10 motorcycles (street, sport, cruiser, dirt, touring, pursuit, superbike, naked, scrambler, touring GT). Each definition has a price, speed multiplier, handling rating, vehicle type, and seat count. A starter compact is included.

Owned vehicles occupy garage slots. The starter studio expands the initial garage; purchased homes add further capacity. R3 enters/exits the selected owned vehicle near its parked location. D-pad steers, R1 accelerates, and vehicle type changes the handling profile. This first driving pass uses bounded arcade movement; collision, traffic, damage, passenger animations, and detailed vehicle meshes remain future work.

## Homes and safehouses
Eight properties range from a starter studio to a Sovereign Estate. A starter studio is available immediately. Owned properties can be selected from the market. R3 enters/exits at the city safehouse entrance; the interior is a walkable room prototype with wardrobe, garage, and recovery points represented in the environment. Full room-specific interactions, storage, mission planning, save/load, and unique interior layouts remain future work.

## Controls
- L3: open/close Aether City Market.
- D-pad left/right: change market category; up/down: choose item.
- Cross: buy/equip/select highlighted item.
- Circle: close market.
- R3 near owned vehicle: enter/exit vehicle.
- R3 near owned home: enter/exit home.
- R3 elsewhere: toggle glide.
- While driving: D-pad steers; R1 accelerates.
- Inside a home: D-pad explores the room.

## Economy
- Currency: Aether Credits (AC).
- Starting wallet: 8,000 AC.
- Combat reward: 120 AC per confirmed enemy defeat.
- Mission completion bonuses can be granted by the mission system.
- Prices are balance placeholders and will be tuned after playtesting.

## Implementation status
Catalog ownership, purchasing, garage capacity, vehicle selection, contextual enter/exit, bounded arcade driving, and a walkable interior prototype are implemented in the PS2 code. The renderer still uses simple vehicle silhouettes and a generic home room. Appearance, relationship, campaign, and economy data now use versioned memory-card saves with a v2-to-v3 migration path. Hardware playtesting remains outstanding.


## Expanded prototype city
The map now contains 24 static building masses across an 84-by-84-unit traversable boundary. Five mission-linked geographic bands distribute the 50 campaign destinations, and enemy waves respawn around the active player position. This is a larger connected prototype map, not yet a finished streaming open world: building collision, traffic, sector streaming, and full pedestrian navigation remain unfinished.

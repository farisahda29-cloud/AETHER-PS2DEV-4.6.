# AETHER — Open-World Lifestyle & Property Systems

## Distinctive feature
AETHER combines high-speed biological traversal and combat with an urban lifestyle economy. The protagonist can buy outfits, own and select vehicles, purchase homes, and expand personal garage capacity.

## Clothing shops and wardrobe
Ten initial outfit catalog entries: Street Casual (starter), Urban Tactical, Black Runner, Aegis Disguise, Meridian Coat, Crimson Apex, Night Hunter, Ironhaven Gear, Sovereign Form, and Formal Suit. Clothing is cosmetic in the first pass. A wardrobe/equip system selects owned outfits; clothing should not change combat stats unless a later balance pass explicitly defines it.

## Vehicle dealerships and garage
Six initial vehicles: Veyra Compact, Ironclad Sedan, Rift Sport, Street Fang Motorcycle, Aegis Interceptor, and Meridian Utility SUV. Vehicles have purchase prices, speed multipliers, and handling ratings. Players buy vehicles, select owned vehicles, and must have garage capacity. A starter parking slot is provided; purchased homes expand garage capacity.

## Homes and safehouses
Five initial properties: Eden Studio Apartment, Veyra City Apartment, Ironhaven Loft, Central Penthouse, and Hillside Safehouse. Properties have prices, garage capacity, and prestige values. Owned homes can be selected as the current home. Planned home functions: wardrobe, garage, save point, mission planning, and recovery.

## Economy
- Currency: **Aether Credits (AC)**, a fictional in-game currency.
- Starting wallet: 8,000 AC.
- Combat reward: 120 AC per confirmed enemy defeat.
- Mission completion bonuses can be granted by the mission system.
- Prices are balance placeholders and will be tuned after playtesting.

## PS2 implementation notes
The code now contains item catalogs, wallet/reward accounting, ownership masks, purchase checks, outfit equip selection, vehicle selection, home ownership/selection, and garage-capacity checks. A basic readable Aether City Market overlay is now wired to L3, the D-pad, Cross, and Circle. It lets players browse all three catalog categories and purchase/equip outfits, purchase/select vehicles, and purchase/select homes; the world simulation pauses while the menu is open. The full district-based in-world storefronts, vehicle models and driving physics, enter/exit animations, home interiors, save persistence, and rendered outfit swaps are not yet complete.
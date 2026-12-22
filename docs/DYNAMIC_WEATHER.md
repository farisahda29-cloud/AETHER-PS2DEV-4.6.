# Dynamic weather system
AETHER's weather simulation is deterministic, allocation-free, and designed around the PS2 CPU/memory budget.

## States and behavior
- Clear, cloudy, overcast, rain, storm, fog, and snow.
- Seeded pseudo-random transitions with weather durations between 90 and 300 simulated seconds.
- Tropical, temperate, alpine, and arctic climate zones. Snow is restricted to alpine/arctic climates; switching to a warm climate turns active snowfall into rain.
- Intensity, wind, temperature, and normalized snow-cover values are exposed to gameplay/rendering.
- Snow cover accumulates during snowfall and melts in warm climates or above freezing.

## Runtime safety
No heap allocation or external services. Invalid/negative/NaN delta time is ignored; excessively large delta time is ignored and normal frames are capped to 0.25 seconds.

## Integration status
The simulation module is integrated into the gameplay update loop. Campaign region changes now apply region climate presets: Veyra Central and Eden Quarter use tropical, Ironhaven and The Hollow Depths use temperate, and Meridian Complex uses alpine conditions so snowfall can occur in its elevated tower district. The main loop reapplies the climate only when the campaign region changes. Basic bounded screen-space rain, storm, snow, and fog overlays are integrated in the scene renderer. The overlay uses a fixed particle budget and no per-frame heap allocation. Still pending: cloud layers, wet-road/puddle response, lightning/audio, snow material blending, automatic province travel integration, and weather save persistence. Province climate presets are available as a separate API; the campaign currently uses the five fictional region presets. The current overlay is a prototype visual pass, not a complete weather renderer.

## Indonesia province presets
`aether_weather_climate_for_province` provides a conservative coarse preset for the 38-province metadata: the Papua highland belt (province IDs 32, 35, and 36) uses alpine conditions; other valid province IDs use tropical conditions; invalid IDs fall back to temperate. This is a gameplay climate preset, not a detailed meteorological model. Call `aether_weather_apply_province` when the active province changes. Province streaming and automatic travel transitions are still separate work.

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
The simulation module is integrated into the gameplay update loop. Basic bounded screen-space rain, storm, snow, and fog overlays are integrated in the scene renderer. The overlay uses a fixed particle budget and no per-frame heap allocation. Still pending: cloud layers, wet-road/puddle response, lightning/audio, snow material blending, province/district climate assignment, and weather save persistence. The current overlay is a prototype visual pass, not a complete weather renderer.

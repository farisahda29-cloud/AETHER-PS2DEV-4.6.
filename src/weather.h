#ifndef AETHER_WEATHER_H
#define AETHER_WEATHER_H
#include <tamtypes.h>
typedef enum { AETHER_WEATHER_CLEAR=0, AETHER_WEATHER_CLOUDY, AETHER_WEATHER_OVERCAST, AETHER_WEATHER_RAIN, AETHER_WEATHER_STORM, AETHER_WEATHER_FOG, AETHER_WEATHER_SNOW, AETHER_WEATHER_COUNT } AetherWeatherType;
typedef enum { AETHER_CLIMATE_TROPICAL=0, AETHER_CLIMATE_TEMPERATE, AETHER_CLIMATE_ALPINE, AETHER_CLIMATE_ARCTIC } AetherClimate;
typedef struct {
 AetherWeatherType type; AetherClimate climate;
 float intensity, wind, temperature_c, snow_cover, transition_seconds, remaining_seconds;
 u32 random_state;
} AetherWeather;
void aether_weather_init(AetherWeather *weather,u32 seed,AetherClimate climate);
void aether_weather_set_climate(AetherWeather *weather,AetherClimate climate);
void aether_weather_force(AetherWeather *weather,AetherWeatherType type);
void aether_weather_update(AetherWeather *weather,float delta_time);
int aether_weather_is_precipitating(const AetherWeather *weather);
/* Coarse province climate preset; Papua highland provinces use alpine weather. */
AetherClimate aether_weather_climate_for_province(u8 province_id);
/* Campaign-region climate: Meridian's elevated signal towers support snowfall. */
AetherClimate aether_weather_climate_for_region(u8 region_id);
void aether_weather_apply_region(AetherWeather *weather,u8 region_id);
void aether_weather_apply_province(AetherWeather *weather,u8 province_id);
#endif

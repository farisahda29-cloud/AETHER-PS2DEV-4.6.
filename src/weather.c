#include "weather.h"
#include "indonesia.h"
#define MAX_DT 0.25f
static u32 next_random(AetherWeather *w){w->random_state=w->random_state*1664525u+1013904223u;return w->random_state;}
static float unit_random(AetherWeather *w){return (float)(next_random(w)>>8)/16777215.0f;}
static int cold(AetherClimate c){return c==AETHER_CLIMATE_ALPINE||c==AETHER_CLIMATE_ARCTIC;}
static void choose_weather(AetherWeather *w){
 float r=unit_random(w);
 if(cold(w->climate)&&r<0.16f)w->type=AETHER_WEATHER_SNOW;
 else if(r<0.34f)w->type=AETHER_WEATHER_RAIN;
 else if(r<0.43f)w->type=AETHER_WEATHER_STORM;
 else if(r<0.54f)w->type=AETHER_WEATHER_FOG;
 else if(r<0.72f)w->type=AETHER_WEATHER_OVERCAST;
 else if(r<0.88f)w->type=AETHER_WEATHER_CLOUDY;
 else w->type=AETHER_WEATHER_CLEAR;
 w->intensity=0.25f+unit_random(w)*0.75f; w->wind=0.1f+unit_random(w)*0.9f;
 w->remaining_seconds=90.0f+unit_random(w)*210.0f;
}
void aether_weather_init(AetherWeather *w,u32 seed,AetherClimate c){
 if(!w) return;
 w->type=AETHER_WEATHER_CLEAR;
 w->climate=(c>=AETHER_CLIMATE_TROPICAL&&c<=AETHER_CLIMATE_ARCTIC)?c:AETHER_CLIMATE_TEMPERATE;
 w->intensity=0.0f; w->wind=0.1f; w->temperature_c=w->climate==AETHER_CLIMATE_TROPICAL?28.0f:(w->climate==AETHER_CLIMATE_ARCTIC?-8.0f:(w->climate==AETHER_CLIMATE_ALPINE?2.0f:18.0f));
 w->snow_cover=0.0f; w->transition_seconds=0.0f; w->remaining_seconds=45.0f; w->random_state=seed?seed:0xA37E4u;
}
void aether_weather_set_climate(AetherWeather *w,AetherClimate c){
 if(!w||c<AETHER_CLIMATE_TROPICAL||c>AETHER_CLIMATE_ARCTIC) return;
 w->climate=c;
 if(!cold(c)&&w->type==AETHER_WEATHER_SNOW){w->type=AETHER_WEATHER_RAIN;w->transition_seconds=3.0f;}
}
void aether_weather_force(AetherWeather *w,AetherWeatherType t){
 if(!w||t<0||t>=AETHER_WEATHER_COUNT) return;
 if(t==AETHER_WEATHER_SNOW&&!cold(w->climate)) return;
 w->type=t;w->transition_seconds=3.0f;w->remaining_seconds=90.0f;
 w->intensity=t==AETHER_WEATHER_CLEAR?0.0f:0.8f;w->wind=t==AETHER_WEATHER_STORM?1.0f:0.35f;
}
void aether_weather_update(AetherWeather *w,float dt){
 float target,delta;if(!w||!(dt>0.0f)||dt>10.0f)return;if(dt>MAX_DT)dt=MAX_DT;
 if(w->remaining_seconds>0.0f){w->remaining_seconds-=dt;if(w->remaining_seconds<=0.0f)choose_weather(w);}
 if(w->transition_seconds>0.0f){w->transition_seconds-=dt;if(w->transition_seconds<0.0f)w->transition_seconds=0.0f;}
 target=w->climate==AETHER_CLIMATE_TROPICAL?28.0f:(w->climate==AETHER_CLIMATE_ARCTIC?-8.0f:(w->climate==AETHER_CLIMATE_ALPINE?1.0f:18.0f));
 if(w->type==AETHER_WEATHER_SNOW)target-=2.0f;
 w->temperature_c+=(target-w->temperature_c)*(0.08f*dt);
 if(w->type==AETHER_WEATHER_SNOW){delta=0.012f*w->intensity*dt;w->snow_cover+=delta;}
 else if(w->temperature_c>1.0f||!cold(w->climate))w->snow_cover-=(0.004f+0.006f*w->intensity)*dt;
 if(w->snow_cover<0.0f) w->snow_cover=0.0f;
 if(w->snow_cover>1.0f) w->snow_cover=1.0f;
 if(w->type==AETHER_WEATHER_CLEAR){w->intensity=0.0f;w->wind*=0.995f;}
}
int aether_weather_is_precipitating(const AetherWeather *w){return w&&(w->type==AETHER_WEATHER_RAIN||w->type==AETHER_WEATHER_STORM||w->type==AETHER_WEATHER_SNOW);}

AetherClimate aether_weather_climate_for_province(u8 province_id){
 if(province_id>=AETHER_ID_PROVINCE_COUNT)return AETHER_CLIMATE_TEMPERATE;
 /* The Papua highland belt includes elevated terrain suitable for alpine presets. */
 if(province_id==32u||province_id==35u||province_id==36u)return AETHER_CLIMATE_ALPINE;
 return AETHER_CLIMATE_TROPICAL;
}
void aether_weather_apply_province(AetherWeather *w,u8 province_id){
 if(!w||province_id==AETHER_ID_NO_PROVINCE)return;
 aether_weather_set_climate(w,aether_weather_climate_for_province(province_id));
}

AetherClimate aether_weather_climate_for_region(u8 region_id){
 /* Veyra/Eden are tropical urban districts; Ironhaven is temperate;
    Meridian's elevated towers are alpine; the Hollow remains temperate underground. */
 switch(region_id){
 case 0u: case 1u: return AETHER_CLIMATE_TROPICAL;
 case 2u: return AETHER_CLIMATE_TEMPERATE;
 case 3u: return AETHER_CLIMATE_ALPINE;
 case 4u: return AETHER_CLIMATE_TEMPERATE;
 default: return AETHER_CLIMATE_TEMPERATE;
 }
}
void aether_weather_apply_region(AetherWeather *w,u8 region_id){
 if(!w||region_id>=5u)return;
 aether_weather_set_climate(w,aether_weather_climate_for_region(region_id));
}

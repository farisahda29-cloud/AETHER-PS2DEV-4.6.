#ifndef AETHER_TRAFFIC_H
#define AETHER_TRAFFIC_H
#include <tamtypes.h>
#define AETHER_TRAFFIC_COUNT 6u
typedef struct { float x,z,speed; s8 direction; u8 lane,active; } AetherTrafficCar;
typedef struct { AetherTrafficCar cars[AETHER_TRAFFIC_COUNT]; u32 frames; } AetherTraffic;
void aether_traffic_init(AetherTraffic *traffic);
void aether_traffic_update(AetherTraffic *traffic,float dt);
int aether_traffic_collision(const AetherTraffic *traffic,float x,float z,float radius);
#endif

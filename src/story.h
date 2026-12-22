#ifndef AETHER_STORY_H
#define AETHER_STORY_H
#include <tamtypes.h>
#define AETHER_STORY_MISSION_COUNT 50
typedef struct {
    const char *title;
    const char *briefing;
    u32 required_kills;
    float target_x;
    float target_z;
} AetherStoryMission;
typedef struct {
    u32 mission_index;
    u32 confirmed_kills;
    u32 mission_start_kills;
    u8 campaign_complete;
    u8 mission_changed;
    u8 target_reached;
} AetherStory;
void aether_story_init(AetherStory *story);
void aether_story_update(AetherStory *story, u32 total_kills, float player_x, float player_z);
const AetherStoryMission *aether_story_current(const AetherStory *story);
float aether_story_progress(const AetherStory *story, float player_x, float player_z);
#endif

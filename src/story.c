#include "story.h"

/* Original campaign objectives: earn the lead, then physically reach its site. */
static const AetherStoryMission s_missions[AETHER_STORY_MISSION_COUNT] = {
    {"BLACK SIGNAL", "Trace the impossible transmission beneath the sealed district.", 3, -5.0f, -3.5f},
    {"THE QUIET QUARTER", "Protect survivors and identify the source of the living residue.", 8, 5.0f, -3.5f},
    {"RED HORIZON", "Break the hunter cordon and recover the missing research archive.", 15, -5.0f, 3.5f},
    {"HOLLOW CROWN", "Confront the first evolved strain and expose the evacuation lie.", 25, 5.0f, 3.5f},
    {"A NAME IN THE ASH", "Reach the signal's origin and decide what Xian becomes.", 40, 0.0f, -4.0f}
};

void aether_story_init(AetherStory *story)
{
    story->mission_index = 0;
    story->confirmed_kills = 0;
    story->campaign_complete = 0;
    story->mission_changed = 1;
    story->target_reached = 0;
}

void aether_story_update(AetherStory *story, u32 total_kills, float player_x, float player_z)
{
    const AetherStoryMission *mission;
    float dx, dz;
    story->confirmed_kills = total_kills;
    story->mission_changed = 0;
    story->target_reached = 0;
    if (story->campaign_complete) return;
    mission = &s_missions[story->mission_index];
    if (total_kills < mission->required_kills) return;
    dx = player_x - mission->target_x;
    dz = player_z - mission->target_z;
    if (dx * dx + dz * dz <= 1.8f) {
        story->mission_index++;
        story->mission_changed = 1;
        if (story->mission_index >= AETHER_STORY_MISSION_COUNT) {
            story->mission_index = AETHER_STORY_MISSION_COUNT - 1;
            story->campaign_complete = 1;
        }
    } else {
        story->target_reached = 1;
    }
}

const AetherStoryMission *aether_story_current(const AetherStory *story)
{
    return &s_missions[story->mission_index];
}

float aether_story_progress(const AetherStory *story, float player_x, float player_z)
{
    const AetherStoryMission *mission;
    u32 previous;
    float kill_progress, dx, dz, distance;
    if (story->campaign_complete) return 1.0f;
    mission = &s_missions[story->mission_index];
    previous = story->mission_index == 0 ? 0 : s_missions[story->mission_index - 1].required_kills;
    if (story->confirmed_kills <= previous) kill_progress = 0.0f;
    else if (story->confirmed_kills >= mission->required_kills) kill_progress = 1.0f;
    else kill_progress = (float)(story->confirmed_kills - previous) /
                         (float)(mission->required_kills - previous);
    dx = player_x - mission->target_x;
    dz = player_z - mission->target_z;
    distance = dx * dx + dz * dz;
    if (distance <= 1.8f && kill_progress >= 1.0f) return 1.0f;
    /* First 75% represents clearing the threat; final 25% is reaching the site. */
    if (distance < 1.8f) return 0.75f + 0.25f * kill_progress;
    return 0.75f * kill_progress;
}

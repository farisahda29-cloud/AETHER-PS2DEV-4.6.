#include "story.h"

/*
 * Original campaign spine. These are narrative milestones, not a clone of
 * another game's plot. Full dialogue, locations and set pieces will be added
 * as mission content is implemented.
 */
static const AetherStoryMission s_missions[AETHER_STORY_MISSION_COUNT] = {
    {"BLACK SIGNAL", "Trace the impossible transmission beneath the sealed district.", 3},
    {"THE QUIET QUARTER", "Protect survivors and identify the source of the living residue.", 8},
    {"RED HORIZON", "Break the hunter cordon and recover the missing research archive.", 15},
    {"HOLLOW CROWN", "Confront the first evolved strain and expose the evacuation lie.", 25},
    {"A NAME IN THE ASH", "Reach the signal's origin and decide what Xian becomes.", 40}
};

void aether_story_init(AetherStory *story)
{
    story->mission_index = 0;
    story->confirmed_kills = 0;
    story->campaign_complete = 0;
    story->mission_changed = 1;
}

void aether_story_update(AetherStory *story, u32 total_kills)
{
    story->confirmed_kills = total_kills;
    story->mission_changed = 0;
    while (!story->campaign_complete &&
           story->mission_index < AETHER_STORY_MISSION_COUNT &&
           total_kills >= s_missions[story->mission_index].required_kills) {
        story->mission_index++;
        story->mission_changed = 1;
    }
    if (story->mission_index >= AETHER_STORY_MISSION_COUNT) {
        story->mission_index = AETHER_STORY_MISSION_COUNT - 1;
        story->campaign_complete = 1;
    }
}

const AetherStoryMission *aether_story_current(const AetherStory *story)
{
    return &s_missions[story->mission_index];
}

float aether_story_progress(const AetherStory *story)
{
    u32 previous = story->mission_index == 0 ? 0 :
        s_missions[story->mission_index - 1].required_kills;
    u32 target = s_missions[story->mission_index].required_kills;
    u32 current = story->confirmed_kills;
    if (story->campaign_complete) return 1.0f;
    if (current <= previous) return 0.0f;
    if (current >= target) return 1.0f;
    return (float)(current - previous) / (float)(target - previous);
}

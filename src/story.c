#include "story.h"

/* Fifty original mission milestones. Coordinates currently map to the compact
 * prototype arena; full district navigation is a separate implementation step. */
static const AetherStoryMission s_missions[AETHER_STORY_MISSION_COUNT] = {
    {"Dead Frequency", "Escape an evacuated transit terminal as the first containment sweep closes in.", 3, -5.0f, -3.5f},
    {"Sealed District", "Cross blocked streets and rooftops to locate the quarantine barrier's power source.", 6, 0.0f, -4.0f},
    {"First Contact", "Survive a hunter unit tracking Xian's biological signature.", 9, 5.0f, -3.5f},
    {"The Last Dispatch", "Recover an emergency recorder that contradicts the official evacuation timeline.", 12, -5.0f, 3.5f},
    {"Under the Static", "Enter the maintenance tunnels and silence a relay drawing infected strains toward shelters.", 15, 5.0f, 3.5f},
    {"A Living Witness", "Rescue a Meridian analyst carrying evidence of a sealed research program.", 18, 0.0f, 4.0f},
    {"Rooftop Pursuit", "Chase a signal courier across the skyline and learn the basics of high-speed traversal.", 21, -3.0f, 0.0f},
    {"Broken Checkpoint", "Break through an Aegis checkpoint without allowing its alarm network to summon reinforcements.", 24, 3.0f, 0.0f},
    {"The Red Sample", "Absorb an evolved specimen and discover that Xian can retain fragments of biological memory.", 27, 0.0f, 0.0f},
    {"Black Signal", "Destroy the district transmitter and discover that the signal is distributed across Veyra.", 30, -6.0f, 0.0f},
    {"No One Left Behind", "Reach a residential tower and rescue a survivor group trapped above an infected street.", 33, -5.0f, -3.5f},
    {"Shelterline", "Escort an evacuation column through streets and connected rooftops.", 36, 0.0f, -4.0f},
    {"Borrowed Voices", "Track a mimic strain that uses stolen voices to lure people away from safety.", 39, 5.0f, -3.5f},
    {"A Door That Breathes", "Explore a living structure growing through an abandoned hospital.", 42, -5.0f, 3.5f},
    {"Names on the Wall", "Find pre-outbreak records containing Xian's name and a prediction of his condition.", 45, 5.0f, 3.5f},
    {"The Quiet Breaks", "Defend the refuge from a coordinated assault and evacuate the survivors.", 48, 0.0f, 4.0f},
    {"The Veil's Price", "Earn the trust of Nyra Solenne's survivor network by recovering stolen medical supplies.", 51, -3.0f, 0.0f},
    {"Hollowed Block", "Clear a residential block where infected growth has sealed every ground-level exit.", 54, 3.0f, 0.0f},
    {"The Borrowed Memory", "Absorb a marked target and reconstruct a fragment of the outbreak's first night.", 57, 0.0f, 0.0f},
    {"A Refuge Divided", "Stop a faction dispute from turning the last safe district into a battlefield.", 60, -6.0f, 0.0f},
    {"Hunter's Mark", "Break a mobile Aegis pursuit grid that has marked Xian as a priority target.", 63, -5.0f, -3.5f},
    {"The Archive Run", "Infiltrate an industrial research archive before Meridian erases its records.", 66, 0.0f, -4.0f},
    {"Glass Rain", "Cross a damaged high-rise during a structural collapse and retrieve its data core.", 69, 5.0f, -3.5f},
    {"No Safe Frequency", "Disable signal repeaters while avoiding coordinated hunter squads.", 72, -5.0f, 3.5f},
    {"The Red Line", "Defeat an Aegis field commander and expose the order that abandoned an evacuation sector.", 75, 5.0f, 3.5f},
    {"The Manhunt Protocol", "Dismantle Meridian's citywide hunt network and expose fabricated evidence.", 78, 0.0f, 4.0f},
    {"Iron Tide", "Infiltrate the port and prevent an armored convoy from transporting live specimens.", 81, -3.0f, 0.0f},
    {"The Furnace Below", "Descend into the foundry's sealed processing level and destroy its mutation incubators.", 84, 3.0f, 0.0f},
    {"Rival Signal", "Encounter Kael Veyron, an adaptive rival who studies Xian's combat patterns.", 87, 0.0f, 0.0f},
    {"War of the Docks", "Survive a three-way battle between Aegis, Meridian, and evolved strains.", 90, -6.0f, 0.0f},
    {"The Empty Parade", "Follow an abandoned military convoy and discover that its cargo was deliberately redirected.", 93, -5.0f, -3.5f},
    {"Crownless", "Face an evolved organism that coordinates lesser strains and adapts to repeated attacks.", 96, 0.0f, -4.0f},
    {"A City Below", "Descend into buried infrastructure and uncover the original biological network.", 99, 5.0f, -3.5f},
    {"The Memory Engine", "Recover fragments of Xian's past from a living data lattice.", 102, -5.0f, 3.5f},
    {"Hollow Crown", "Defeat the network's visible champion and learn that one body cannot contain the intelligence.", 105, 5.0f, 3.5f},
    {"The Second Pulse", "Stop three relay sites from being seized by rival factions after a citywide pulse.", 108, 0.0f, 4.0f},
    {"Meridian's Ghost", "Infiltrate a hidden laboratory and uncover Dr. Eron Voss's role in the experiments.", 111, -3.0f, 0.0f},
    {"The Perfect Host", "Survive a test organism engineered to counter Xian's most-used mutation.", 114, 3.0f, 0.0f},
    {"Apex Protocol", "Defeat Seraphine Vale's elite containment force and choose whether to spare its commander.", 117, 0.0f, 0.0f},
    {"Crown of Signals", "Shatter the central relay lattice as the Hollow begins coordinating the entire city.", 120, -6.0f, 0.0f},
    {"Blackout Meridian", "Cross Veyra as the power grid fails and containment systems collapse.", 123, -5.0f, -3.5f},
    {"The Last Shelter", "Defend the final refuge while survivors evacuate through a failing transit corridor.", 126, 0.0f, -4.0f},
    {"The Shape of Truth", "Choose how to reveal the evidence, changing later support and encounter conditions.", 129, 5.0f, -3.5f},
    {"Ashfall Protocol", "Break into Meridian's central facility and stop the citywide conversion protocol.", 132, -5.0f, 3.5f},
    {"The Origin Below", "Enter the source of the signal and face the intelligence behind the coordinated strains.", 135, 5.0f, 3.5f},
    {"The Hollow Depths", "Navigate a vast nest beneath the city and destroy its living defense organs.", 138, 0.0f, 4.0f},
    {"Varkhan Unbound", "Fight Varkhan through multiple mutation phases before it reaches the surface.", 141, -3.0f, 0.0f},
    {"The Sovereign Choice", "Confront the Hollow Sovereign and decide whether the network can be controlled or must be severed.", 144, 3.0f, 0.0f},
    {"The Last Evolution", "Use every major movement and combat form in a final assault on the signal core.", 147, 0.0f, 0.0f},
    {"A Name in the Ash", "Make the final decision about the network, the survivors, and Xian's future.", 150, -6.0f, 0.0f}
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
    if (story->mission_index >= AETHER_STORY_MISSION_COUNT) {
        story->mission_index = AETHER_STORY_MISSION_COUNT - 1;
        story->campaign_complete = 1;
        return;
    }
    if (total_kills < mission->required_kills) return;
    dx = player_x - mission->target_x;
    dz = player_z - mission->target_z;
    story->target_reached = (u8)((dx * dx + dz * dz) <= 1.8f);
    if (story->target_reached) {
        story->mission_index++;
        story->mission_changed = 1;
        if (story->mission_index >= AETHER_STORY_MISSION_COUNT) {
            story->mission_index = AETHER_STORY_MISSION_COUNT - 1;
            story->campaign_complete = 1;
        }
    }
}

const AetherStoryMission *aether_story_current(const AetherStory *story)
{
    if (story->mission_index >= AETHER_STORY_MISSION_COUNT)
        return &s_missions[AETHER_STORY_MISSION_COUNT - 1];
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
    if (distance < 1.8f) return 0.75f + 0.25f * kill_progress;
    return 0.75f * kill_progress;
}

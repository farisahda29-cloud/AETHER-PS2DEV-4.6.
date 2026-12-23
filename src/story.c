#include "story.h"

/* Keep untrusted/corrupt coordinates out of mission distance arithmetic. */
static int story_coordinate_valid(float value)
{
    return value == value && value > -1000000.0f && value < 1000000.0f;
}

/* Fifty original mission milestones distributed across five geographic bands
 * in the expanded city. Each act occupies its own north-to-south district lane. */
static const AetherStoryMission s_missions[AETHER_STORY_MISSION_COUNT] = {
    {"Dead Frequency", "Escape an evacuated transit terminal as the first containment sweep closes in.", 3, -36.0f, -32.0f},
    {"Sealed District", "Cross blocked streets and rooftops to locate the quarantine barrier's power source.", 3, -28.0f, -32.0f},
    {"First Contact", "Survive a hunter unit tracking Xian's biological signature.", 4, -20.0f, -32.0f},
    {"The Last Dispatch", "Recover an emergency recorder that contradicts the official evacuation timeline.", 2, -12.0f, -32.0f},
    {"Under the Static", "Enter the maintenance tunnels and silence a relay drawing infected strains toward shelters.", 3, -4.0f, -32.0f},
    {"A Living Witness", "Rescue a Meridian analyst carrying evidence of a sealed research program.", 4, 4.0f, -32.0f},
    {"Rooftop Pursuit", "Chase a signal courier across the skyline and learn the basics of high-speed traversal.", 2, 12.0f, -32.0f},
    {"Broken Checkpoint", "Break through an Aegis checkpoint without allowing its alarm network to summon reinforcements.", 3, 20.0f, -32.0f},
    {"The Red Sample", "Absorb an evolved specimen and discover that Xian can retain fragments of biological memory.", 4, 28.0f, -32.0f},
    {"Black Signal", "Destroy the district transmitter and discover that the signal is distributed across Veyra.", 5, 36.0f, -32.0f},
    {"No One Left Behind", "Reach a residential tower and rescue a survivor group trapped above an infected street.", 3, -36.0f, -16.0f},
    {"Shelterline", "Escort an evacuation column through streets and connected rooftops.", 4, -28.0f, -16.0f},
    {"Borrowed Voices", "Track a mimic strain that uses stolen voices to lure people away from safety.", 2, -20.0f, -16.0f},
    {"A Door That Breathes", "Explore a living structure growing through an abandoned hospital.", 3, -12.0f, -16.0f},
    {"Names on the Wall", "Find pre-outbreak records containing Xian's name and a prediction of his condition.", 4, -4.0f, -16.0f},
    {"The Quiet Breaks", "Defend the refuge from a coordinated assault and evacuate the survivors.", 2, 4.0f, -16.0f},
    {"The Veil's Price", "Earn the trust of Nyra Solenne's survivor network by recovering stolen medical supplies.", 3, 12.0f, -16.0f},
    {"Hollowed Block", "Clear a residential block where infected growth has sealed every ground-level exit.", 4, 20.0f, -16.0f},
    {"The Borrowed Memory", "Absorb a marked target and reconstruct a fragment of the outbreak's first night.", 2, 28.0f, -16.0f},
    {"A Refuge Divided", "Stop a faction dispute from turning the last safe district into a battlefield.", 5, 36.0f, -16.0f},
    {"Hunter's Mark", "Break a mobile Aegis pursuit grid that has marked Xian as a priority target.", 4, -36.0f, 0.0f},
    {"The Archive Run", "Infiltrate an industrial research archive before Meridian erases its records.", 2, -28.0f, 0.0f},
    {"Glass Rain", "Cross a damaged high-rise during a structural collapse and retrieve its data core.", 3, -20.0f, 0.0f},
    {"No Safe Frequency", "Disable signal repeaters while avoiding coordinated hunter squads.", 4, -12.0f, 0.0f},
    {"The Red Line", "Defeat an Aegis field commander and expose the order that abandoned an evacuation sector.", 2, -4.0f, 0.0f},
    {"The Manhunt Protocol", "Dismantle Meridian's citywide hunt network and expose fabricated evidence.", 3, 4.0f, 0.0f},
    {"Iron Tide", "Infiltrate the port and prevent an armored convoy from transporting live specimens.", 4, 12.0f, 0.0f},
    {"The Furnace Below", "Descend into the foundry's sealed processing level and destroy its mutation incubators.", 2, 20.0f, 0.0f},
    {"Rival Signal", "Encounter Kael Veyron, an adaptive rival who studies Xian's combat patterns.", 3, 28.0f, 0.0f},
    {"War of the Docks", "Survive a three-way battle between Aegis, Meridian, and evolved strains.", 5, 36.0f, 0.0f},
    {"The Empty Parade", "Follow an abandoned military convoy and discover that its cargo was deliberately redirected.", 2, -36.0f, 16.0f},
    {"Crownless", "Face an evolved organism that coordinates lesser strains and adapts to repeated attacks.", 3, -28.0f, 16.0f},
    {"A City Below", "Descend into buried infrastructure and uncover the original biological network.", 4, -20.0f, 16.0f},
    {"The Memory Engine", "Recover fragments of Xian's past from a living data lattice.", 2, -12.0f, 16.0f},
    {"Hollow Crown", "Defeat the network's visible champion and learn that one body cannot contain the intelligence.", 3, -4.0f, 16.0f},
    {"The Second Pulse", "Stop three relay sites from being seized by rival factions after a citywide pulse.", 4, 4.0f, 16.0f},
    {"Meridian's Ghost", "Infiltrate a hidden laboratory and uncover Dr. Eron Voss's role in the experiments.", 2, 12.0f, 16.0f},
    {"The Perfect Host", "Survive a test organism engineered to counter Xian's most-used mutation.", 3, 20.0f, 16.0f},
    {"Apex Protocol", "Defeat Seraphine Vale's elite containment force and choose whether to spare its commander.", 4, 28.0f, 16.0f},
    {"Crown of Signals", "Shatter the central relay lattice as the Hollow begins coordinating the entire city.", 5, 36.0f, 16.0f},
    {"Blackout Meridian", "Cross Veyra as the power grid fails and containment systems collapse.", 3, -36.0f, 32.0f},
    {"The Last Shelter", "Defend the final refuge while survivors evacuate through a failing transit corridor.", 4, -28.0f, 32.0f},
    {"The Shape of Truth", "Choose how to reveal the evidence, changing later support and encounter conditions.", 2, -20.0f, 32.0f},
    {"Ashfall Protocol", "Break into Meridian's central facility and stop the citywide conversion protocol.", 3, -12.0f, 32.0f},
    {"The Origin Below", "Enter the source of the signal and face the intelligence behind the coordinated strains.", 4, -4.0f, 32.0f},
    {"The Hollow Depths", "Navigate a vast nest beneath the city and destroy its living defense organs.", 2, 4.0f, 32.0f},
    {"Varkhan Unbound", "Fight Varkhan through multiple mutation phases before it reaches the surface.", 3, 12.0f, 32.0f},
    {"The Sovereign Choice", "Confront the Hollow Sovereign and decide whether the network can be controlled or must be severed.", 4, 20.0f, 32.0f},
    {"The Last Evolution", "Use every major movement and combat form in a final assault on the signal core.", 2, 28.0f, 32.0f},
    {"A Name in the Ash", "Make the final decision about the network, the survivors, and Xian's future.", 5, 36.0f, 32.0f}
};

void aether_story_init(AetherStory *story)
{
    if (!story) return;
    story->mission_index = 0;
    story->confirmed_kills = 0;
    story->mission_start_kills = 0;
    story->campaign_complete = 0;
    story->mission_changed = 1;
    story->target_reached = 0;
}

void aether_story_update(AetherStory *story, u32 total_kills, float player_x, float player_z)
{
    const AetherStoryMission *mission;
    if (!story) return;
    float dx, dz;
    story->confirmed_kills = total_kills;
    story->mission_changed = 0;
    story->target_reached = 0;
    /* Normalize corrupt persisted/runtime flags before any early return. */
    if (story->campaign_complete > 1u) story->campaign_complete = 1u;
    /* A kill-counter reset must not leave the current mission permanently locked. */
    if (story->mission_start_kills > total_kills)
        story->mission_start_kills = total_kills;
    if (story->campaign_complete) return;
    if (!story_coordinate_valid(player_x) || !story_coordinate_valid(player_z)) return;
    if (story->mission_index >= AETHER_STORY_MISSION_COUNT) {
        story->mission_index = AETHER_STORY_MISSION_COUNT - 1;
        story->campaign_complete = 1;
        return;
    }
    mission = &s_missions[story->mission_index];
    if (total_kills < story->mission_start_kills ||
        total_kills - story->mission_start_kills < mission->required_kills) return;
    dx = player_x - mission->target_x;
    dz = player_z - mission->target_z;
    story->target_reached = (u8)((dx * dx + dz * dz) <= 1.8f);
    if (story->target_reached) {
        story->mission_index++;
        story->mission_start_kills = total_kills;
        story->mission_changed = 1;
        if (story->mission_index >= AETHER_STORY_MISSION_COUNT) {
            story->mission_index = AETHER_STORY_MISSION_COUNT - 1;
            story->campaign_complete = 1;
        }
    }
}

const AetherStoryMission *aether_story_current(const AetherStory *story)
{
    if (!story) return 0;
    if (story->mission_index >= AETHER_STORY_MISSION_COUNT)
        return &s_missions[AETHER_STORY_MISSION_COUNT - 1];
    return &s_missions[story->mission_index];
}

float aether_story_progress(const AetherStory *story, float player_x, float player_z)
{
    const AetherStoryMission *mission;
    if (!story) return 0.0f;
    u32 mission_kills;
    float kill_progress, dx, dz, distance;
    if (story->campaign_complete) return 1.0f;
    /* A corrupted save or caller state must never index beyond the mission table. */
    if (story->mission_index >= AETHER_STORY_MISSION_COUNT) return 0.0f;
    if (!story_coordinate_valid(player_x) || !story_coordinate_valid(player_z)) return 0.0f;
    mission = &s_missions[story->mission_index];
    mission_kills = story->confirmed_kills >= story->mission_start_kills ?
                    story->confirmed_kills - story->mission_start_kills : 0;
    if (mission_kills >= mission->required_kills) kill_progress = 1.0f;
    else kill_progress = (float)mission_kills / (float)mission->required_kills;
    dx = player_x - mission->target_x;
    dz = player_z - mission->target_z;
    distance = dx * dx + dz * dz;
    if (distance <= 1.8f && kill_progress >= 1.0f) return 1.0f;
    if (distance < 1.8f) return 0.75f + 0.25f * kill_progress;
    return 0.75f * kill_progress;
}

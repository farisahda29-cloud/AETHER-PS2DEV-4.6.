#ifndef AETHER_RELATIONSHIP_H
#define AETHER_RELATIONSHIP_H
#include <tamtypes.h>

#define AETHER_ROMANCE_NPC_COUNT 8u
#define AETHER_RELATIONSHIP_MAX_AFFINITY 100u
#define AETHER_RELATIONSHIP_DATE_COST 150u

typedef enum {
    AETHER_RELATIONSHIP_STRANGER = 0,
    AETHER_RELATIONSHIP_ACQUAINTANCE = 1,
    AETHER_RELATIONSHIP_FRIEND = 2,
    AETHER_RELATIONSHIP_DATING = 3,
    AETHER_RELATIONSHIP_PARTNER = 4
} AetherRelationshipStage;

typedef enum {
    AETHER_DIALOGUE_KIND = 0,
    AETHER_DIALOGUE_FLIRT = 1,
    AETHER_DIALOGUE_INSULT = 2,
    AETHER_DIALOGUE_APOLOGIZE = 3
} AetherDialogueChoice;

typedef enum {
    AETHER_DATE_BAD = 0,
    AETHER_DATE_OK = 1,
    AETHER_DATE_GREAT = 2
} AetherDateResult;

typedef struct {
    u8 age;
    u8 available;
    u8 affinity;
    u8 stage;
    u8 dates_completed;
    u8 consent_given;
} AetherRelationship;

typedef struct {
    AetherRelationship people[AETHER_ROMANCE_NPC_COUNT];
    u16 public_reputation;
    u16 dates_completed;
} AetherRelationshipSystem;

void aether_relationship_init(AetherRelationshipSystem *system);
int aether_relationship_register(AetherRelationshipSystem *system, u8 npc, u8 age);
int aether_relationship_dialogue(AetherRelationshipSystem *system, u8 npc,
                                 AetherDialogueChoice choice);
int aether_relationship_date(AetherRelationshipSystem *system, u8 npc,
                             u32 *credits, AetherDateResult result);
int aether_relationship_set_consent(AetherRelationshipSystem *system, u8 npc,
                                    int consent);
int aether_relationship_fade_to_black_allowed(const AetherRelationshipSystem *system,
                                               u8 npc);
#endif

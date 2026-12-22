#include "relationship.h"

static void update_stage(AetherRelationship *p)
{
    if (p->affinity >= 90u) p->stage = AETHER_RELATIONSHIP_PARTNER;
    else if (p->affinity >= 70u) p->stage = AETHER_RELATIONSHIP_DATING;
    else if (p->affinity >= 40u) p->stage = AETHER_RELATIONSHIP_FRIEND;
    else if (p->affinity >= 15u) p->stage = AETHER_RELATIONSHIP_ACQUAINTANCE;
    else p->stage = AETHER_RELATIONSHIP_STRANGER;
}

void aether_relationship_init(AetherRelationshipSystem *s)
{
    u32 i;
    if (!s) return;
    for (i = 0; i < AETHER_ROMANCE_NPC_COUNT; ++i) {
        s->people[i].age = 0u;
        s->people[i].available = 0u;
        s->people[i].affinity = 0u;
        s->people[i].stage = AETHER_RELATIONSHIP_STRANGER;
        s->people[i].dates_completed = 0u;
        s->people[i].consent_given = 0u;
    }
    s->public_reputation = 50u;
    s->dates_completed = 0u;
}

int aether_relationship_register(AetherRelationshipSystem *s, u8 npc, u8 age)
{
    AetherRelationship *p;
    if (!s || npc >= AETHER_ROMANCE_NPC_COUNT || age < 18u) return 0;
    p = &s->people[npc];
    p->age = age;
    p->available = 1u;
    p->affinity = 0u;
    p->stage = AETHER_RELATIONSHIP_STRANGER;
    p->dates_completed = 0u;
    p->consent_given = 0u;
    return 1;
}

int aether_relationship_dialogue(AetherRelationshipSystem *s, u8 npc,
                                AetherDialogueChoice choice)
{
    AetherRelationship *p;
    int delta;
    if (!s || npc >= AETHER_ROMANCE_NPC_COUNT) return 0;
    p = &s->people[npc];
    if (!p->available) return 0;
    switch (choice) {
    case AETHER_DIALOGUE_KIND: delta = 4; break;
    case AETHER_DIALOGUE_FLIRT:
        if (p->affinity < 15u) return 0;
        delta = 6; break;
    case AETHER_DIALOGUE_INSULT: delta = -12; break;
    case AETHER_DIALOGUE_APOLOGIZE: delta = 5; break;
    default: return 0;
    }
    if (delta < 0) {
        u8 loss = (u8)(-delta);
        p->affinity = p->affinity > loss ? (u8)(p->affinity - loss) : 0u;
        s->public_reputation = s->public_reputation > 2u ?
            (u16)(s->public_reputation - 2u) : 0u;
        p->consent_given = 0u;
    } else {
        u16 next = (u16)p->affinity + (u16)delta;
        p->affinity = next > 100u ? 100u : (u8)next;
    }
    update_stage(p);
    return 1;
}

int aether_relationship_date(AetherRelationshipSystem *s, u8 npc,
                             u32 *credits, AetherDateResult result)
{
    AetherRelationship *p;
    u8 gain;
    if (!s || !credits || npc >= AETHER_ROMANCE_NPC_COUNT ||
        result > AETHER_DATE_GREAT) return 0;
    p = &s->people[npc];
    if (!p->available || p->affinity < 40u ||
        *credits < AETHER_RELATIONSHIP_DATE_COST) return 0;
    gain = result == AETHER_DATE_GREAT ? 15u :
           (result == AETHER_DATE_OK ? 8u : 2u);
    *credits -= AETHER_RELATIONSHIP_DATE_COST;
    p->affinity = (u16)p->affinity + gain > 100u ?
        100u : (u8)(p->affinity + gain);
    if (p->dates_completed < 255u) ++p->dates_completed;
    if (s->dates_completed < 65535u) ++s->dates_completed;
    if (result == AETHER_DATE_GREAT && s->public_reputation < 100u)
        s->public_reputation = s->public_reputation > 95u ? 100u :
            (u16)(s->public_reputation + 5u);
    update_stage(p);
    return 1;
}

int aether_relationship_set_consent(AetherRelationshipSystem *s, u8 npc, int consent)
{
    AetherRelationship *p;
    if (!s || npc >= AETHER_ROMANCE_NPC_COUNT) return 0;
    p = &s->people[npc];
    if (!p->available || p->age < 18u || p->stage < AETHER_RELATIONSHIP_DATING)
        return 0;
    p->consent_given = consent ? 1u : 0u;
    return 1;
}

int aether_relationship_fade_to_black_allowed(const AetherRelationshipSystem *s,
                                               u8 npc)
{
    const AetherRelationship *p;
    if (!s || npc >= AETHER_ROMANCE_NPC_COUNT) return 0;
    p = &s->people[npc];
    return p->available && p->age >= 18u &&
           p->stage >= AETHER_RELATIONSHIP_DATING && p->affinity >= 80u &&
           p->consent_given;
}

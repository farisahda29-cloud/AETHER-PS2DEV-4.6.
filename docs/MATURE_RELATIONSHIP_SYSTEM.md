# AETHER Mature Relationship System

## Scope
An optional open-world social feature for AETHER Prototype 1. All romanceable NPCs are authored as adults (21+ in the character bible); the runtime registration API rejects anyone younger than 18. The feature never changes the main campaign's completion requirements.

## Core loop
1. Meet one of up to eight romanceable adult NPCs in city hubs and selected mission locations.
2. Use dialogue choices: kind, flirt (requires acquaintance-level trust), apologize, or insult.
3. At 40 affinity, unlock dates. Each date costs 150 AC and resolves as bad, okay, or great.
4. Affinity progresses through Stranger, Acquaintance, Friend, Dating, and Partner.
5. Optional romantic scene is represented only by a brief fade-to-black transition. It requires Dating stage, at least 80 affinity, and a fresh affirmative consent flag. Refusal clears the flag; it never blocks the campaign.
6. Public reputation reacts to social behavior and can unlock optional social invitations.

## Content boundaries and presentation
- Romance is between clearly adult characters; no underage romance routes.
- Keep intimacy non-explicit: dialogue, a kiss, a cutaway, then return to gameplay.
- No nudity or explicit sexual animation. No coercion, intoxication-based consent, or reward for ignoring refusal.
- Include relationship status and optional date objectives in both Indonesian and English.
- Each NPC has a distinct personality, voice/text profile, meeting location, date activity, and personal side-story.

## PS2 implementation
The first code slice adds a small fixed-size C99 relationship state machine with no heap allocation. It is host-testable and suitable for EE builds. It is not yet connected to NPC placement, dialogue UI, save-card serialization, cutscene assets, or the main HUD; those are separate integration tasks.

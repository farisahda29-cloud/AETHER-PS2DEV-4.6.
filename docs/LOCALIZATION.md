# AETHER — Bilingual Localization Plan

## Supported languages
- **Bahasa Indonesia (default):** primary launch language.
- **English:** full alternate language.

## In-game language control
Press **SELECT** to switch between Bahasa Indonesia and English. The setting is initialized to Bahasa Indonesia each launch in this prototype; persistent save storage is not yet implemented.

## Localized content data
- All 50 main-mission titles and briefings have Indonesian and English strings.
- HUD vocabulary includes health, biomass, mission, combo, wave, language, and completion labels in both languages.
- Character names, faction names, district names, and ability proper nouns remain consistent between languages where they are proper names.

## Current implementation boundary
A localization data module and runtime language toggle are integrated into the PS2 game loop. The current renderer is primitive-based and does not yet have a general-purpose text/font renderer or a full language-selection menu, so the localized strings are available to game systems but are not yet drawn as readable mission text on screen. A future UI/font pass must render the selected mission title, briefing, HUD labels, dialogue, subtitles, and menu text.
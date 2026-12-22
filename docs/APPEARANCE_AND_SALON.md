# AETHER appearance customization and salon

The appearance subsystem provides a bounded PS2-friendly customization profile:
- 12 hair silhouettes, 8 hair color palettes, 6 face presets, 6 skin-tone palettes,
  5 body builds, and 4 face-detail variants.
- Salon services for haircut (180 AC), dye (260 AC), face styling (420 AC),
  and body styling (500 AC).
- Three in-memory appearance preset slots.
- Input validation is performed before charging; invalid or unaffordable services
  leave both the profile and wallet unchanged.

The body options are silhouette/build presets, not unrestricted skeletal scaling.
This keeps animation, collision, and co-op readability stable on PS2.

Implementation status: the data model and service/economy logic are implemented and
host-tested. The salon storefront marker/menu, visible mesh/texture variants, and
full memory-card persistence wiring are follow-up integration tasks; this document
does not claim those presentation pieces are finished.

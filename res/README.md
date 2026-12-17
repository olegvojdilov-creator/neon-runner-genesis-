# SGDK Resources

This directory holds graphics, tilemaps, palettes, music, sound effects and `.res` resource declarations for FOREST KILLER.

## Planned first assets

- `gfx/driver.png` — 32×32 indexed-color animation cells in a 4×4 sheet.
- `gfx/forest_tiles.png` — original 8×8 tile artwork for Deep Green Forest.
- `resources.res` — SGDK resource declarations, added once source assets exist.

The current C prototype uses text placeholders and does not yet load graphical resources. Do not add a `.res` declaration that points to a missing image: it would break the SGDK build.

See [DRIVER sprite production specification](../docs/DRIVER_SPRITE_SPEC.md) for the frame layout, palette budget and integration plan.

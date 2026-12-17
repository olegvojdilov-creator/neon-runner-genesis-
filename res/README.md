# SGDK Resources

This directory holds graphics, tilemaps, palettes, music, sound effects and `.res` resource declarations for FOREST KILLER.

## Planned first assets

- `gfx/forest_character_spritesheet.png` — approved 256×128 palette-reduced sheet, 4×2 poses at 64×64 each; integrate as a composite hardware sprite or split/downscale variant.
- `gfx/forest_tiles.png` — original 8×8 tile artwork for Deep Green Forest.
- `resources.res` — SGDK resource declarations, added once source assets exist.

The current C prototype still uses temporary tile placeholders and does not yet load the character sheet as a hardware sprite. Do not add a `.res` declaration that points to a missing image: it would break the SGDK build.

See [DRIVER sprite production specification](../docs/DRIVER_SPRITE_SPEC.md) for the frame layout, palette budget and integration plan.


## First connected character sprite

The current prototype now embeds a compact 32×32 FOREST hardware sprite directly in `src/main.c` as 16 4bpp tiles. It is loaded into VRAM after the background tiles and displayed through SGDK's low-level VDP sprite API. This avoids a missing-file dependency while validating the hardware-sprite path. It is a temporary single-pose sprite, not yet the approved 256×128 eight-frame sheet; the latter still needs to be added as a binary asset and converted through ResComp for the full animation set.

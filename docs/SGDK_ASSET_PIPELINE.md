# SGDK Asset Integration Plan

This is the implementation checklist for moving from the current text-only prototype to real Mega Drive graphics.

## Current asset status

- FOREST's visual identity and sprite-sheet requirements are documented in FOREST_SPRITE_SPEC.md.
- The current C prototype still uses text characters as placeholders.
- No production PNG, .res file, generated resource header, or validated ROM is present yet.
- Do not add a resource declaration that references a missing PNG; ResComp must be able to resolve every referenced asset.

## FOREST sprite pipeline

1. Draw a 128×128 PNG sheet: 4 columns × 4 rows, each frame 32×32.
2. Keep the background transparent and use no more than 15 visible colors plus transparency.
3. Validate every frame's alignment and silhouette; keep the feet on a consistent baseline.
4. Add the PNG under res/gfx/.
5. Add an SGDK .res declaration only after the PNG exists. A 32×32 frame corresponds to 4×4 SGDK 8×8 tiles.
6. Build with ResComp/SGDK and inspect the generated resource header before using its generated symbol in C.

## Sprite engine API verified against SGDK headers

The current SGDK sprite engine exposes these functions in inc/sprite_eng.h:

- SPR_init() — initialize the sprite engine (default allocation is 420 tiles).
- SPR_addSprite(const SpriteDefinition*, s16 x, s16 y, u16 attribut) — create a sprite.
- SPR_setAnim(Sprite*, u16 anim) — switch animation.
- SPR_setPosition(Sprite*, s16 x, s16 y) — update position.
- SPR_update() — update hardware sprite state; call once per frame after changes.
- SPR_end() — release sprite engine resources when leaving the game scene.

Before integration, confirm exact function signatures against the SGDK version used by the build environment. The upstream header is the source of truth: https://github.com/Stephane-D/SGDK/blob/master/inc/sprite_eng.h

## Tilemap and scrolling stage pipeline

The first level should use actual tile graphics and a tilemap, not a repeatedly cleared text plane.

Useful SGDK VDP APIs verified in inc/vdp_tile.h include:

- VDP_loadTileData(const u32 *data, u16 index, u16 num, TransferMethod tm)
- VDP_setTileMapXY(VDPPlane plane, u16 tile, u16 x, u16 y)
- VDP_setTileMapDataRect(...) for loading a rectangular map region.
- VDP_setHorizontalScroll(VDPPlane plane, s16 value) for horizontal plane scrolling.

Upstream header: https://github.com/Stephane-D/SGDK/blob/master/inc/vdp_tile.h

Implementation order:
1. Create a small original tileset: grass top, soil, empty/sky, spring, orb and simple hazard.
2. Create a short fixed-width test map and load it to BG_A.
3. Add a camera offset based on FOREST's world X coordinate.
4. Scroll the background plane and update the visible map columns as the camera advances.
5. Add BG_B parallax scenery only after collision and foreground scrolling are reliable.

## Hardware-aware art constraints

- Design around the Mega Drive's 8×8 tile system and 4bpp palette constraints.
- Keep foreground collision data separate from decorative background art.
- Avoid excessive simultaneous sprites on one scanline; the VDP has strict sprite-per-line limits.
- Reserve VRAM for both background tiles and animated sprites.
- Prefer small, reusable tile patterns over large unique images.

## Acceptance checks

- [ ] ResComp successfully compiles the resource file.
- [ ] Sprite definition is present in the generated header.
- [ ] FOREST appears with correct palette and transparent background.
- [ ] Idle/run/jump animations switch correctly.
- [ ] Sprite remains within visible hardware limits.
- [ ] First tilemap renders without corrupt tiles.
- [ ] Camera scrolls without blank columns or map tearing.
- [ ] Build succeeds and ROM is tested in an emulator.
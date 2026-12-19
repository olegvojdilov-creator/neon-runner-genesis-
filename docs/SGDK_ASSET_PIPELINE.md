# SGDK Asset Integration Plan

This is the implementation checklist for moving from the current tile-placeholder prototype to real Mega Drive sprite and tile graphics.

## Current asset status

- FOREST's visual identity and sprite-sheet requirements are documented in DRIVER_SPRITE_SPEC.md.
- The current C prototype uses a colored VDP tilemap and an embedded 32×32 hardware sprite for FOREST; scenery and object tiles are still a first-pass placeholder art set.
- The ROM has been built with SGDK 2.11 and booted in MD.emu. This confirms basic boot and movement only; each new build still requires emulator verification.
- The approved production FOREST PNG is not yet integrated, and there is no `.res` file or generated resource header for production art.
- Do not add a resource declaration that references a missing PNG; ResComp must be able to resolve every referenced asset.

## FOREST sprite pipeline

The first approved character sheet is prepared as a 256×128 PNG with 4 columns × 2 rows of 64×64 poses. The palette-reduced export contains 15 visible colors plus transparency and removes semi-transparent edge pixels.

1. Add the approved export as `res/gfx/forest_character_spritesheet.png`.
2. Inspect all eight 64×64 cells at native size; preserve transparent background and consistent character proportions.
3. A 64×64 frame is larger than one Mega Drive hardware sprite. Implement it as a 2×2 group of 32×32 hardware sprites (or use a downscaled alternative) and verify sprite-engine support and per-scanline limits.
4. Define the actual frame/animation resource in a `.res` file only after the PNG is present. Verify ResComp syntax against SGDK 2.11 rather than assuming an example from another version.
5. Inspect the generated resource header, then connect idle/run/jump/kick poses to gameplay state.
6. Keep the existing tilemap art separate from the character sprite resource.

Pose order in the current sheet: four run poses, standing, crouch/wind-up, jump, kick extension. The current sheet does not yet include a complete idle blink, spin loop, hurt animation or a six-frame Tiger Kick sequence; these can be added after the first character is visible and controllable.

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

## First hardware-sprite integration

A 32×32 FOREST sprite can be embedded as sixteen 4bpp tiles and rendered with `VDP_setSprite`. Reserve VRAM tiles separately from the BG tile set, load the 16 tile patterns with `VDP_loadTileData`, set a 4×4 sprite with `SPRITE_SIZE(4, 4)`, and submit it with `VDP_updateSprites`. This small embedded sprite is a bring-up step; production animation should use the approved sprite sheet via ResComp `SPRITE` resource and the SGDK sprite engine.

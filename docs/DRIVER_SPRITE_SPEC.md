# FOREST — Sprite Production Specification

## Purpose

This document defines the first production sprite sheet for FOREST, the orange cartoon tiger hero in FOREST KILLER. The current game code still uses text placeholders; this asset is a production target, not an integrated or tested game resource.

## Character lock

- Orange tiger with clear black stripes.
- White muzzle and chest; expressive eyes and cheek tufts.
- Red sneakers with light soles.
- Gloves for close-range attacks.
- Compact, readable silhouette with a striped tail.
- Keep proportions, colors and accessories consistent across every frame.

## First sprite sheet

- Frame cell: **32 × 32 pixels** (4 × 4 Mega Drive 8×8 tiles).
- Layout: **4 columns × 4 rows**, all cells exactly 32 × 32.
- PNG: indexed color, transparent background, dimensions 128 × 128.
- Palette: no more than 15 visible colors plus transparent index; use one SGDK sprite palette.
- No labels, grid lines, shadows outside the frame, or decorative background.
- Keep the entire character inside each cell with a consistent foot baseline.

### Animation rows

| Row | Animation | Frames | Notes |
|---|---|---:|---|
| 0 | Idle | 4 | Subtle breathing/blink; loop |
| 1 | Run | 4 | Clear alternating stride; loop |
| 2 | Jump/Fall | 4 | Take-off, tuck, apex, descent |
| 3 | Claw Spin / Hurt | 4 | Two spin poses, recoil, recovery |

The first playable version can use fewer frames per animation if memory or schedule requires it. Prioritize a readable run cycle and jump silhouette.

## Signature move: Tiger Kick

Tiger Kick needs a dedicated animation strip so its extended-leg silhouette reads clearly at game speed. Keep the same character proportions, face, gloves, striped tail and red sneakers as the approved FOREST reference.

- Asset: `res/gfx/forest_kick.png`
- Layout: **6 frames**, each **32 × 32 pixels**, arranged horizontally (192 × 32 PNG).
- Frame order: (1) low forward lean / wind-up, (2) launch, (3) full leg extension, (4) impact pose with strong readable silhouette, (5) follow-through, (6) landing/recovery.
- The impact flash and enemy debris should be separate effects, not baked into FOREST's character frames.
- SUPER TIGER KICK reuses the same core animation with a brighter impact effect and stronger screen feedback; do not make a separate character design.
- Export with transparent background and the same approved sprite palette constraints. Verify the final palette and frame dimensions before adding the resource to the build.

## SGDK integration target

When the indexed PNG has been drawn and checked, define it in a `.res` file using SGDK's sprite resource syntax. For a 32×32 cell, the resource dimensions are `4 4` tiles. A typical declaration is:

```text
SPRITE forest_sprite "gfx/forest.png" 4 4 FAST 5
```

The `.res` file should be added only after the referenced PNG exists. The C program then includes the generated resource header, initializes the sprite engine with `SPR_init()`, creates the sprite with `SPR_addSprite()`, changes animations with `SPR_setAnim()`, updates its screen position, and calls `SPR_update()` each frame.

## Validation checklist

- [ ] PNG is 128×128 and every frame is 32×32.
- [ ] Background is truly transparent, not a checkerboard pattern.
- [ ] Indexed palette has no more than 15 visible colors.
- [ ] Silhouette and feet stay within every cell.
- [ ] No frame exceeds Mega Drive sprite limits.
- [ ] ResComp accepts the resource declaration.
- [ ] Sprite is visible and animations play in an emulator.

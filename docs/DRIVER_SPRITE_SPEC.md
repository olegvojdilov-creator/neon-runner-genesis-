# FOREST — Sprite Production Specification

## Purpose

This document defines the first production sprite sheet for FOREST, the orange cartoon tiger hero in FOREST KILLER. The current game code still uses temporary tile placeholders; the approved first character sheet now exists as a separate palette-reduced PNG, but it is not yet integrated or emulator-tested.

## Character lock

- Orange tiger with clear black stripes.
- White muzzle and chest; expressive eyes and cheek tufts.
- Red sneakers with light soles.
- Gloves for close-range attacks.
- Compact, readable silhouette with a striped tail.
- Keep proportions, colors and accessories consistent across every frame.

## First approved sprite sheet

- Source file: `forest_character_spritesheet_md.png` (palette-reduced export of the approved concept sheet; to be placed in `res/gfx/forest_character_spritesheet.png`).
- Sheet dimensions: **256 × 128 pixels**.
- Layout: **4 columns × 2 rows**, eight equal **64 × 64 pixel** frames.
- Frame order: four running poses (top row); standing, crouching/wind-up, jumping, and extended-leg kick (bottom row).
- Palette: **15 visible colors plus transparency**, suitable as a starting point for one Mega Drive sprite palette.
- Background: transparent; visible pixels use binary alpha after palette reduction.
- Keep the same proportions, colors and accessories across all frames. The sheet is a first usable pose set, not a complete animation library.

### Mega Drive hardware note

A 64 × 64 character frame is larger than a single Mega Drive hardware sprite. Integration must either compose each pose from multiple hardware sprites or produce a carefully downscaled/split variant. Do not assume one 64 × 64 hardware sprite exists. Keep VRAM and per-scanline sprite limits in mind; test in the emulator before adding more on-screen actors.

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

- [x] First sheet is 256×128 with eight 64×64 frames.
- [x] Transparent background retained; near-transparent antialias pixels removed.
- [x] Palette-reduced export has 15 visible colors plus transparency.
- [ ] Verify alignment and foot baseline in all eight frames.
- [ ] Split/composite 64×64 frames within Mega Drive hardware sprite limits.
- [ ] ResComp accepts the resource declaration.
- [ ] Sprite is visible and animations play in an emulator.

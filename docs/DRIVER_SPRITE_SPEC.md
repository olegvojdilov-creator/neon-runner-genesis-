# FOREST — Sprite Production Specification

## Character direction

Replace the previous rough sprite completely while preserving the established game palette. The new design must read immediately as a tiger at native Mega Drive resolution: oversized expressive head, visible ears, distinct muzzle, strong compact body, clear black stripes, and separated limbs.

## Palette lock

Keep the existing in-game palette indices and colors:
- 0: transparent
- 6: orange fur
- 7: dark outline and tiger stripes
- 8: cream muzzle and chest
- 9: red sneakers
- 10: green eye pixel (sprite palette only)

Do not recolor the world or change the shared palette as part of this character pass.

## Current replacement sprite

- Source: `src/forest_tiger.h`
- Format: four 32 × 32 poses encoded as Mega Drive 4bpp tile data.
- Frame order: run A, run B, airborne, Tiger Kick.
- Tile order: column-major 8 × 8 patterns, matching the VDP sprite pattern layout.
- Hardware footprint: one 4 × 4-tile sprite per pose.
- The art is redrawn from scratch; it does not reuse the previous silhouette or pixel arrangement.

## Follow-up animation work

The four replacement poses establish the new character identity. A dedicated sprite palette now keeps tiger colors separate from the forest tilemap, and the eye pixel is green in every pose. Extend them into a consistent production animation set:
- 6–8 running frames with clear alternating footfalls and tail follow-through.
- Separate idle/breathing pose.
- Jump ascent, apex, and fall poses.
- Ladder climb frames that preserve the new proportions.
- Tiger Kick anticipation, extension, impact, and recovery.

All poses must preserve the same head shape, eye placement, muzzle, stripe pattern, and sneaker design.

## Validation checklist

- [x] Preserve the established orange / dark stripe / cream / red palette.
- [x] Replace the old silhouette and facial construction.
- [x] Add a clearly visible eye, ears, muzzle, cheek, torso, limbs, tail, and shoes.
- [x] Keep four 32 × 32 poses compatible with the existing 4 × 4 hardware sprite.
- [ ] Build with SGDK and verify the new sprite in MD.emu.
- [ ] Review readability at native emulator scale and tune any unclear pixels.
- [ ] Expand the animation set after the base design is approved.

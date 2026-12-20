# FOREST WORLD — technical architecture

## Production rule

Keep game logic, presentation, content and build tooling separate. Do not grow `main.c` into a monolith. Every change must preserve a bootable ROM build and must not touch the repository's `main` branch / FOREST KILLER.

## SGDK project layout

This layout follows SGDK's generic makefile conventions: `src/` for C/assembly sources (nested source folders are supported up to two levels), `inc/` for headers, `res/` for resource definitions and source assets, and `out/` for generated build output.

```
forest-world/
├── src/
│   ├── main.c                 # startup and main loop only, after refactor
│   ├── engine/                # input, timing, state and shared runtime
│   ├── actors/                # player and enemy runtime
│   ├── gameplay/              # combat, scoring, waves and rules
│   └── levels/                # level setup and world layout
├── inc/                       # shared public headers
├── res/
│   ├── resources.res          # SGDK resource manifest (introduced with first real assets)
│   ├── graphics/              # indexed PNG sprite sheets, tiles and backgrounds
│   ├── audio/                 # Mega Drive music and sound source files
│   └── maps/                  # source maps / level data
├── docs/                      # design and technical notes
└── out/                       # generated; never hand-edit or commit
```

## Runtime boundaries

- **Engine:** frame lifecycle, input edge detection, timing, scene/state transitions.
- **Actors:** player/enemy state and movement; no HUD drawing.
- **Gameplay:** attacks, collision rules, lives, score, wave progression and drops.
- **Levels:** floor/platform/ladder geometry and spawn definitions.
- **Presentation:** sprite animation, backgrounds, HUD and effects. Presentation reads game state; it does not own gameplay rules.

## Asset pipeline

Artwork is authored as indexed PNGs at Mega Drive-compatible dimensions and palette constraints. A checked-in SGDK `.res` manifest will declare each real asset as a `SPRITE`, `IMAGE`, `TILESET`, `MAP`, `XGM` or other supported resource. SGDK ResComp generates C headers and object data during the normal build. Generated files belong in build output, not hand-maintained source.

Do not add placeholder resource declarations pointing at missing files. The first manifest is added together with validated source artwork.

## Migration sequence

1. Establish this folder and ownership layout without changing runtime behavior.
2. Move shared declarations into headers and split runtime modules while preserving the same game loop.
3. Add a real indexed-color FOREST sprite sheet and import it through ResComp; remove embedded hand-authored sprite bytes only after the imported asset builds.
4. Separate level graphics/maps and HUD presentation from gameplay.
5. Add enemy animation/AI, attack feedback, drops, waves and audio as independent modules.
6. Add automated checks for asset dimensions/palette limits and keep emulator validation as a separate release gate.

## Quality gates

- Every structural change must compile with the pinned SGDK 2.11 workflow.
- A green Actions run proves compilation only.
- Emulator compatibility and visual quality remain unverified until the ROM is actually run in a Genesis emulator.
- Never ask the user to test every intermediate build. Present a ROM only at a meaningful milestone.

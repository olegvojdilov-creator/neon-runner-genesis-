# FOREST WORLD — Project Status

## Current milestone: Production structure established (phase 1)

The first production-structure commit series is in place on branch `forest-world`. This is a safe foundation step: it does not yet claim that the prototype's runtime has been modularized.

Added:
- `docs/ARCHITECTURE.md` — module ownership, dependency boundaries, asset pipeline and migration sequence;
- `src/engine/`, `src/actors/`, `src/gameplay/`, `src/levels/` — documented module boundaries for the upcoming source split;
- `inc/` — shared-header location;
- `res/` — source-asset location and asset rules;
- updated project README to distinguish prototype status from release quality.

## Current runtime (still prototype code)

The existing `src/main.c` still contains the arena, actor updates, combat, HUD and rendering together. It has not yet been split. The first 32×32 tiger and 16×16 beetle are still embedded tile data; the arena is hand-authored tile data. No production sprite sheet or ResComp manifest has been integrated yet.

Prototype features currently present in source:
- three-floor single-screen arena and ladder positions;
- D-pad movement and A-button attack;
- two patrolling enemies;
- damage, lives, invulnerability, score and restart loop;
- first tiger poses and beetle sprite.

## Not yet implemented / not yet verified

- modular runtime source and public interfaces;
- indexed-color sprite sheets and SGDK ResComp asset import;
- finished background, enemy and HUD artwork;
- smooth ladder traversal and robust enemy platform behavior;
- attack hit effects, collectible drops, waves and difficulty progression;
- sound effects, music and title screen;
- emulator validation.

## Next engineering steps

1. Preserve the current behavior while defining shared types and interfaces in `inc/`.
2. Split the runtime into engine, actors, gameplay and levels modules; keep `main.c` as startup/frame orchestration.
3. Build and inspect the SGDK 2.11 result before moving to the indexed-PNG / ResComp pipeline.
4. Replace embedded placeholder art with actual source assets only when the resource import is validated.
5. Keep emulator validation separate from compilation status; do not ask for user testing of every intermediate ROM.

## Project separation

The original FOREST KILLER on `main` is not modified. FOREST WORLD remains isolated on `forest-world`.

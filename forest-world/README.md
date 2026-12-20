# FOREST WORLD — Sega Mega Drive / Genesis

An original arcade game for Sega Mega Drive / Genesis, built with SGDK 2.11. FOREST WORLD is separate from FOREST KILLER; development takes place on branch `forest-world`, leaving `main` untouched.

## Current prototype

The existing code is an early controller-playable arena prototype:
- three floors and ladder positions;
- D-pad movement and A-button attack;
- two patrolling enemies, damage/lives, score and restart loop;
- a 32×32 FOREST tiger sprite with six embedded poses (four-frame run cycle plus climb and kick poses).

This is not finished art or a release candidate. The arena and beetle remain prototype art; the forest now uses a separate distant background layer, but actor polish, HUD refinement, sound, music, bonuses and wave progression remain outstanding. The current eight-pose tiger set is an improved prototype pass; final imported sprite-sheet artwork and emulator visual validation remain outstanding. A successful build is not proof of emulator compatibility.

## Production structure

The project is being moved toward the standard SGDK layout:

- `src/` — runtime source; `main.c` is still the current monolithic prototype and will be split in controlled steps.
- `inc/` — shared module interfaces and types.
- `res/` — indexed PNG artwork, maps, audio sources and SGDK resource manifests.
- `docs/` — architecture and production notes.
- `out/` — generated build output only.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for module boundaries, asset pipeline and migration order. The `src/`, `inc/` and `res/` subfolder READMEs describe each area.

## Controls in the current prototype

- D-pad left/right: move
- D-pad up/down: change floor at a ladder
- A: attack
- Start: restart after game over

## Build

The workflow `.github/workflows/forest-world-build.yml` installs SGDK 2.11, builds this project and uploads `forest-world-rom` containing `rom.bin`.

## Quality gate

Every structural change must keep the SGDK build green. Emulator boot/input/visual behavior is a separate validation gate; do not label a build emulator-tested until it has actually been run in a Genesis emulator.

## Project separation

The original FOREST KILLER on `main` is not modified by FOREST WORLD.

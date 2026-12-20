# FOREST WORLD — Sega Mega Drive / Genesis

A separate arcade project for Sega Mega Drive / Genesis, built with SGDK 2.11.

## Playable prototype 02

This first implementation is a controller-playable, single-screen arena prototype:
- three floors connected by ladders;
- player movement with the D-pad;
- climb up/down at ladder positions;
- A button attacks nearby enemies;
- enemies patrol their floor and can damage the player;
- score, three lives, arena-clear and restart flow.

FOREST now uses the existing orange tiger character design as a 32×32 Mega Drive hardware sprite. Four poses are embedded as 4bpp tile data: two run frames, a climb/air pose and a Tiger Kick pose. The arena, enemies and interface still contain text placeholders; this is an integration milestone, not finished art. Falling bonuses, sound and music remain planned. Do not treat this prototype as the finished game.

## Controls

- D-pad left/right: move
- D-pad up/down: climb when standing at a ladder
- A: attack (shows the Tiger Kick pose)
- Start: restart after game over / arena clear

## Build

The GitHub Actions workflow `.github/workflows/forest-world-build.yml` installs the official SGDK 2.11 toolchain, builds this directory and uploads an artifact named `forest-world-rom` containing `rom.bin`.

## Release quality gate

A successful compilation is not the same as emulator verification. Download the Actions artifact and test it in MD.emu on Android. Confirm boot, input, ladders, attacks, enemy collisions, score and restart before calling this build emulator-tested.

## Project separation

The original FOREST KILLER remains on `main`. FOREST WORLD is developed independently on branch `forest-world`.

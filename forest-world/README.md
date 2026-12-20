# FOREST WORLD — Sega Mega Drive / Genesis

A separate arcade project for Sega Mega Drive / Genesis, built with SGDK 2.11.

## Playable prototype 01

This first implementation is a controller-playable, single-screen arena prototype:
- three floors connected by ladders;
- player movement with the D-pad;
- climb up/down at ladder positions;
- A button attacks nearby enemies;
- enemies patrol their floor and can damage the player;
- score, three lives, arena-clear and restart flow.

The current visuals use text glyphs as temporary placeholders so the first ROM can validate the game loop and controller behavior. Production pixel-art sprites, animation, falling bonuses, sound and music are planned next. Do not treat this prototype as the finished game.

## Controls

- D-pad left/right: move
- D-pad up/down: climb when standing at a ladder
- A: attack
- Start: restart after game over / arena clear

## Build

The GitHub Actions workflow `.github/workflows/forest-world-build.yml` installs the official SGDK 2.11 toolchain, builds this directory and uploads an artifact named `forest-world-rom` containing `rom.bin`.

## Release quality gate

A successful compilation is not the same as emulator verification. Download the Actions artifact and test it in MD.emu on Android. Confirm boot, input, ladders, attacks, enemy collisions, score and restart before calling this build emulator-tested.

## Project separation

The original FOREST KILLER remains on `main`. FOREST WORLD is developed independently on branch `forest-world`.

# FOREST WORLD — Sega Mega Drive / Genesis

A separate arcade project for Sega Mega Drive / Genesis, built with SGDK 2.11.

## Non-negotiable delivery target

The finished game must be a real Mega Drive ROM file (`rom.bin`) that can be downloaded to an Android device and launched in the user's Mega Drive emulator (initial compatibility target: MD.emu).

A screenshot, source-only prototype, web demo, or successful compilation without emulator testing does not count as a finished playable build.

## Game direction

An original multi-floor arcade action game inspired by the broad play structure of classic single-screen ladder/platform games such as Wani Wani World. It must use original level layouts, characters, sprites, sound and presentation.

- Hero: FOREST, the orange cartoon tiger from the separate FOREST KILLER project (unless the user later changes this).
- Playfield: one-screen arena with several walkable floors connected by ladders.
- Core loop: move between floors, fight enemies, avoid hazards, collect falling bonuses, score points and survive waves.
- Platform: Sega Mega Drive / Genesis, 320x224 display target.
- Build: official SGDK 2.11 toolchain, automated with GitHub Actions.

## Project separation

FOREST KILLER remains unchanged on `main`. This branch is the dedicated development line for FOREST WORLD. Do not copy the old side-scrolling physics, camera, stages or boss systems into this game. Reuse only verified build infrastructure and carefully selected reusable character assets where appropriate.

## Development milestones

1. **Bootable ROM:** title/placeholder screen, correct Mega Drive ROM output, verified boot in MD.emu.
2. **Playable arena:** one screen, floor platforms, ladders, player movement and jumping.
3. **Combat:** player attack, enemy behavior, hit reactions, lives and score.
4. **Bonus system:** falling pickups with collection feedback and scoring/effects.
5. **Production presentation:** final FOREST sprite animation, backgrounds, HUD, sound and music.
6. **Content and polish:** multiple enemy types, wave progression, difficulty tuning, title/game-over/restart flow.
7. **Release candidate:** clean build, regression test, emulator-tested ROM artifact and documented controls.

## Quality gate

Every milestone must produce a ROM artifact and a short test checklist. Do not mark a feature complete merely because the code compiles. Verify actual behavior in an emulator. The release candidate must be downloaded and tested in MD.emu before it is called playable.

## Current status

Project branch created from the existing repository's main branch. No FOREST WORLD gameplay code or ROM has been implemented yet.

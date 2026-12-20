# FOREST WORLD — Project Status

## Current milestone: Playable prototype 02 — first tiger sprite integration

Implemented in source:
- three-floor single-screen arena;
- first real 32×32 FOREST tiger sprite, reusing the existing project's orange/black/cream/red character palette;
- four sprite poses: two run frames, climb/air pose, and Tiger Kick pose;
- horizontal facing flip and basic run-pose animation;
- ladder locations and floor transitions;
- D-pad movement;
- A-button melee attack;
- two patrolling enemies;
- player damage, lives and invulnerability window;
- score, arena-clear and restart loop;
- separate SGDK 2.11 GitHub Actions workflow.

## Not yet implemented
- production multi-frame character sheet and refined animation timing;
- pixel-art enemy sprites;
- falling collectible bonuses;
- sound effects and music;
- title screen and polished HUD;
- multiple waves, enemy variety and difficulty progression;
- emulator validation.

## Required next action
The first text prototype build succeeded and produced `forest-world-rom` (30,902 bytes). The next build must validate the tiger sprite integration. Download the latest artifact and test boot, sprite visibility, palette, movement, facing, and kick pose in MD.emu before treating the graphics milestone as verified.

## Project separation
The original FOREST KILLER on `main` is not modified by this project.

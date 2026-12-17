# NEON RUNNER — Sega Mega Drive / Genesis

A homebrew arcade platform-action prototype for Sega Mega Drive / Genesis, written in C with SGDK.

## Current prototype

- Player movement and jumping
- A basic enemy
- Projectile firing
- Collision detection and score
- Restart after game over

This first milestone uses SGDK's text plane for a deliberately simple playable prototype. Custom 16-bit sprites, tile art, sound effects, music, scrolling levels and bosses are planned for later milestones.

## Build

1. Install SGDK and configure its environment as described in the [SGDK documentation](https://github.com/Stephane-D/SGDK/wiki/SGDK-Usage).
2. Open a terminal in the project root.
3. Run the SGDK makefile:

   ```sh
   make -f "$GDK/makefile.gen"
   ```

4. The generated ROM is normally placed in the project's `out/` directory. The exact output depends on your SGDK version and configuration.

## Controls

| Mega Drive button | Action |
| --- | --- |
| D-pad Left / Right | Move |
| D-pad Up or A | Jump |
| B or C | Fire |
| Start | Restart after game over |

## Repository layout

- `src/main.c` — game loop and prototype gameplay
- `res/README.md` — notes for future graphics/audio resources

## Status

Early prototype. It has not yet been compiled or tested on real Mega Drive hardware or in MDemo. Build and emulator testing are the next validation steps.

## License

MIT. See [LICENSE](LICENSE).

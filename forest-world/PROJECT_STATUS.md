# FOREST WORLD — Recovery Passport

- Repository: https://github.com/olegvojdilov-creator/neon-runner-genesis-
- Working branch: `forest-world`
- Project directory: `forest-world/`
- Target: Sega Mega Drive / Genesis
- Toolchain target: SGDK 2.11
- Emulator release target: Android MD.emu
- Current status: project definition committed; no game code or ROM yet.

## Keep the projects separate

- `main` remains the original FOREST KILLER side-scrolling platformer.
- `forest-world` is the new single-screen/multi-floor ladder arcade project.
- Do not overwrite or refactor FOREST KILLER to implement FOREST WORLD.

## First implementation task

Create an independent SGDK project under `forest-world/` with:
- `src/main.c`
- `res/` and `inc/` only when actual assets/headers exist
- a branch-specific GitHub Actions workflow that installs SGDK 2.11 and builds from `forest-world/`
- an artifact named `forest-world-rom` containing `rom.bin`

The first ROM milestone is a bootable title/test screen. After that, implement one playable arena with floors and ladders. Avoid importing the old scrolling camera and momentum platformer physics.

## Required validation

1. GitHub Actions build succeeds and produces a ROM.
2. Download the exact artifact from Actions.
3. Launch it in MD.emu on Android.
4. Verify boot, display, input and restart.
5. Record what was actually tested; never equate compilation with emulator compatibility.

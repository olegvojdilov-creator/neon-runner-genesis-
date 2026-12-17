# Building FOREST KILLER with SGDK

FOREST KILLER uses the official SGDK generic project makefile. The repository intentionally does not copy or vendor SGDK itself.

## Required project layout

SGDK expects the game sources under `src/`, optional headers under `inc/`, resource declarations under `res/`, and generated output under `out/`. This repository follows that layout.

## Windows

1. Install SGDK using its official setup guide: https://github.com/Stephane-D/SGDK/wiki/Setup-SGDK-basic
2. Set `GDK` to the SGDK directory in forward-slash form, for example `C:/SGDK`.
3. Set `GDK_WIN` to the same directory in Windows form, for example `C:\\SGDK`.
4. Run `build.bat` from the repository root. Add `debug` to request a debug build: `build.bat debug`.

The official SGDK makefile normally creates `out/rom.bin`.

## Environments with GNU make

If SGDK's toolchain and utilities are already on `PATH`, and `GDK` points to the SGDK installation directory, run:

```sh
make release
```

For a debug build use `make debug`; to clean generated output use `make clean`.

The wrapper delegates compilation to SGDK's own `makefile.gen`; it does not replace the SGDK build system.

## Current limitations

- The current game is still a text-rendered gameplay prototype.
- There is no `.res` file yet because no production PNG/audio assets are integrated. This is deliberate: a resource declaration must not reference files that do not exist.
- A successful ROM build has not yet been confirmed in this development environment. After building, load `out/rom.bin` in a Mega Drive emulator and validate movement, platform edges, the gap, checkpoint and Act 1 finish.
- The Act 1 finish currently displays a replay prompt. It will later become the transition into Act 2; Act 2 and the ZLOVATNIK boss are not implemented yet.

## Official SGDK references

- Usage and project structure: https://github.com/Stephane-D/SGDK/wiki/SGDK-Usage
- Basic setup: https://github.com/Stephane-D/SGDK/wiki/Setup-SGDK-basic

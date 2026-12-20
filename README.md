# FOREST KILLER — Sega Mega Drive / Genesis

An original high-speed action platformer for Sega Mega Drive / Genesis, written in C with SGDK.

## Game concept

You play as **FOREST**, a stylish orange cartoon tiger in red sneakers. Race through forests, jungles, waterfalls and ancient ruins, build momentum, jump across hazards, launch from springs, collect energy orbs, use the Claw Spin and unleash the signature speed-powered Tiger Kick.

The story satirizes a fictional propaganda-and-militarist faction. Its target is pro-war propaganda and authoritarian ideology, not people based on nationality or ethnicity.

The first zone, **Deep Green Forest**, is split into two acts. Act 1 is a traversal run with a checkpoint and Forest Gate finish. Act 2 ends with the first boss fight against **ZLOVATNIK (ЗЛОВАТНИК)**.

## Current prototype

The current SGDK source includes:
- Momentum-based horizontal movement, jumping and spring launch
- A scrolling world/camera with a ground route, raised platform and pit
- Energy Orbs, breakable Z TV bonus objects, score and lives
- Claw Spin and speed-gated Tiger Kick / Super Tiger Kick prototypes
- A moving patrol enemy, checkpoint, fall recovery and Act 1 clear/restart flow
- A colored VDP tilemap pass for sky, canopy, trunks, ground and placeholder objects
- FOREST rendered from a replacement 32×32 Mega Drive sprite set, with redesigned tiger silhouette and run, airborne and kick poses

The ROM has been built successfully with SGDK 2.11 and has been launched in MD.emu, as shown in the user's gameplay recording. The recording visibly demonstrates the game booting, FOREST on screen, movement, jumping, scrolling scenery, the raised platform and the pit. It does **not** by itself verify every collision, enemy interaction, checkpoint/recovery or the Act 1 finish. Those still need focused playtesting.

The current graphics are a first-pass tile/sprite prototype, not final production art. The separate 256×128 approved FOREST sheet (eight 64×64 poses) still needs to be added to the repository, inspected, split/composited within Mega Drive hardware limits and integrated through the SGDK resource pipeline. Do not claim that production sprite integration is complete.

## First campaign plan

Six original zones are planned:
1. Deep Green Forest
2. Crystal Waterfall
3. Dark Jungle
4. Ancient Temple
5. Ember Mountain
6. Ironwood Fortress

See [the full design direction](docs/DESIGN.md), [the first level blueprint](docs/FIRST_LEVEL.md), and [FOREST's sprite production specification](docs/DRIVER_SPRITE_SPEC.md).

## Build

1. Install SGDK and configure `GDK` (and on Windows, `GDK_WIN`) as described in the [SGDK setup guide](https://github.com/Stephane-D/SGDK/wiki/Setup-SGDK-basic).
2. Open a terminal in the project root.
3. On Windows, run `build.bat`. On an environment with GNU make and the SGDK tools on `PATH`, run `make release`.
4. For a debug build use `build.bat debug` or `make debug`. The SGDK build normally creates `out/rom.bin`.

See [docs/BUILDING.md](docs/BUILDING.md) for setup details.

## Controls

| Mega Drive button | Action |
| --- | --- |
| D-pad Left / Right | Accelerate left / right |
| D-pad Up or A | Jump |
| B or C | Claw Spin |
| Down + B while grounded and moving fast | Tiger Kick / Super Tiger Kick |
| Start | Restart after game over or Act 1 clear |

## Repository layout

- `src/main.c` — current movement, rendering and combat prototype
- `docs/DESIGN.md` — game identity and campaign direction
- `docs/OPENING_SEQUENCE.md` — approved animated title/loading sequence
- `docs/FIRST_LEVEL.md` — Deep Green Forest Act 1 blueprint
- `docs/DRIVER_SPRITE_SPEC.md` — production sprite sheet specification
- `docs/SGDK_ASSET_PIPELINE.md` — SGDK sprite, tilemap and scrolling integration plan
- `docs/BUILDING.md` — build setup and SGDK commands

## Status

A successful SGDK 2.11 ROM build exists, and the user has confirmed the ROM boots in MD.emu. The immediate graphics milestone is to build and inspect the replacement FOREST sprite in MD.emu, then refine native-scale readability and expand the animation set. Preserve the existing movement, ladder behavior and established character palette while doing so. Act 2 and the ZLOVATNIK boss are not implemented yet.

## License

MIT. See [LICENSE](LICENSE).

# FOREST KILLER — Sega Mega Drive / Genesis

An original high-speed action platformer for Sega Mega Drive / Genesis, written in C with SGDK.

## Game concept

You play as **FOREST**, a stylish orange cartoon tiger in red sneakers. Race through forests, jungles, waterfalls and ancient ruins, build momentum, jump across hazards, launch from springs, collect energy orbs, use the Claw Spin and unleash the signature speed-powered Tiger Kick.

The story satirizes a fictional propaganda-and-militarist faction, including vatnik- and Z-themed caricature enemies. Its target is pro-war propaganda and authoritarian ideology, not people based on nationality or ethnicity.

The first zone, **Deep Green Forest**, is split into two acts: **Act 1** is a traversal run with a checkpoint and Forest Gate finish; **Act 2** is a second traversal section that ends with the first boss fight against **ZLOVATNIK (ЗЛОВАТНИК)**. The boss is the finale of Act 2, not Act 1.

ZLOVATNIK is based directly on the supplied reference: a battered gray quilted cotton-mattress character with patches, tears, mismatched eyes, a red nose and a grumpy expression. Preserve this silhouette and personality when creating the original 16-bit boss sprite; do not redesign it as a generic robot or creature.

The design takes broad inspiration from classic 16-bit mascot platformers: momentum-based movement, branching routes, secrets, collectibles, stage themes and memorable bosses. All characters, art, music, enemies, layouts and branding are original to FOREST KILLER.

The second planned boss concept is **ЗЛОЙ СОЛОВЕЙ**, a sinister human-form propagandist/showman who uses small VATANCHIK-like minions as part of his attacks. His final design and encounter are still to be specified. Frequent breakable CRT **Z TVs** are also planned as bonus monitors throughout the stages.

## Current prototype

The C prototype currently contains:
- Acceleration, momentum and friction
- Jumping and a spring launcher
- Energy orb collectibles and score
- A timed close-range Claw Spin attack
- A speed-gated Tiger Kick prototype (`Down + B` while grounded and moving fast)
- A stronger Super Tiger Kick at maximum run speed, with hit rebound and miss slowdown
- A moving enemy and lives/restart logic

Tiger Kick now has an initial gameplay prototype, but it is not yet visually animated or playtested. The current prototype still draws text placeholders. It is not yet a finished scrolling platformer and has not been compiled or tested in an emulator.

## First campaign plan

Six original zones are planned, with two acts per zone. The first zone follows this structure: Act 1 traversal and finish, then Act 2 traversal and boss finale:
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

See [docs/BUILDING.md](docs/BUILDING.md) for the full setup and validation notes.

## Controls

| Mega Drive button | Action |
| --- | --- |
| D-pad Left / Right | Accelerate left / right |
| D-pad Up or A | Jump |
| B or C | Claw Spin |
| Down + B while grounded and moving fast | Tiger Kick / Super Tiger Kick |
| Start | Restart after game over |

## Repository layout

- `src/main.c` — current movement and combat prototype
- `res/` — SGDK graphics/audio resources (not integrated yet)
- `docs/DESIGN.md` — game identity and campaign direction
- `docs/OPENING_SEQUENCE.md` — approved animated title/loading sequence
- `docs/FIRST_LEVEL.md` — Deep Green Forest Act 1 blueprint
- `docs/DRIVER_SPRITE_SPEC.md` — production sprite sheet specification
- `docs/SGDK_ASSET_PIPELINE.md` — SGDK sprite, tilemap and scrolling integration plan
- `docs/BUILDING.md` — build setup and SGDK commands

## Status

Early prototype. SGDK build entry points and setup instructions are now in the repository, but no validated ROM has been produced yet. The immediate milestone is to build with an installed SGDK toolchain and validate Act 1 in an emulator. After that: replace text rendering with a reusable tilemap/sprite foundation, then implement the Act 1-to-Act 2 transition and ZLOVATNIK boss finale.

## License

MIT. See [LICENSE](LICENSE).

# FOREST KILLER — Project Status & Recovery Passport

Last updated: 2026-12-17
Repository: https://github.com/olegvojdilov-creator/neon-runner-genesis-
Default branch: main
Target: Sega Mega Drive / Genesis, C + SGDK

## How to resume after losing the chat

1. Open a new ChatGPT conversation.
2. Share this repository URL: https://github.com/olegvojdilov-creator/neon-runner-genesis-
3. Ask the assistant to read this file (PROJECT_STATUS.md), then inspect the current source files before making changes.
4. Continue from "Next implementation step" below.
5. Treat GitHub as the source of truth. Do not rely on old chat summaries over the current repository.

## Game identity and approved direction

- Title: FOREST KILLER.
- Hero: FOREST, a stylish orange cartoon tiger with black stripes, white muzzle/chest, expressive eyes/forelock, white gloves, red sneakers and striped tail. Preserve the user-approved reference design.
- Platform/feel: original 16-bit Mega Drive high-speed action platformer, inspired by broad genre principles of classic mascot platformers, not copied characters, art, music, layouts or branding.
- First zone: Deep Green Forest, split into two acts: Act 1 is traversal with a checkpoint and Forest Gate finish; Act 2 is traversal ending in the first boss fight against ZLOVATNIK.
- Planned zones: Crystal Waterfall, Dark Jungle, Ancient Temple, Ember Mountain, Ironwood Fortress.
- Satire targets fictional propaganda, militarism and authoritarian ideology, not nationality or ethnicity.

## Approved gameplay

- Momentum-based Tiger Dash: acceleration, braking and inertia.
- Jump with limited air control (air control still needs implementation/tuning).
- Spring launch.
- Claw Spin.
- Tiger Kick: Down + B while grounded and moving fast; stronger Super Tiger Kick at higher speed. Hit rebounds and preserves momentum; a miss costs speed. Current code is only an early text prototype, not playtested.
- Energy Orbs.
- Frequent breakable CRT bonus monitors marked with a large Z ("Z TVs").
- First approved small enemy trio: VATANCHIK, VATNY KOLOBOK, PROPAGANDA HORN (РУПОР ПРОПАГАНДЫ).
- First boss: ZLOVATNIK (ЗЛОВАТНИК), the finale of Deep Green Forest Act 2, faithful to the supplied old gray quilted mattress reference. Its proposed attacks and three-hit structure are not finalized.
- Second boss concept: ЗЛОЙ СОЛОВЕЙ, fictional human-form propagandist/showman using small vatnik-like minions; exact encounter is not finalized.
- Approved opening sequence: FOREST KILLER logo, drink filling a glass, LOADING, FOREST rushes in and Tiger Kicks the glass, pixel fragments, victory pose and PRESS START. Short and skippable; defer implementation until core gameplay works.

## Current implementation — facts from repository

### src/main.c
- SGDK C source with a first colored VDP tilemap pass and a 32×32 embedded FOREST hardware sprite.
- Horizontal position/velocity use 8.8 fixed-point pixels, with separate ground/air acceleration, reverse-input braking, friction and a 6 px/frame speed cap.
- Vertical position/velocity now also use 8.8 fixed-point pixels. Gravity is 0.1875 px/frame²; jump launch is -5 px/frame and spring launch is -6 px/frame. Platform and floor landings use descending surface-crossing checks; leaving the raised platform starts a fall.
- Claw Spin timer and speed-gated Tiger Kick prototype.
- One moving placeholder enemy, score/lives and restart.
- Energy Orb collection.
- Eight Z TV objects at world columns 6, 16, 27, 35, 48, 63, 82 and 104; their current hit checks still use coarse proximity windows, not full sprite hitboxes.
- Twelve Energy Orb positions distributed along the test route.
- World-space horizontal player/object positions and a camera offset that follows the player after a lead distance.
- Test route length is 120 character columns.
- The tilemap draws a blue sky, green canopy, tree trunks, grass/soil, raised platform, gap and placeholder object tiles. FOREST is drawn as a 32×32 hardware sprite with four embedded poses.
- One raised platform spans world columns 42–54 at row 18. A ground gap spans columns 68–75; falling below the safety threshold costs a life.
- A checkpoint at world column 60 activates when FOREST reaches it while grounded. A fall respawns FOREST at the checkpoint and resets the patrol enemy; lives are deducted.
- Act 1 Forest Gate is at world column 116. Reaching it while grounded displays an ACT 1 CLEAR / PRESS START placeholder. Act 2 and the ZLOVATNIK boss finale are not implemented.
- The approved 256×128 production FOREST sheet (eight 64×64 poses) is not integrated into the ROM. The embedded 32×32 sprite remains placeholder-quality art.

### Documentation
- docs/DESIGN.md — game direction and campaign.
- docs/FIRST_LEVEL.md — Deep Green Forest Act 1 blueprint and playable-slice checklist.
- docs/DRIVER_SPRITE_SPEC.md — FOREST sprite production specification (filename is historical; hero name is FOREST).
- docs/SGDK_ASSET_PIPELINE.md — intended asset integration path; verify API signatures against the actual SGDK version before coding against it.
- docs/ENEMY_ROSTER.md — approved enemy trio and Z TV.
- docs/BOSS_ZLOVATNIK.md — first boss concept, with open design decisions.
- docs/OPENING_SEQUENCE.md — approved opening sequence and production checklist.
- README.md — project overview/build notes.

## Technical limitations and warnings

- A first SGDK ROM has now been successfully compiled in GitHub Actions (SGDK v2.11) and uploaded as the `forest-killer-rom` artifact. This confirms compilation and ROM packaging for the current text-rendered prototype.
- The ROM has NOT yet been boot-tested in MDemo or another Mega Drive emulator; compatibility and gameplay behavior remain unverified.
- The assistant's local environment still lacks `GDK` and `m68k-elf-gcc`, so builds are performed by the repository's Windows GitHub Actions workflow.
- There is still no `.res` resource file because production assets are not integrated yet.
- The current camera is a text-prototype camera, not a VDP tilemap scrolling implementation.
- Current collisions are coarse cell/proximity checks, not proper sprite hitboxes.
- Do not claim features are complete until compiled and tested.
- Avoid adding resource declarations that point to nonexistent art files.
- Keep writes to the same GitHub file sequential; fetch the latest SHA before updating.

## Last known source commits

- src/main.c scrolling-camera/world-coordinate foundation: dfc5c0ba6a8c36ad66844ab7caa1a8e760dca464
- docs/FIRST_LEVEL.md camera status note: 6c6ce8e634e3dd8a2b7c4f5a01a57e18f5a36565
- Earlier Z TV code: 8269ad2dd9c01a2203fb9191ac52ed23e20cb79d
- Earlier first-level Z monitor placement note: 735abba568194c738a38e7c0fa200bde15b9347d

## Next implementation step

Set up an SGDK-enabled build environment, then build and boot the current Act 1 prototype. Test/tune the checkpoint, gap, platform edge/fall behavior, physics and Act 1 finish/transition flow in an emulator. After that, build Act 2 and the ZLOVATNIK boss finale. Only then replace text rendering with SGDK tilemaps/sprites.

## Minimum playable slice acceptance criteria

- Scrolling camera following FOREST.
- Continuous ground plus at least one raised platform and one gap.
- Acceleration, braking, jump and spring launch.
- One collectible type and visible counter.
- One enemy with clear hit response and a safe Tiger Kick test opportunity.
- Checkpoint, stage-clear trigger and restart without emulator reset.
- SGDK build succeeds and ROM boots in an emulator before calling the slice playable.


## SGDK build scaffolding update

- Added a root `Makefile` wrapper that delegates release/debug/clean targets to SGDK's official `makefile.gen` when `GDK` is configured.
- Added `build.bat` for the official Windows SGDK environment using `GDK` and `GDK_WIN`.
- Added `docs/BUILDING.md` and updated README build instructions.
- These files follow the official SGDK project layout and usage guide. This is build scaffolding only: the current environment still lacks SGDK, so no compilation or ROM validation has occurred.
- No `.res` file was added because the project has no integrated production image/audio assets yet; avoid broken resource references.
- First automated build is now successful; next: download the artifact and boot it in MDemo or another Mega Drive emulator. Record any black screen, crash, input, or display issues before graphical conversion.


## Automated SGDK build workflow

- Added `.github/workflows/build.yml` (commit `1786b70e448f027e56931816364ca0afbd03abbb`).
- The workflow runs on pushes and pull requests to `main`, and can also be started manually.
- It downloads the verified official SGDK v2.11 Windows archive (`sgdk211.7z`), installs Java 17, extracts SGDK, invokes the official `makefile.gen`, checks for `out/rom.bin`, and uploads the ROM as a 14-day Actions artifact.
- The archive URL and asset name were confirmed from the official SGDK GitHub release metadata.
- Workflow creation is complete, but a successful build is NOT yet confirmed. The first Actions run must be inspected; archive extraction, SGDK setup, or C compiler errors may still need fixes.
- Current code remains a text-rendered prototype. A successful ROM build would prove compilation/packaging, not gameplay correctness or emulator compatibility.


## First successful ROM build

- GitHub Actions run: https://github.com/olegvojdilov-creator/neon-runner-genesis-/actions/runs/49999789377
- Result: success. SGDK v2.11 archive extraction, Java setup, 68000 C compilation, linking, ROM binary generation, checksum/size processing, and artifact upload all completed successfully.
- Artifact: `forest-killer-rom` (contains `out/rom.bin`), 33,236 bytes uploaded.
- Artifact download page: https://github.com/olegvojdilov-creator/neon-runner-genesis-/actions/runs/49999789377
- This is a genuine Mega Drive ROM build, but emulator boot and gameplay have not yet been verified.
- Current presentation is still text-mode placeholder rendering, not the final FOREST sprite/tilemap art.


## First colored graphics prototype

- Replaced the text-only playfield in `src/main.c` with a first VDP tilemap pass using SGDK tile attributes and Mega Drive CRAM colors.
- Added a blue sky, layered green canopy, tree trunks, grass/soil ground, the existing pit and raised platform, plus colored placeholder tiles for FOREST, the patrol enemy, energy orbs, Z televisions and the spring.
- Moved the compact score/lives HUD to BG_B; removed the PAD/X/VX diagnostics from the visible gameplay screen.
- This is deliberately a coarse first graphics pass built from solid 8x8 color tiles, not the final detailed sprite art or production tileset. Next visual pass should replace the blocky character/object tiles with original pixel-art tiles and hardware sprites.
- Build verification is running through GitHub Actions for commit `5133f5c9049dc037385668fe3ea2d799a9433686`.


## First connected FOREST hardware sprite

- Added a 32×32 4bpp pixel-art tiger sprite as 16 embedded tiles in `src/main.c`.
- Loads the character tiles into VRAM separately from the BG tile set and draws FOREST through the Mega Drive hardware sprite table (`VDP_setSprite` / `VDP_updateSprites`).
- Character screen position follows world position and camera offset; horizontal flip follows movement direction.
- This replaces the previous four-tile player marker. It is a first single-pose integration test, not yet the full approved 8-frame spritesheet or running/jump/kick animation.
- Build verification is triggered by this commit; emulator appearance and sprite palette still require user-side verification.


## FOREST frame animation pass

- Replaced the single 32×32 hardware sprite with four 32×32 frames stored consecutively in VRAM.
- Added frame selection in the render loop: four-frame run cycle while grounded and moving, airborne pose while jumping/falling, and a distinct kick pose during TIGER KICK.
- Run cadence advances from the main VBlank-driven game loop (five rendered game frames per animation frame), not emulator wall-clock time.
- Horizontal flip remains tied to movement direction.
- This is an initial animation integration pass. It must be visually checked in Sega MD Emu; the current frame artwork is a rough lower-body gait variation, not final production-quality animation.


## Emulator verification update — 2026-12-17

The user supplied a 28-second gameplay recording captured in MD.emu and confirmed that the prototype has been tested. The recording visibly supports these observations:
- The ROM boots and displays the colored playfield.
- FOREST is visible as a hardware sprite.
- Horizontal movement and jumping are demonstrated.
- The camera/scene scrolls as the character progresses.
- A raised platform and a ground pit are present in the visible route.
- Energy Orb / object markers are visible.

This is evidence of a successful boot and a basic movement/visual smoke test, not a complete gameplay acceptance test. The recording does not establish that checkpoint activation and respawn, enemy damage/attack hit logic, all Z TV interactions, the spring, or the Act 1 finish have been tested successfully. Ask for focused results before marking those checks complete.

### Current source supersedes older notes above

The current `src/main.c` is no longer text-rendered: it contains a first colored VDP tilemap pass and a 32×32 embedded FOREST hardware sprite with four initial animation frames (run cycle, airborne pose and kick pose). Older statements in this file describing text-only rendering and an unbooted ROM are historical notes and are superseded by this update.

The separate approved production sheet `forest_character_spritesheet_md.png` is documented as 256×128, eight 64×64 poses, 15 visible colors plus transparency. It has not yet been integrated into the ROM. A 64×64 pose cannot be treated as one Mega Drive hardware sprite; plan a 2×2 composition of 32×32 sprites or a tested downscaled alternative.

### Next implementation step

1. Run focused MD.emu tests for spring launch, checkpoint activation and fall respawn, enemy contact and attack response, Z TV break conditions, and the Forest Gate / Act 1 clear-restart flow.
2. Record any reproducible defects before changing physics.
3. Add and inspect the approved production FOREST sheet in the repository; verify frame alignment and palette, then integrate it using SGDK-compatible resources or a hardware-limit-aware composite.
4. Polish the tilemap and stage scenery after the player sprite integration is stable.
5. Implement Act 2 and the ZLOVATNIK boss only after Act 1 behavior is reliable.

The README was refreshed to remove outdated claims that the ROM has not been built or booted.

## Sprite animation correction — 2026-12-17

A source review found that the four embedded 32×32 frames had distinct intended roles: frames 0–1 are the available run poses, frame 2 is airborne, and frame 3 is the Tiger Kick extension. The run-cycle selector previously iterated through all four frames, unintentionally showing the airborne and kick poses during ordinary running.

The selector now alternates only between frames 0 and 1. The source comments were corrected to describe the actual pose allocation. This is a targeted animation-state fix; it does not create new artwork or change physics. It has been committed but still requires a successful SGDK build and a visual check in MD.emu.

Commit: aa9fcd63aae1b7033156fbdfcc75f10486156822


## Latest implementation note — 2026-12-17

- `src/main.c` commit `1937cef1f878ed93655dfea1cb30fbd874e872f1` introduced fixed-point horizontal position/velocity and separate ground/air acceleration, braking and friction. Follow-up commit `0ddb0fa3f48cd5e0979a10e6bf7265d6ab714e1b` corrected fixed-point Tiger Kick thresholds and checkpoint respawn coordinates.
- This is a focused first physics pass, not a complete Sonic-style physics port. Vertical movement, platform/gap collision and enemy/object hit detection still use coarse row/column or proximity checks. The change must pass GitHub Actions and be tested in MD.emu before it is treated as verified.


## Vertical fixed-point physics pass — 2026-12-17

- Commit `fbbae9b5a7ef4df132e83a2da324889ae18d1ad5` converted the player vertical position and velocity to 8.8 fixed-point world pixels.
- Commit `388397cbb2dedd4e05d7d25cc05e48bda3fad42f` corrected the remaining enemy/attack vertical thresholds to use pixel-space units.
- Gravity, jump launch and spring launch are now tuned in pixel units. Landing on the raised platform and main floor uses descending surface-crossing tests; platform-edge departure, gap fall and ceiling clamp use the same coordinate system.
- Rendering, respawn, orb collection, Z TV interactions and enemy checks were updated for the new vertical units.
- This is source-level implementation only until the new ROM is built and tested in MD.emu. In particular, jump height, spring height, platform landing, gap recovery, enemy hit timing and the visual sprite baseline need emulator validation. Enemy/object checks remain approximate proximity tests, not complete hitboxes.


### Vertical physics build verification

- Source commit: `388397cbb2dedd4e05d7d25cc05e48bda3fad42f`.
- GitHub Actions run #31: https://github.com/olegvojdilov-creator/neon-runner-genesis-/actions/runs/50015098050
- Result: success. SGDK v2.11 setup, C compilation/linking, ROM generation and artifact upload all passed.
- Artifact: `forest-killer-rom`, 34,251 bytes; artifact ID `17095514886`; expires 2026-12-31.
- This verifies that the new source compiles and packages into a ROM. It does not verify jump feel, spring height, landing, collisions or emulator behavior; those still need a focused MD.emu test.


## Hitbox and damage implementation — 2026-12-17

- Source commit `33a47f3aab8d449ecd347a791de38adf1476aab3` adds world-pixel AABB hitboxes for FOREST, the patrol enemy, Energy Orbs and Z TVs. Tiger Kick uses a forward attack box; Claw Spin expands the player box. Enemy contact now uses body-box overlap, and successful attacks reset the placeholder patrol and award score.
- Player damage now grants 90 frames of temporary invulnerability with sprite blinking, preventing repeated damage during the recovery window.
- Follow-up source commit `d09cd0474889736c5959ea700a898fe416b06b10` corrects the main-floor landing anchor. The floor surface is at row `FLOOR_ROW - 1`; because `player.y` is the feet anchor and the sprite bottom is `y + 8`, the grounded anchor remains `PLAYER_ROW * 8`. The raised platform surface uses `PLATFORM_ROW * 8 - 8`.
- GitHub Actions run #34 for the hitbox commit completed successfully: https://github.com/olegvojdilov-creator/neon-runner-genesis-/actions/runs/50016494480
- The floor-anchor correction is a separate commit and its own build must be checked. Hitbox geometry and damage timing still require focused MD.emu gameplay tests; compile success alone does not establish correct in-game behavior.

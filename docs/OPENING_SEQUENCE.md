# FOREST KILLER — Approved Opening Sequence

## Purpose

Create a memorable animated title/loading screen that introduces FOREST and the game's signature speed-powered impact in a short, humorous pixel-art vignette.

## Approved sequence

1. The original **FOREST KILLER** logo/title appears.
2. A clear drink pours into a glass. Animate the rising liquid level, a few bubbles and glass highlights.
3. Show **LOADING...** while the glass fills.
4. FOREST rushes in from off-screen.
5. FOREST launches a powerful **Tiger Kick** and smashes the glass.
6. The glass breaks into chunky pixel-art fragments; a stylized splash accompanies the impact.
7. FOREST lands in a confident pose. Display **PRESS START**.

## Interaction and timing

- The scene should be short, punchy and skippable; never force a long wait after loading is complete.
- If loading completes early, the scene may pause briefly at a ready state. Pressing Start can trigger or skip directly to the smash/ready state.
- If the game is ready before the pour finishes, allow Start to advance the sequence rather than delaying gameplay.
- Keep the impact readable: wind-up, kick, glass break, splash, landing pose.

## Art and technical direction

- Original Mega Drive/Genesis-era pixel art, animation and sound effects.
- Use the approved FOREST character design: orange tiger, black stripes, white muzzle/chest, white gloves, red sneakers and striped tail.
- The drink/glass gag is stylized cartoon imagery, not realistic breakage or injury.
- Build the animation from hardware-friendly sprite/tile assets and a limited palette; avoid assuming the final asset dimensions until the sprite and tile budgets are established.
- This document specifies the approved concept, not a completed implementation. The sequence still needs original production assets, timing, SGDK integration and emulator testing.

## Asset breakdown and implementation checklist

The concept sheet groups the required art, but it is a visual reference only—not a ROM-ready sprite sheet. Before SGDK integration, redraw/rebuild each element as clean, separately exportable frames with consistent canvas sizes, transparent backgrounds where appropriate, tile-aligned dimensions, and a documented palette.

### Character animation groups
- Run cycle: 4–6 distinct poses, loopable.
- Tiger Kick: anticipation, launch, extended-leg impact pose, follow-through.
- Landing: impact/crouch and recovery.
- Victory: one clear, readable pose for the PRESS START screen.

Preserve the approved FOREST model: orange fur, black tiger stripes, white muzzle and chest, expressive eyes/forelock, white gloves, red sneakers and striped tail. The generated concept sheet is not authoritative if any details drift from this model.

### Props and effects
- Glass fill: empty, low, medium and full liquid states.
- Glass break: intact, first crack/impact, separated shards and settling fragments.
- Splash: a small set of reusable splash frames.
- Separate stump, bottle and glass object graphics.
- Forest sunset background split into independently scrollable parallax layers.

### UI graphics
- Original FOREST KILLER title treatment.
- LOADING... indicator.
- PRESS START prompt with a simple blink animation.

### Technical production gates
1. Establish the target SGDK version, screen layout and sprite/tile budgets.
2. Create clean source artwork and export individual frames; do not slice the current concept collage directly into game assets.
3. Quantize colors to a hardware-compatible palette and check tile usage.
4. Implement a small asset test scene in SGDK before building the full title sequence.
5. Verify frame timing, sprite limits, palette changes and loading/skip behavior in an emulator.
6. Only mark the sequence complete after a ROM build and emulator test.


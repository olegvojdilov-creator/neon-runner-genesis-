# FOREST KILLER — First Level Blueprint

## Deep Green Forest — Act 1

**Purpose:** teach the player the controls, establish FOREST's personality, and let the player discover the difference between a safe route and a fast route.

### Stage flow

1. **Canopy Run** — safe ground, long straightaway and gentle slopes for acceleration.
2. **Root Hops** — low roots and a wide gap teach jumping without demanding precision.
3. **Spring Fork** — a spring launches FOREST to an upper path with extra Energy Orbs; the lower path remains safe.
4. **Patrol Clearing** — introduce one slow patrol enemy on a long, unobstructed approach. First show that Claw Spin works at ordinary speed; then place a second safe opportunity where the player can build speed and learn Tiger Kick. The enemy's hit reaction must clearly communicate the stronger kick.
5. **Z Monitor Row** — place several breakable CRT televisions marked with a bold Z. Put one on the main path, one on a raised/alternate route and one near a small collectible trail. Breaking them with Claw Spin or Tiger Kick gives clear feedback and a score reward; later variants may contain shield, extra-life or speed pickups.
6. **Hidden Hollow** — an optional side route contains a Wild Token and a short platform challenge.
7. **Waterway Dash** — a flowing downhill section rewards keeping momentum.
8. **Forest Gate** — checkpoint and a short stage-clear run, ending with a clear goal marker.

### First-act design rules

- Every new mechanic gets a safe introduction before it is combined with hazards.
- The critical path must be completable without collecting optional items.
- Upper routes are faster but require confident jumping; lower routes are safer and more exploratory.
- Avoid blind jumps and hazards hidden by foreground decoration.
- Place a checkpoint before the final challenge.
- Keep the first enemy encounter simple: one enemy, one obvious attack opportunity.

### Minimum playable slice

The first real level is ready for an internal playtest when it has:
- a scrolling camera following FOREST
- ground collision and at least one raised platform
- acceleration, braking, jumping and spring launch
- one collectible type with a visible counter
- one enemy with a readable hit response, including a safe opportunity to test the speed-gated Tiger Kick
- a checkpoint and a stage-clear trigger
- a restart flow that does not require resetting the emulator

## Current prototype layout implementation

The code prototype uses world-space horizontal positions and a camera offset that follows FOREST after a short lead distance. The test route is extended to 120 character columns, with collectible orbs and Z TVs distributed beyond the initial screen. A first raised platform spans world columns 42–54 at text row 18; the player can land on it while descending from above. A first ground gap spans world columns 68–75: the floor is not drawn there, and falling too far into it costs a life. A checkpoint marker sits at world column 60; reaching it while grounded activates it, and later falls respawn FOREST there instead of at the level start. The patrol enemy is reset to its starting position after a fall. This remains a text-rendered prototype: reaching the Forest Gate at world column 116 while grounded triggers a LEVEL CLEAR screen with a Start-to-replay prompt. Proper tilemap rendering and emulator validation are still outstanding.

## Build and validation checklist

- [ ] SGDK project builds without compiler errors.
- [ ] ROM boots in an emulator.
- [ ] Controller input works as documented.
- [ ] FOREST cannot fall through solid ground.
- [ ] Jump and spring arcs are consistent at 50/60 Hz.
- [ ] Camera does not reveal uninitialized map data.
- [ ] Collectibles cannot be collected repeatedly.
- [ ] Damage, checkpoint and stage-clear behavior are deterministic (implemented but still needs emulator testing).
- [ ] No borrowed copyrighted art, music or level layouts are present.

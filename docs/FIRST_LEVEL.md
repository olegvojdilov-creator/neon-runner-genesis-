# FOREST KILLER — First Zone Blueprint

## Deep Green Forest — Act 1: Traversal

**Purpose:** teach the player the controls, establish FOREST's personality, and let the player discover the difference between a safe route and a fast route. Act 1 is traversal only: checkpoint, then finish at the Forest Gate. No boss appears in this act.

### Stage flow

1. **Canopy Run** — safe ground, long straightaway and gentle slopes for acceleration.
2. **Root Hops** — low roots and a wide gap teach jumping without demanding precision.
3. **Spring Fork** — a spring launches FOREST to an upper path with extra Energy Orbs; the lower path remains safe.
4. **Patrol Clearing** — introduce one slow patrol enemy on a long, unobstructed approach. First show that Claw Spin works at ordinary speed; then place a second safe opportunity where the player can build speed and learn Tiger Kick. The enemy's hit reaction must clearly communicate the stronger kick.
5. **Z Monitor Row** — place several breakable CRT televisions marked with a bold Z. Put one on the main path, one on a raised/alternate route and one near a small collectible trail. Breaking them with Claw Spin or Tiger Kick gives clear feedback and a score reward; later variants may contain shield, extra-life or speed pickups.
6. **Hidden Hollow** — an optional side route contains a Wild Token and a short platform challenge.
7. **Waterway Dash** — a flowing downhill section rewards keeping momentum.
8. **Forest Gate** — the checkpoint comes before the final approach; reaching the gate completes Act 1 and leads into Act 2.

### Act 1 design rules

- Every new mechanic gets a safe introduction before it is combined with hazards.
- The critical path must be completable without collecting optional items.
- Upper routes are faster but require confident jumping; lower routes are safer and more exploratory.
- Avoid blind jumps and hazards hidden by foreground decoration.
- Place a checkpoint before the final challenge.
- Keep the first enemy encounter simple: one enemy, one obvious attack opportunity.

### Minimum playable Act 1 slice

Act 1 is ready for an internal playtest when it has:
- a scrolling camera following FOREST
- ground collision and at least one raised platform
- acceleration, braking, jumping and spring launch
- one collectible type with a visible counter
- one enemy with a readable hit response, including a safe opportunity to test the speed-gated Tiger Kick
- a checkpoint and a stage-clear trigger
- a restart flow that does not require resetting the emulator

## Act 1 current prototype layout implementation

The current SGDK prototype uses world-space horizontal positions and a camera offset that follows FOREST after a short lead distance. The test route is 120 character columns long, with collectible orbs and Z TVs distributed beyond the initial screen. A raised platform spans world columns 42–54 at tile row 18; a ground gap spans columns 68–75; a checkpoint sits at column 60; and the Forest Gate at column 116 triggers the Act 1 clear/replay screen. The current rendering pass uses a colored VDP tilemap for the sky, canopy, trunks and ground, plus an embedded 32×32 Mega Drive hardware-sprite version of FOREST with initial run, airborne and kick poses. A successful ROM has been launched in MD.emu and shown to boot, display FOREST, accept movement/jump input and scroll the scenery. That demonstration does not yet verify all collision edges, collectibles, enemy combat, checkpoint recovery or the Act 1 finish.

## Act 1 build and validation checklist

- [ ] SGDK project builds without compiler errors.
- [ ] ROM boots in an emulator.
- [ ] Controller input works as documented.
- [ ] FOREST cannot fall through solid ground.
- [ ] Jump and spring arcs are consistent at 50/60 Hz.
- [ ] Camera does not reveal uninitialized map data during the full route.
- [ ] Collectibles cannot be collected repeatedly.
- [ ] Damage, checkpoint and stage-clear behavior are deterministic under focused emulator testing.
- [ ] No borrowed copyrighted art, music or level layouts are present.
- [ ] Replace the embedded 32×32 placeholder character art with the approved 256×128 FOREST sheet after validating its frame alignment and hardware-sprite composition.


## Deep Green Forest — Act 2: ZLOVATNIK boss finale

Act 2 is the second half of the same zone. It contains a traversal section and ends in a dedicated boss arena with the first boss, **ZLOVATNIK (ЗЛОВАТНИК)**. This is not a separate zone. Reuse and remix movement hazards and enemy types introduced in Act 1, then build tension toward the boss.

The boss's approved visual identity is documented in [BOSS_ZLOVATNIK.md](BOSS_ZLOVATNIK.md). Exact attacks, phases, arena layout, damage rules and the transition onward remain design tasks; proposed mechanics are not final until implemented and tested.

**Progression rule:** Act 1 ends at the Forest Gate; Act 2 ends after defeating ZLOVATNIK.

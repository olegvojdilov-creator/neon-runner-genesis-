# First Boss: ZLOVATNIK (ЗЛОВАТНИК)

## Status

First boss concept for FOREST KILLER. The supplied reference image is the visual source of truth. This document proposes a first playable encounter; attack timings and balance are not final until tested.

## Visual identity

Keep the recognizable design from the reference:
- an old, gray, quilted cotton mattress body
- worn fabric, stitched patches, holes and loose cotton
- mismatched gray and purple eyes
- a red nose and a permanently grumpy expression
- a bulky padded lower body and oversized feet

Translate the reference into readable 16-bit Mega Drive pixel art. Do not redesign ZLOVATNIK as a robot, a generic beast, or a clean modern mattress. His humor comes from looking like a battered old cotton mattress that has somehow become a boss.

## Placement

**Proposed placement:** the end of Deep Green Forest, Act 2. Act 1 remains the introductory movement stage. Act 2 can build toward the boss arena and teach the player to read his attacks.

This placement is a proposal, not a locked level decision.

## Encounter goals

- Make the first boss understandable on the first attempt.
- Reward movement, timing and the signature Tiger Kick.
- Keep the fight energetic and arcade-like.
- Make the boss funny and memorable without relying on long dialogue or cutscenes.

## Arena

A wide, flat forest clearing with solid ground, enough room to run up speed, and no lethal pit on the critical path. Keep the background visually quieter than the boss so his attack poses remain readable.

## Proposed attack set

1. **Mattress Slam** — ZLOVATNIK raises his padded body, pauses briefly, then belly-flops onto the floor. A visible ground ripple travels outward. The player jumps over the ripple.
2. **Stuffing Roll** — he curls into a lumpy roll and moves across the arena. The player jumps over him or avoids him by changing position.
3. **Propaganda Cloud** — ZLOVATNIK exhales a drifting cloud of dirty mattress cotton, mixed with absurd, distorted slogan fragments and propaganda-like visual noise. It briefly obscures part of the arena, then breaks apart and clears. The cloud is a short-lived, avoidable hazard—not a screen-filling unavoidable attack. The satire is aimed at propaganda itself.

Every attack needs a clear wind-up pose and enough reaction time. Avoid random attack timing in the first version.

## Vulnerability and damage loop

- ZLOVATNIK is protected while upright and attacking.
- After Mattress Slam, he remains briefly flattened and stunned.
- The player can hit the exposed padded side during this recovery window.
- Tiger Kick should be the clearest high-reward answer. Claw Spin may also work during the same window, but should deal less damage if testing shows the fight needs a stronger signature-move payoff.
- A missed Tiger Kick costs momentum, consistent with FOREST's established move design.

## Suggested first-pass structure

Use **three successful hits** as a starting point, not a final balance target:
- Hit 1: a patch tears and a little stuffing escapes.
- Hit 2: more seams loosen; his movement becomes faster and less controlled.
- Hit 3: a large but harmless burst of cotton; ZLOVATNIK collapses in defeat.

The visual damage should be cumulative and readable. Do not make the boss disappear instantly or turn the scene into realistic violence.

## Defeat and reward

On defeat, ZLOVATNIK slumps into a harmless heap of old quilted fabric and loose cotton. FOREST performs a short victory pose. Award a stage-clear bonus and unlock the route onward.

## Production checklist

- [ ] Create a boss sprite concept faithful to the supplied reference.
- [ ] Define sprite dimensions and Mega Drive palette budget.
- [ ] Draw idle, wind-up, slam, roll, stunned, hit and defeat poses.
- [ ] Create ground-ripple and Propaganda Cloud effects as separate assets.
- [ ] Implement attack telegraphs and collision windows.
- [ ] Tune hit count and recovery duration through emulator playtesting.
- [ ] Verify the fight is fair at both low and high player speed.

## Open decisions

- Confirm whether the boss belongs at the end of Deep Green Forest Act 2.
- Confirm whether Claw Spin can damage him during recovery.
- Finalize arena layout, attack timing, hit count and reward after the first playable test.

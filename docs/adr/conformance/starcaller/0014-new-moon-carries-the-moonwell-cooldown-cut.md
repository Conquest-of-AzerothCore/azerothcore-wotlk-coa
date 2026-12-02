# 0014. New Moon carries New Moon Hidden, the Moonwell cooldown cut

- Status: accepted (mentor M16-2, 2026-12-02)
- Date: 2026-12-02

## Context

Moonwell `804739`: "New Moon: Triggers a $/1000;800385s1 sec reduced cooldown." New Moon Hidden `800385` is a hidden
infinite passive (DurationIndex 21): Effect[0] ADD_FLAT_MODIFIER SPELLMOD_COOLDOWN, BasePoints -30001 + 1 = -30000 ms,
class mask word 1 `0x00800000`, the Moonwell family flag. Moonwell RecoveryTime is 120000 ms. No DBC spell triggers
`800385` and no CoA code named it, so New Moon `800394` never shortened the cooldown. Its sibling Full Moon Hidden
`800391` (the "This is instant" clause) is applied and removed with Full Moon `800393` by the Starcaller aura
lifecycle script, on which `800394` is already registered. Combat logs carry no hidden auras or Moonwell casts.

A lane F pair on the pre-fix build (runs 20261202-103113 and -103321) read the Moonwell cooldown 2600 ms after the
cast start with New Moon at 119401 ms in both runs, against 89400, and `800385` absent on the caster.

## Options

- Align the text: drop the New Moon clause.
- Apply `800385` with `800394` and remove it with it, as `800391` follows `800393`.

## Decision

The lifecycle apply hook casts `800385` on the player when `800394` is applied; the remove hook removes `800385`
when `800394` goes. Removing Lunar Phase `500206` removes `800394`, which removes `800385` through the same hook.

## Consequences

- With New Moon, Moonwell's cooldown is 90 s; with Full Moon it stays 120 s.
- Regression: class-file behaviours `804739 behaviour_metric_delta new_moon_cooldown` (89400 ms) and
  `new_moon_hidden` (`800385` on the caster with New Moon), with the controls `full_moon_cooldown` (117400 ms) and
  `new_moon_hidden_full_moon` (absent with Full Moon).

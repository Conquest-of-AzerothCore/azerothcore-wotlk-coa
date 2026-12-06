# 1549. A hit ratio can step the caster back before every cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Battle Rush 501548: "Charge an enemy, dealing ${$m2+0+$AP*0.09996} Physical damage". Effect[0] is
`SPELL_EFFECT_CHARGE` and SpellRange 95 needs 8 to 25 yd. In a `hit_ratio` trial the first charge leaves the caster
next to the dummy, so every later cast failed with `SPELL_FAILED_TOO_CLOSE` (Guardian lot R1, gap on claim 339).
`hit_ratio` had no step between casts that moves the caster; `cost_gate` already has one (`relocate_before_attempt`,
ADR 1278) and `charge_recharge` steps back after each charge.

## Options

- A placement relative to the dummy (`relocate_to_creature`, then a step back): exact, but a second harness pattern
  for the same need.
- The `cost_gate` port: one relative `relocate` step right before every observed cast. Chosen; the first cast simply
  starts farther away, which the range allows.

## Decision

- `hit_ratio` accepts `relocate_before_cast: {"dx": yards}`, nonzero and at most 20 yd (one `relocate` step). Right
  before every observed cast of both arms the player moves `dx` yd along x from where it stands, facing unchanged.
- Refused with swings, a second cast, a casting unit other than the player or a target other than the dummy. The
  contract states the step.
- Opt-in: without the key the steps, contract and model are unchanged. No harness change (`relocate` exists).

## Consequences

- Every finished class regenerates byte-identical.
- Guardian Battle Rush 501548 `ap_slope` (dummy 12 yd, `dx` -10, done factor on the spell path of Effect[1], ADR 1548,
  armor ADR 1539): +182 per hit against 0.09996 x 2000 x 0.912409 = 182.41, ok in a counted pair; the mutant expecting
  0.09 alerts in both runs.
- Test: `test_hit_ratio_relocate_before_cast.py`.

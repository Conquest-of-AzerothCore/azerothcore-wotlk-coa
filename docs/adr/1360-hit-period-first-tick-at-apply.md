# 1360. hit_period first_tick_at_apply: accept a first tick that lands on the first poll

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-19; Ranger lot B tool finding (Serrated Shot 575836); extends ADRs 0552 and 1282

## Context

`hit_period` judges the period from hits polled after the cast and requires a first read of none. A spell whose first
tick lands at the aura apply (`SPELL_ATTR5_EXTRA_INITIAL_PERIOD`, Serrated Shot) put that tick in (9, 28] ms in one run
and (0, 9] ms in another against the first poll, so the same scenario read `unmeasured` or an alert depending on the
race. `read_at_cast` expects the first tick between the start stamp and the first poll and alerts for a tick after it.

## Decision

- `first_tick_at_apply: true` (opt-in, exclusive with `read_at_cast`, same window rule) accepts a first read of one
  hit. The period bracket then takes the start stamp as the lower anchor of the first tick, so its high bound is
  (last poll - start) / (hits - 1). A first read of two or more hits alerts and fewer than three hits stay
  `unmeasured`. The scenario steps are unchanged; the contract names the option.
- The option is refused when the hit spell's `AttributesEx5` lacks 0x200 (`SPELL_ATTR5_EXTRA_INITIAL_PERIOD`), read
  from the DBC records, so it cannot excuse a spell that does not tick at the apply.
- The judge change lives in the shared `cast_period` verdict behind a model flag only `hit_period` sets.

## Consequences

- Without the option the verdicts, steps and contracts of every finished class are unchanged.
- No gameplay run: the change is in the judge and the contract, covered by seeded readings with the first tick before
  and after the first poll and by the unchanged-steps check.
- Tests: `kinds/test_hit_period.HitPeriodFirstTickAtApplyTests`.

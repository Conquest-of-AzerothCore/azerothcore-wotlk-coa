# ADR 1460 — Cast time cut sets fixture auras on the dummy

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- The Starcaller talent 680801 reduces the cast time of Starfire Shot 804469 by 0.5 sec (Effect[0] 500 ms; the shot
  is 3000 ms plus the 500 ms of a ranged-slot cast). Its behaviour route is a `cast_time_cut` entry (ADR 1457).
- Starfire Shot is refused unless its target carries a Scattered Star 804378 of the caster, in both arms. The kind
  could set auras on the caster in the treatment arm only (`treatment_auras`), so the control arm had no valid cast
  (Starcaller tool gap 8, claim 201).

## Decision

- `cast_time_cut` takes an optional `target_auras` (`[[aura, stacks]]`, whole numbers, at least one stack): in both
  arms, right before every cast of `cast_spell` (after the treatment casts and auras, before the power step and the
  start stamp), the caster sets those auras on the dummy, owned by the caster. The cast must target the dummy. The
  contract names the auras.

## Consequences

- Both arms cast against the same target state, so the cut still compares like with like. Without the key the
  scenario and the model are unchanged (no finished class uses it).
- Tests: `kinds/test_cast_time_cut.CastTimeCutTargetAurasTests`: the star right before each of the four casts, the
  scenario without the key equal to the keyed one less the star steps, a seeded 3500 to 3000 ms cut `ok` and a
  10% cut alerting, malformed pairs and a cast away from the dummy refused.

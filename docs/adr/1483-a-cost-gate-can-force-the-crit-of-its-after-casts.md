# 1483. A cost gate can force the crit of its after casts

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01

## Context

A cooldown `cost_gate` with `after_casts` proves a cut of a running cooldown by an event between the priming cast
and the attempts. Venomancer Protogenesis 707620 cuts Expulsion by 3000 ms when a critical direct hit brings
Protogenesis 504404 to its 10-stack cap. The gate had no way to make its after cast crit, so the claim stayed a data
readback (`effect_value 504403e0`) in wave c5-B7. `metric_delta` already forces crits with a rating fixture
(`force_crit`, `FORCE_CRIT_RATINGS` at `FORCED_CRIT_RATING`).

## Options

- A caster aura in `cast_auras` that raises the crit chance. Rejected: no such aura is a known fixture.
- The `metric_delta` rating fixture as an opt-in key of the cooldown gate. Chosen.

## Decision

- A cooldown `cost_gate` with `after_casts` and no `resets` may set `force_crit` (`melee`, `spell` or `ranged`): the
  caster's player fixture holds that rating at `FORCED_CRIT_RATING` in every arm, and the contract says so. Another
  value, a power gate, a gate without after casts or a reset gate is refused.
- The steps, the arms and the judge are unchanged.

## Consequences

- Without the key the player fixture is unchanged: the finished classes regenerate byte-identically.
- Venomancer: Protogenesis 707620 `expulsion_cut`.
- Tests: `test_behaviours.CostGateForceCritTests`.

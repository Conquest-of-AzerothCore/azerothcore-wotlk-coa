# ADR 1461 — Crit rate sets target auras for the observed spell

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Two Starcaller claims make a spell crit against a Burning target: 561062 "Your Lunar Lance is now guaranteed to
  critically strike for $s2% increased damage on Burning targets" (claim 94) and 707751 "Increases the critical
  strike chance and critical damage of Starfire Shot and Trueshot by $s1% against Burning targets" (claim 300).
- Burning is a server state, not a DBC TargetAuraState: `Burning()` (AscensionStarcaller.cpp) accepts any harmful Fire
  aura with a periodic damage or leech effect on the target. The observed spell is the one cast.
- `crit_rate` set `target_auras` only with `cast_spell` (ADR 1449), and `cast_spell` may not be an observed spell, so no
  arm could put the Burning fixture on the dummy for Lunar Lance itself (Starcaller tool gap 7). The refusal existed
  because the field had been silently ignored without `cast_spell`.

## Decision

- `crit_rate` accepts `target_auras` without `cast_spell`: the caster sets them on the entry's target right before
  every cast of the observed spell, in both arms, as it already did before every cast of `cast_spell`. The contract
  names them.

## Consequences

- No finished class sets `target_auras` on a `crit_rate` entry, so their scenarios are unchanged.
- `set_aura` does not refresh an aura that is still present: a fixture with a duration (Immolate 348, 15 s) is put back
  once it has expired, before the next cast. The entry author sizes waits so a cast does not land after the fixture
  ends.
- Tests: `test_crit_rate_observed_target_auras` (registered in `test_behaviours.py`): the fixture before each Lunar
  Lance of both arms, the scenario without the key equal to the keyed one less the fixture steps, a seeded all-crit
  treatment `ok` against `treatment_share` 100 and a natural share alerting. The former refusal tests change:
  `test_crit_rate_cast_spell` drops it and `test_crit_rate_target_state` now expects the fixture before every cast.

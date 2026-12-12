# ADR 1449 — Crit rate casts another spell on a prepared target

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Pouch of Stardust 504694 (Starcaller): "Increases the critical strike chance and critical damage of consumed
  Scattered Stars by $s1%." Its Effect[1] is rewritten to a flat +10 `SPELLMOD_CRITICAL_CHANCE`
  (`AscensionStarcallerContracts.cpp`, case 504694). Lot E proved the damage half with `hit_ratio`; the chance half has
  no arm (question Q-E-3).
- The Scattered Star hit 804995 is never cast directly: a consume starts it (`AscensionStarcaller.cpp`, `Consume`),
  for example Lunar Lance 801132 on a target that carries Scattered Stars 804378. `crit_rate` refused another cast
  spell and `target_auras`.

## Decision

- `crit_rate` takes an opt-in `cast_spell`: every trial of both arms casts it at the dummy and the reads stay on the
  observed spell (or an arm's own). `cast_spell` is learned instead of the observed spells, gives the
  `TargetAuraState` fixture and the arm-lead checks, and `model['cast_spell']` names it.
- With `cast_spell`, `target_auras` are set on the dummy by the caster before every cast; without it they stay
  refused. The wait after each cast stays the arms' `wait_ms`; `cast_wait_ms` is refused. The cast spell may not be an
  observed spell.
- The judge is unchanged (Newcombe interval of the share difference, or `treatment_share`).

## Consequences

- No harness change. Entries without the keys generate unchanged; the source stage regenerates the finished classes
  against their digests.
- `Consume` removes one star per 804995 hit, so a trial gives at most one hit per star set on the dummy. A 10-point
  difference judged inside the 2-point band needs thousands of hits per arm (about 2900 at a 5% base share, by the
  judge's `crit_rate_hits_needed`); the verdict states the count when it reads `measured`.
- Tests: `test_crit_rate_cast_spell.CritRateCastSpellTests` (registered in `test_behaviours.py`).

# ADR 1592 — A metric_delta strike at allies

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m7, lane T5 items T5-d (claim 99) and T5-h (claim 435); shared tool change under O-12
- **Extends:** ADR 0361 (`metric_delta` `strike`), ADR 0530 (`owned_entry`)

## Context

- Claim 99: Auto Resuscitation Device 520445 "When the target would otherwise die, they are instead healed for
  $524780s1% of their maximum health." The device sits on an ally (TARGET_UNIT_TARGET_ALLY); its script absorbs a
  lethal hit and makes the target cast 524780 (HEAL_PCT 50) on itself (`AscensionTinkerAuras.cpp:186-216`).
- The `strike` hit only the caster or an owned creature; lot L-STA struck the caster, whose control phase death left
  no caster for the after phase (run b8, 12 BAD_TARGETS). `ally_arm`'s `ally_strikes` strikes every ally in both phases
  as well as the caster, so the uncast control would kill the ally the after phase needs. The harness has no revive.
- Claim 435 (lot L-RB gaps.md) needs a strike at ally2, the Stim target that is not the Zap! target.

## Considered options

1. Revive the struck unit between phases: no harness action; a class resurrect spell would add a second subject.
2. A strike at named allies in the after phase only, the control being another ally struck at the same moment
   without the device. Chosen.

## Decision

- `strike.actors`: a non-empty list of distinct `ally_arm` allies. It needs `after_trigger_ms` and refuses `in_before`,
  `owned_entry`, `attack_after` and `dx`. The after phase sets each actor to `health` of `max_health` and the striker
  casts `spell` at each actor `count` times; the before phase only sets their health, so both readings start from the
  same health. The builder refuses an actor that is not an `ally_arm` ally.

## Consequences

- Claim 99 gets `520445 behaviour_metric_delta rescue_heal` (prove d2, ok in both runs): the ally with the device reads
  500 + 50% x 10000 x 0.8 = 4500 (the ally is a Tinker, its own 524780 takes the 887016 -20% healing done; 524780 has
  SPELL_ATTR2_CANT_CRIT), ally2 without it dies (0), the ally carries 887016 in both readings.
- Claim 435 gets `807748 behaviour_metric_delta shield_cap_absorb` (prove h1, ok in both runs): a 1100 Holy strike at
  ally2, the Stim target that is not the Zap! target, is absorbed 0 without Cybernetic 807748 and exactly 1000 (10% of
  its 10000 maximum health) with it.
- Strikes without `actors` generate unchanged; finished classes regenerate byte-identical.
- Tests: `test_behaviours.py` (`AllyStrikeTests`).

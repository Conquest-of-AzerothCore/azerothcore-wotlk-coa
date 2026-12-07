# ADR 1661 — Referenced removed effects and rolled periodic damage folds in the conformance tool

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Pyromancer tool lane T2 (gaps left by I-0); shared tool change under O-12
- **Amends:** ADR 1501 (a removed own effect is not read for its value), ADR 1388 (a periodic damage amount is judged
  with the known aura modifiers)

## Context

- The Pyromancer class contract zeroes Spell 802804 effect 0 (`AscensionPyromancerContracts.cpp:144-145`) and Spell
  807402 effect 1 (`AscensionPyromancerContracts.cpp:107-108`). I-0 listed both in `removed_own_effects`. Talent 520937
  reads `$802804s1` (token #1) and 802780 reads `$807402s2` (token #4). These are tokens of another spell: the value
  generator took its foreign-effect branch, which ignored `removed_own_effects`, and emitted `spell_effect_value` on the
  removed effects. Both scenarios stopped at that step ("Spell effect does not exist").
- `disabled_foreign_effects` already marks a foreign effect `unmeasurable`, but under its own label
  (`<rank> effect_value #<n>`), and it names a server correction of another spell, not an effect the class contract
  removes.
- Cindergrip 535505-535508 roll their periodic damage (DieSides 2, 3, 5, 6). ADR 1388 folds the known aura damage
  modifiers (class tuning aura 887012, x0.8 at level 60) into a fixed-roll `aura_amount` of a periodic damage or leech
  aura. A rolled effect returned through `judge_roll` before the fold, so the four `aura_amount e1` labels alerted:
  measured 10, 15, 20 and 28 against the unfolded rolls 12.4-13.4, 17.4-19.4, 23-27 and 31.8-36.8.
- The server multiplies the rolled `CalcValue` (an int32) by `SpellPctDamageModsDone` and truncates to uint32
  (`SpellAuraEffects.cpp:613-616`, `Unit.cpp:10127`).
- One finished class has a rolled periodic damage `aura_amount` with a measured known damage aura: Cultist 800432
  (887013, +12%), stored as an alert in the record `long-20261202-2fd549a3d0`. The fold would change that stored
  verdict.

## Decision

- A foreign effect value or radius token whose spell and effect are listed in `removed_own_effects` is
  `unmeasurable: value of an effect a class contract removes (removed_own_effects)` (radius: `radius of an effect ...`),
  with no measurement step, under its usual foreign label (`<rank> effect_value <spell>e<effect> #<n>`,
  `<rank> effect_radius <spell>e<effect> #<n>`). The check comes before the periodic-total branch, as for own effects.
  Ledger labels keep their text.
- A class file may set `"rolled_done_damage_fold": true` (boolean; any other type is an error). With it, a rolled
  `aura_amount` (DieSides not fixed) of a `SPELL_AURA_PERIODIC_DAMAGE` or `SPELL_AURA_PERIODIC_LEECH` effect gets
  the ADR 1388 fold: every roll's formula value is multiplied by the measured known aura damage modifiers of its school.
  The allowance below the formula range becomes the CalcValue truncation scaled by the factor plus 1 for the uint32
  truncation, and the per-level loss is scaled by the factor. The verdict keeps `detail.done_damage_fold`. A token
  with modelled spell power terms (`spell_bonus_data`) keeps its plain roll.
- The Pyromancer class file sets `rolled_done_damage_fold`. No finished class does.

## Consequences

- Pyromancer generation: `value-520937` and `value-802780` no longer read 802804 effect 0 and 807402 effect 1, and the
  labels `520937 effect_value 802804e0 #1` and `802780 effect_value 807402e1 #4` are `unmeasurable`.
- The four Cindergrip `aura_amount e1` labels are judged against the folded rolls. One `aura_amount` read per
  scenario is fewer than the reads a 1% half-width needs, so an in-range read is `measured`, not `ok`.
- Finished classes are unchanged: the five with `removed_own_effects` regenerate byte-identically (no other value
  scenario references their removed effects as foreign tokens), and none sets `rolled_done_damage_fold`, so their
  compare verdicts do not move. Setting it for Cultist would re-judge 800432 against +12%.

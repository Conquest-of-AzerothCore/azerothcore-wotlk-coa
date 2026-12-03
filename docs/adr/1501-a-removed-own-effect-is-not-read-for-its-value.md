# ADR 1501 — A removed own effect is not read for its value

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-2-2 (tool item T2-1); shared tool change under O-12
- **Extends:** ADR 1140 (a removed own effect is not read for its radius or its aura), ADR 0364 (removed_own_effects)

## Context

- `removed_own_effects` (ADR 0364, 1140) keeps an effect that a class contract zeroes from being the rank's first
  effect, from its `$aN` radius read and from the aura of an own `$d`. The own value branch of
  `values.value_scenario` still read an own `$sN` of that effect through `spell_effect_value`, which the harness
  refuses ("Spell effect does not exist"), and the refusal stops the whole value scenario.
- Knight of Xoroth baseline C0 (three failing scenarios, step 28): Chop Shop 704953 `$s2`
  (`AscensionXorothContracts.cpp:299-312` rewrites effect 0 and zeroes effects 1 and 2; the effect 0 amount is the
  Demonfire count, `AscensionXoroth.cpp:218-219`) and Darkrider 704980 `$s2` (`AscensionXorothContracts.cpp:497-498`
  zeroes effect 1; `AscensionXorothAbilities.cpp:313-314` still reads `Amount(704980, 1)` for the Mark duration).
  The stop also hid the later reads of those scenarios (Darkrider `${-($m3)}` on effect 2).
- The third failure, Hellsmelted Armor 707836 `$302546s2`, is a foreign token: the existing
  `disabled_foreign_effects` (ADR 0028) covers it.

## Considered options

1. A harness sentinel for a removed effect. Rejected as in ADR 0028: an invented number.
2. A new opt-in key. Not needed: the finished classes that carry `removed_own_effects` (witch_doctor 13,
   witch_hunter 15, necromancer 23) regenerate byte-identical scenarios and manifests.
3. Extend `removed_own_effects` to the own value branch. Chosen.

## Decision

- In `values.value_scenario`, an own `flat`/`percent`/`duration_ms` token whose effect is listed in the class file's
  `removed_own_effects` for the rank is `unmeasurable: value of an effect a class contract removes
  (removed_own_effects)` with no step (`values.REMOVED_VALUE`). The check runs before the periodic and the
  value/aura-amount reads; the label keeps its name (`<rank> effect_value e<n> #<ordinal>`).
- `classes/knight_of_xoroth.json` lists `removed_own_effects` (704953, 1) and (704980, 1) and
  `disabled_foreign_effects` (302546, 1) (`AscensionXorothContracts.cpp:117-130`; `AscensionXoroth.cpp:205` reads
  `Amount(302546, 1)`, block per imp), each citing its contract line.
- The other effects the Knight contracts zero get no entry: no ledger token or generated read reaches them
  (manifest of class 17 checked, M-2-2 T2-2).

## Consequences

- The three value scenarios run to the end; their power cost, cooldown and later tokens are measured.
- The unmeasurable labels leave the claims: the lots prove Chop Shop crit chance, Darkrider Mark duration and
  Hellsmelted Armor block per imp by behaviour (M-2-2).
- The passive scenarios of 704953 and 704954 still model their zeroed effect 1 as a spell modifier
  (`passive_delta`); `removed_own_effects` does not reach the passive path, so those expectations are left to the
  lots and the mentor.
- Test: `test_values` `RemovedOwnEffectValueTest` (Darkrider 704980; without the entry the value is read, the
  mutant that must differ).

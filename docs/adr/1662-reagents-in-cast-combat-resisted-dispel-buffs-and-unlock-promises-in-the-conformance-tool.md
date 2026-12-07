# ADR 1662 — Reagents in cast_combat, self-resisting dispel buffs and unlock promises in the conformance tool

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Pyromancer mentor decision M-2a-6 (tool lane T3, gaps of lot C2); shared tool change under O-12
- **Amends:** ADR 0537 (`cast_combat` resurrection), ADR 1560 (`offensive_dispel_resist_rate` with a control buff),
  ADR 1378 (a loot count is a state read promised by a pocket or loot)

## Context

- Reborn from Ash 807679 ("Returns a dead ally to life with $s1 health and $q mana", "Can be used in combat.") needs
  reagent 7068 (`Spell.dbc` `Reagent[0]`). `cast_combat_scenario` built its cast without `reagent_steps`, the helper the
  other kinds use, so the cast fails on the missing reagent before the claim is tested.
- Volcanic Shell 807622 "While active, you have $s3% increased resistance to Dispel mechanics.": effect 2 is
  `SPELL_AURA_MOD_DISPEL_RESIST` (235), 70, on the caster, and the Shell itself is a Magic buff (`Dispel = 1`).
  `offensive_dispel_resist_rate` contrasts a learned resist modifier (ADR 1294) or an undispellable buff beside a
  dispelled control (ADR 1560). The Shell carries its resistance in both arms of the first form, and the second form
  requires `Dispel = 0`.
- `Spell::EffectDispel` (`SpellEffects.cpp:3630`) draws one aura at random from `Unit::GetDispellableAuraList`
  (`Unit.cpp:6835-6898`) per removal (`damage`, 1 for Dispel Magic 527: `EffectBasePoints[0]` 0 + `EffectDieSides[0]`
  1) and rolls `Aura::CalcDispelChance` (`SpellAuras.cpp:1164-1189`): survive chance =
  `clamp(resist, 0, 100) / 100`, where an offensive dispel adds the target's total aura 235.
- Melt Lock 804662 "Magically unlocks treasure chests and other locked items.": its `lockbox` and `chest` labels are
  `loot_count` reads (ok x2), but the `loot_count` state promise (`coverage.STATE_PROMISES`, "pocket", "loot", "open ...
  locked") does not match "unlocks", so the clause stays `data`.

## Considered options

1. Reagents: an opt-in entry key, or the helper unconditionally. Unconditional chosen: no finished class's
   `cast_combat` spell (500688, 500758, 803605, 803635, 807675) has a reagent or totem in `Spell.dbc`, so their
   scenarios are unchanged.
2. Dispel resistance carried by the buff: a new kind (duplicates the striker, sizing and judgement), or the
   `control_buff_spell` form extended to a Magic `buff_spell` with an interior treatment rate. Extension chosen.
3. Unlock: a claim-scoped `state_promise` on the Melt Lock claim, or `unlock\w*` in the `loot_count` promise. The
   promise chosen (M-2a-6): unlocking a container is the act whose loot the read counts.

## Decision

- `cast_combat` adds `reagent_steps(records, cast_spell)` right before the cast.
- `offensive_dispel_resist_rate` with `control_buff_spell` and `0 < treatment_resist_pct < 100` (the "resisted"
  form): `buff_spell` must be Magic and carry aura 235, `control_buff_spell` Magic without aura 235, `dispel_spell`
  must remove one aura per cast; `gate_cast` and a nonzero control rate stay refused. The control arm applies
  `control_buff_spell` alone before the real learn of `spell` (survive rate 0: the dispel lands, and the target holds
  no other dispellable aura, which would keep the control buff in about half the trials). The treatment arm applies
  `buff_spell` alone, so the one draw is certain and the expected survive rate is `clamp(treatment_resist_pct) / 100`
  (0.7000 for the Shell), judged with the Wilson interval inside the G-20 band; sizing and residual as the kind already
  computes them (6 parts: 9 control and 1055 treatment trials per part). The model keeps two arms; the undispellable
  form (treatment 100, the default) is unchanged.
- `coverage.STATE_PROMISES['loot_count']` gains `unlock\w*`.

## Consequences

- Claims 334, 336 and the ally half of 335 can be proven through `cast_combat` with `resurrect` and
  `resurrect_amounts` (labels `combat`, `cast_failure`, `alive after`, `health after`, `mana after`); claim 354
  through the resisted form; claim 342 counts with its existing labels.
- Finished classes: no reagent on their `cast_combat` spells; the four Tinker `control_buff_spell` entries keep the
  default treatment 100 (undispellable form); no finished-class clause or declared claim (7130 ledger rows, 15
  classes) contains a word matching `unlock\w*`, and the clause, its spell's sentence and the claim words are the only
  texts the promise is matched against. Their generated scenarios and coverage counts are unchanged.
- Tests: `test_behaviours` (reagent before the cast, no item without a reagent),
  `kinds/test_offensive_dispel_resist_rate` `ResistedBuffTests` (steps, rate 0.7, ok, alerts, refusals).

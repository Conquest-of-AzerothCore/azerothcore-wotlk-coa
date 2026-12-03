# ADR 1505 — A ratio base can be read before the trigger cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-3-C (tool item T3c); shared tool change under O-12
- **Extends:** ADR 1030 (`ratio_to_metric`)

## Context

- Sacrificial Circle 805677 (claim 373): "plus an additional amount equal to 25% of each of your Hellfire Imp's
  maximum health". Soul Furnace 706758 (claim 200): "a damage absorption shield equal to 15% of the total health of
  each destroyed imp". The server heals the master with 706753 cast by the imp for `int32(CountPctFromMaxHealth(25))`
  and, with 706758, casts 706759 with `BasePoints[2] = int32(CountPctFromMaxHealth(15))` of the imp
  (`AscensionXorothSummons.cpp:286-298`); 706753 effect 1 kills the imp.
- `ratio_to_metric` reads its base right after the judged reading. The imp is dead by then, so
  `owned_creature_max_health` has no value and the reading is missing (lot D, `c1/lot-d/gaps.md`).

## Considered options

1. A fixed imp maximum health in the entry: a stated value instead of a read one, and it moves with Demonic Grit,
   level or Legion's Presence.
2. `before_trigger_reads`-style precondition reads: they check auras only and add no ratio base.
3. Move the base read of a phase to right before its trigger cast. Chosen: the label, model and judge stay the same,
   only the position of one read changes.

## Decision

- `ratio_to_metric.before_trigger` (bool, default false): in a phase that casts `trigger_spell` before its judged
  reading, the base read goes right before the last such cast; otherwise it stays right after the reading. Refused with
  `increments` and when no judged reading follows a trigger cast. The contract names the rule.
- `classes/knight_of_xoroth.json`: Sacrificial Circle `heal_imp` (`spell_heal_total` of 706753 with `caster_entry`
  50301 over the imp's maximum health, expected 0.25) and Soul Furnace `shield_imp` (`aura_amount` of 706759 effect 2
  over it, 0 without and 0.15 with 706758 learned between the phases).

## Consequences

- Claims 373 and 200 are measured against the sacrificed imp's own maximum health, read while it lives (prove `t3c-1`,
  both runs ok: heal 169 of 678 = 0.2493 against 0.25; shield 0 without and 375 of 2500 = 0.15 with Soul Furnace).
  The imp's maximum health follows the caster's maximum health at the summon (678 at the natural maximum, 2500 after
  the 10000 health fixture of the earlier phase), which a stated value could not follow.
- Lot D's runs without the key (`c1/lot-d` d5, base read after the imp died) are the measured counterpart: no base,
  no judged ratio.
- Finished classes regenerate byte-identical (no entry uses the key).
- Test: `test_ratio_to_metric.py` `BeforeTriggerBaseTests` (base right before the trigger cast in both cast phases,
  a phase without the cast keeps the base after its reading, the mutant without the key reads the base after the imp
  died, the judge divides by the pre-cast base, refused inputs).
- Doc: `docs/metric_delta_options/ratio_to_metric.md`.

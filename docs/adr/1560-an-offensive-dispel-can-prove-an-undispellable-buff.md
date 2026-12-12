# ADR 1560 — An offensive dispel can prove an undispellable buff against a dispelled control

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-2-2 (lane T item T-1); shared tool change under O-12
- **Extends:** ADR 1294 (`offensive_dispel_resist_rate`)

## Context

- Tinker claims 55 and 333: Nanobot Cleanser 502537 "can only be sent to 1 target at a time and can't be dispelled",
  Nanobot Swarm 803449 "can only be sent to 1 target at time and cannot be dispelled". Both spells have `Dispel = 0`
  in `Spell.dbc` and no `spell_dbc` override. The single-target half is already proven by the `single_target` kind.
- `Spell::EffectDispel` (`SpellEffects.cpp:3652`) takes its list from `Unit::GetDispellableAuraList`
  (`Unit.cpp:6834-6873`), which keeps only auras whose `GetDispelMask()` meets the dispel mask; a `Dispel = 0` aura
  never meets the Magic mask of Dispel Magic 527.
- `offensive_dispel_resist_rate` (ADR 1294) refuses a buff that is not `Dispel = 1`, and its two arms differ only by a
  learned resist modifier. A buff that always survives proves nothing unless the same striker's dispel is shown to land.

## Considered options

1. A `metric_delta` aura read after one hostile dispel: one trial, and nothing shows the dispel reached the target.
2. A new kind: duplicates the striker, sizing and judgement of ADR 1294.
3. An `offensive_dispel_resist_rate` form with a Magic control buff. Chosen: no harness change, the same striker,
   trials and exact boundary judgement.

## Decision

- New optional key `control_buff_spell` (a `Dispel = 1` buff). With it, `buff_spell` must be `Dispel = 0`, the
  treatment survive rate is `1.0` (`treatment_resist_pct` defaults to `100`; any other clamped rate is refused), the
  control rate `0.0`, and `gate_cast` and `control_buff_spell == buff_spell` are refused.
- The control arm (before the real learn of `spell`) applies `control_buff_spell` alone: it must be dispelled in every
  trial. The treatment arm applies `buff_spell` and `control_buff_spell` together before each dispel and reads both:
  `buff_spell` must survive every trial and `control_buff_spell` must be dispelled in the same trial (model arm
  `treatment_control`), so each treatment trial shows the dispel landed.
- The judged arm stays the treatment (`expected` `1.0000`); a missing read of any arm makes the verdict `unmeasured`.

## Consequences

- Claims 55 and 333 are proven together with their `single_target` entries (`undispellable` labels, ok x2).
- Without `control_buff_spell` the steps, contract and model are unchanged; finished classes regenerate
  byte-identical (snapshot suites).
- Tests: `kinds/test_offensive_dispel_resist_rate.py` `UndispellableBuffTests` (steps, judged readings, alerts for a
  dispelled buff or a dispel that never lands, refusals, the unchanged two-arm model).

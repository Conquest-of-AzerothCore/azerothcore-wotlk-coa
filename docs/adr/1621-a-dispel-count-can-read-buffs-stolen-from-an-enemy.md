# ADR 1621 — A dispel count can read buffs stolen from an enemy

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor rulings M-2-8 and M-4-10 (lane T item T-7); shared tool change under O-12
- **Extends:** ADR 0158 (`dispel_count`), ADR 1198 (no-cast control arm)

## Context

- `dispel_count` sets debuffs on a grouped ally, casts at it and counts the removals per dispel type.
- Magic Feeder 705546 (claim 172, "Your Leyfeed now steals 1 additional magic effect from the target") changes how
  many beneficial magic effects Leyfeed 520269 (Effect[0] 126 SPELL_EFFECT_STEAL_BENEFICIAL_BUFF, value 2) takes from
  an enemy. Lot S p26 gave a dummy two buffs and Leyfeed took both without the talent, so the contrast needs three
  buffs and a count of how many the enemy lost (lot S gap 7).

## Decision

- A `dispel_count` entry takes `target`: `ally` (the default, the current scenario) or `dummy`.
- With `dummy` the scenario has no ally and no group; the fixtures are set on the dummy without a caster (the dummy
  owns them), read on the dummy, and `cast_spell` is cast at it. The model carries `holder: "dummy"` and the verdict
  calls them buffs. The judge and the validation rules (a control arm, dispel types, fixture durations) are unchanged.
- Another target, and `group: true` with the dummy, are refused.

## Consequences

- Magic Feeder 705546 (claim 172) is judged: p12, three casts per arm, the dummy lost [0, 0, 0] with no cast, [2, 2, 2]
  without the talent and [3, 3, 3] with it, in both runs. p11 (without penetration) lost 0 on one cast of 18:
  Leyfeed is a binary spell (`SPELL_ATTR0_CU_BINARY_SPELL`, SpellMgr), so both cast arms carry spell penetration
  823764 and a no-cast arm is the control.
- Entries without the key generate and judge unchanged; finished classes regenerate byte-identical
  (`snapshots.py check`).
- Tests: `test_dispel_count_enemy_target.py` (loaded by `test_behaviours.py`): the fixtures, reads and casts on the
  dummy, the default unchanged, the exact count judged, the refusals.

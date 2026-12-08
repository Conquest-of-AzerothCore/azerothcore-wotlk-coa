# ADR 1634 — `swing_cast`: a queued next-swing spell read on `hit_ratio` swing arms

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 1, lane T-2 item 2 (mentor batch M-2, gap G-B1); shared tool change
  under O-12
- **Extends:** `hit_ratio` swing arms (`swing_hand`, ADR 0142), `void_on_cast_failure` (ADR 1223)

## Context

- Brutal Swing 501001 carries `SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE` (Attributes 327700 has 0x4;
  `Spell::IsNextMeleeSwingSpell`, `Spell.cpp`): the cast queues and strikes on the next auto attack, logged as spell
  damage of 501001. `hit_ratio` swing arms read only the hand's melee hits, and cast entries never swing, so no
  `hit_ratio` form could read Brutal Swing (claims 15, 16, 120, 141 and the Brutal Swing parts of 7, 133, 199).
- Feasibility probe (hand-written scenario, not committed; `.agents/plans/barbarian-conformance/c1/lane-t2/`): a cast
  of 501001 at the dummy read 0 hits of 501001 500 ms later, then one swing interval of auto attack read 1 hit of
  501001 (370 damage) and no refused cast; four cast-then-swing trials read 4 hits. The harness cast step queues a
  next-swing spell, so no harness change is needed.

## Options

1. An optional `swing_cast` on `hit_ratio` entries with `swing_hand: 0`: the spell is cast at the dummy right before
   every swing, and the arms read its spell damage and hits.
2. Model the queued strike as a cast entry with a following attack (`cast_wait_ms` plus an attack step): the cast entry
   path refuses swings and would need the swing timing of the swing arms.
3. Read the melee hits and infer the strike: the strike is not a melee hit, so nothing would be read.

## Decision

Option 1 (`hit_ratio_swing_cast.py`). The entry states `metric: "spell_damage_total"`; each swing trial casts the
spell (power from `cast_power` or its flat cost, cooldown reset, global cooldown wait) before the `attack` step; the
reads are `spell_damage_total` / `spell_damage_count` of the spell on the dummy, with the `critical` filter and
`rate: "critical"` as for a cast entry. The judge drops trials whose swing landed no hit of the spell, and the model
always carries `void_on_cast_failure`, so a refused cast voids the run. Refused: another hand, a spell without the
0x4 attribute, `versus`, `expected_token`, `scale_auras`, an `off_hand_item`; the swing mode's other refusals stand.
The `fixed_count` (`swing_ms`) and `metric_delta` (`attack_swings`) forms are left for a second pass.

## Consequences

- Measured with `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after:
  every scenario file and manifest is byte-identical; the judge change only runs for a model with `swing_cast`.
- Bloody Fighter 705167 on Brutal Swing (253 parts of 50 swings per arm, `rate: "critical"`, +5 points): ok in two
  runs, +5.36 and +5.10 points over 12650 hits per arm, every trial landed.
- Unit tests: `test_hit_ratio_swing_cast.py`.

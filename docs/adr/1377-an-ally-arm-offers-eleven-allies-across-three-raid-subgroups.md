# 1377. An ally arm offers eleven allies across three raid subgroups

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1281](1281-raid-ally-arm-stated-hand-and-shifted-control-judge.md) (raid ally arm)

## Context

Ranger Freedom 520628 (claim 60) says "Free up to $i nearby allies", `MaxAffectedTargets` 10, through three
`SPELL_EFFECT_APPLY_AREA_AURA_RAID` effects. `UnitAura::FillTargetMap` (`SpellAuras.cpp:2933-2945`) pushes the owner
and every grouped unit in range and applies no cap (mentor M-r24-3, a lead, not a defect). Reproducing it needs more
recipients than the cap, but `ally_arm` stopped at nine allies (ADR 1281): the caster and nine allies are ten units,
exactly the cap.

## Decision

- `ally_arm.ALLY_IDS` gains `ally10` and `ally11`, so `allies` runs from 0 to 11. Eight to eleven allies keep
  scenario schema 2 (cap 25 players).
- A raid member joins the first subgroup with fewer than five (`Group::AddMember`), so `ally5` to `ally9` stand in
  raid subgroup 2 and `ally10`, `ally11` in raid subgroup 3. The reach rule (ADR 1281) now covers every ally outside
  the caster's party (`OUTSIDE_PARTY`); its refusal and the contract name the subgroups read: "raid subgroup 2"
  (unchanged for every existing entry), "raid subgroup 3" or "raid subgroups 2 and 3".

## Consequences

- An entry of nine allies or fewer generates byte-identically: the generation of the finished classes 13, 14, 15,
  19 (and 19 with `--stack`), 23, 25 and 27 is unchanged (`diff -rq`, tool15).
- Tests (`metric_delta_options/test_ally_arm.py`): eleven allies on schema 2 with their group steps, model and arm
  reads; `ally10`/`ally11` refused without a `reach_source` as raid subgroup 3, a read over `ally9` and `ally10` as
  subgroups 2 and 3, the contract's subgroup 3 reach; twelve allies refused; mutant: an aura capped at ten read on
  twelve holders alerts.
- Ranger tool15 prove-01 (temporary entry `flow/tool15/entries-freedom-cap.json`, two runs): the caster and eleven
  allies all hold 520628 after one cast (arm 0: 0 before, 12 after, expected 10, `alert` in both runs). The cap of
  ten is not enforced on this area aura; the defect route is the fix lane's (M-r24-3: a Ranger-side cap, Q-rg-10).

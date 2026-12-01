# 0004. Ethereal Guard joins the raid damage reduction group

- Status: accepted (mentor batch M-r3-3, 2026-11-30)
- Date: 2026-11-30

## Context

Ethereal Guard `300969` (Domination, claim 16): "Does not stack with similar effects." Its `Effect[0]` is
`SPELL_EFFECT_APPLY_AREA_AURA_RAID` with `SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN` (87), MiscValue 127, -3%. Voidwarding
`560002` (Cultist) carries the same -3% area aura and is a member of `spell_group` 2000185 (stack rule 3,
`SPELL_GROUP_STACK_RULE_EXCLUSIVE_SAME_EFFECT`) with Charmed Plating `300974`, `704434`, `704785`, `50720` and `67480`.
`300969` was in no group: lot C (prove-02, server 66e4985fff62) read a 1000-point hit at 1000, 970 with `300969`
alone and 940 with `560002` too (summed). The Ranger precedent Q-rg-10 (`existing_groups`) puts such auras in the
existing group.

## Options

- Add `300969` to group 2000185 (the precedent).
- A new Reaper group with the same stack rule: duplicates 2000185 and still stacks with Voidwarding.
- No change: contradicts the tooltip.

## Decision

`rev_20261130_81_reaper_ethereal_guard_stack_group.sql` adds `(2000185, 300969)` to `spell_group`.

## Consequences

- The stock exclusive-same-effect rule keeps the strongest of the group's -3% auras, so Ethereal Guard with
  Voidwarding gives one -3%. Each alone still gives -3%.
- Regression: `apps/coa-gameplay-test/scenarios/reaper-ethereal-guard-stack-cap.json` (real Void Zone `92559` hits
  taken, control, each passive alone and both).
- Pair `20261130-132043` / `20261130-132327` (both PASSED): damage ratio 0.9696 against the control for Voidwarding
  alone, both passives and Ethereal Guard alone (control 2859 over three hits).

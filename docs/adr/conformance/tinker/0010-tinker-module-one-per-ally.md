# 0010. Tinker Modules: one Module of a Tinker per ally, kinds may coexist on different allies

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-10-1 (fix note F-tk-8); owner ruling Q-tk-4 B (2026-12-06)

## Context

Power Module 707688, Mana Module 803663, Greater Power Module 680315 and Greater Mana Module 803665 (Tinker claims
259, 374, 188, 376) carry "Only one Module per Tinker can be active." The owner ruled (Q-tk-4 B) that the sentence
means one Module of this Tinker on an ally, as the live log shows (the fix note cites a Slipigadget log of
2026-08-10 with 707347 on seven allies and 803659 on two others at once).

Two mechanisms enforced the sentence at 767515474e:
- `spell_group` 1136 = {706742, 680315, 803658, 803665} with `spell_group_stack_rules` rule 2
  (`SPELL_GROUP_STACK_RULE_EXCLUSIVE_FROM_SAME_CASTER`, `rev_20260907_11_allied_buff_exclusivity.sql`): per
  recipient, a second Module of the same caster ends the first. The group holds first ranks; `SpellMgr` maps each
  Module rank to its first rank.
- The Tinker code (`ActivateModule`, `ReconcileModules` every 500 ms, `moduleTargets` filled by the aura apply
  hook) recorded the selected Module type per Tinker and removed every other type from every previous recipient:
  one Module type per Tinker on any number of allies.

Step 0 on the unchanged build read the verification database (group 1136 with its four spells, rule 2 present) and
the entries below: casting Module X at a second ally ended Module Y on the first ally (the stricter code rule),
while casting X at the ally that held Y ended Y and kept X (both rules agree).

## Options

- Keep the code rule: contradicts the ruling and the live log.
- Narrow the code rule to the recipient: duplicates what group 1136 already does.
- Delete the code rule and let group 1136 be the only rule.

## Decision

Delete `ReconcileModules`, its call in the 500 ms player update, the `moduleTargets` and `module` members of
`TinkerState` and the apply-hook insertion. `ActivateModule` keeps only the removal of hidden aura 707495. No SQL:
group 1136 is the rule.

Regression (class file, claims 188 259 374 376): `one_module` of 707688 and 803663 now reads the other Module on the
first ally 1 -> 1 when the Module is cast at a second ally (was 1 -> 0), with the arm that the new Module holds on the
second ally; new `one_module_same_ally` of both reads the other Module 1 -> 0 and the new Module 0 -> 1 on the same
ally; `one_module` of 680315 and 803665 (raid cast) stays 1 -> 0 on the recipient. All ok in both runs after the
change, with `ally_ap` and `ally_regen` of the four spells.

## Consequences

- A Tinker keeps one Module per ally and may keep different Module kinds on different allies, as live.
- Group 1136 is the only Module rule; a Module spell outside the group's first ranks would no longer be limited.
- Player state loses two members; no persistence or SQL change.

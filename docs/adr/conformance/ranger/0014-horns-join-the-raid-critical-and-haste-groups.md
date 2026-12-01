# 0014. Horn of War and Horn of Alacrity join the raid critical strike and haste groups

- Status: superseded by [0047](0047-horns-follow-the-cross-class-support-buff-categories.md) (owner ruling 2026-11-30)
- Date: 2026-11-27

## Context

- Horn of War `800086` and Horn of Alacrity `806360` (server Spell.dbc): "Emanate an aura for $d that grants $s1%
  increased critical strike chance / haste to party and raid members. Does not stack with similar effects." (`$s1` = 5).
  Neither has a `spell_group` row.
- The data's only grouping of such effects is the CoA raid groups with stack rule 3
  (`SPELL_GROUP_STACK_RULE_EXCLUSIVE_SAME_EFFECT`, the strongest member applies): 2000181 (critical strike, 23 members)
  and 2000182 (haste, 32 members), which already hold timed +5% casts of the Horns' shape. Owner Q-rg-10: the Horns go
  into these groups; an engine change is allowed only if it carries no global risk, otherwise the fix stays on the
  Ranger side.
- Measured (a2 prove-03, build `41d1b2a4d504`): with Chilling Presence `300958` (+3, group 2000181) the ally's crit went
  8.2075 -> 13.2075 under Horn of War (+5, stacked); with Monster Hunting `300872` (+10% melee and ranged haste, group
  2000182) the ally's swing went to 1385.28 ms = 1600 / (1.10 x 1.05) under Horn of Alacrity.
- Horn of War's crit effect is an area aura (effect 65), so its row is enough. Horn of Alacrity applies auras 192 and
  216 with `SPELL_EFFECT_APPLY_AURA` (6) on `TARGET_UNIT_CASTER_AREA_RAID` (56).
  `SpellMgr::IsEffectInSameEffectStackGroup` admitted only area-aura effects (`IsAreaAuraEffect`) for groups
  2000180-2000184, a guard that keeps a talent's personal effect (target 1, for example Glaring Rays `804257` Effect[1],
  Sun Cleric ADR 0022) out of the group. A row alone would leave Horn of Alacrity stacking.

## Options

- A. Rows only: Horn of Alacrity keeps stacking. Rejected.
- B. Rows and a Ranger-side SpellInfo rewrite of `806360` Effect[0]/[1] into `SPELL_EFFECT_APPLY_AREA_AURA_RAID` on the
  caster: the Horn becomes a pulsing area aura that follows the Ranger's range, a gameplay change beyond the stacking
  rule.
- C. Rows and a guard that also admits `SPELL_EFFECT_APPLY_AURA` on the caster's party or raid area (targets 20 and 56),
  still excluding a personal effect.

## Decision

Option C, since it has no effect on any other spell today:

- Every member of groups 2000180-2000184 (86 rows in the effective world database, 13 / 23 / 32 / 9 / 9) was read in the
  server Spell.dbc. Apart from the two Horns, none has an `SPELL_EFFECT_APPLY_AURA` effect on target 20 or 56; their
  effect-6 entries are on target 1 or 0, which the guard still excludes. Horn of War's Effect[1] (aura 24, a periodic
  energize on target 56) has that shape but no aura type of group 2000181, so the stacking code ignores it (mentor
  M-r12-1).
- No runtime correction gives a member such an effect: the code naming member ids (`SpellInfoCorrections.cpp` for 2895,
  51466 and 53379, `AscensionNecromancerContracts.cpp` for 300958 and 503738, `AscensionWitchHunterCompletion.cpp` for
  300872 and 524854) changes no effect to 6 on target 20 or 56, and the code that sets those targets
  (`AscensionCultistContracts.cpp` 561392, `SpellInfoCorrections.cpp` 59725, `AscensionStockScriptShapes.h` `PartyBuff`
  on 24604, 53434 and 64491-64495) touches no member.
- Groups outside 2000180-2000184 do not reach the changed condition.

So the change takes effect only for `806360` once its row exists. Rows: `(2000181, 800086)` and `(2000182, 806360)` in
`rev_20261127_10_ranger_horns_similar_effects.sql`.

## Consequences

- Horn of War replaces a weaker raid crit aura (gain 2 over Chilling Presence) and is replaced by none stronger than +5.
  Horn of Alacrity yields its melee and ranged haste to a stronger raid haste (Monster Hunting's +10% wins) and keeps
  its +5% spell haste where the other member has none; it yields that too to a spell-haste member of +5% or more.
- A later member of groups 2000180-2000184 with an `SPELL_EFFECT_APPLY_AURA` effect on target 20 or 56 joins the group
  for that effect as well.
- Regression `apps/coa-gameplay-test/scenarios/ranger-horns-similar-effects-no-stack.json`: Horn of War over Chilling
  Presence gives +5 in all (stacked +8), Horn of Alacrity over Monster Hunting leaves the swing at 1/1.10 (stacked
  1/1.155) and sets the cast speed to 1/1.05; each Horn alone (control) gives +5 and 1/1.05.

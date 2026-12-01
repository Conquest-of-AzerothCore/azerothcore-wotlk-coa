# 0047. Horn of War and Horn of Alacrity follow the cross-class support buff categories

- Status: accepted (owner ruling 2026-11-30, chat; supersedes Ranger ADR 0014; mentor decision M-r50)
- Date: 2026-11-30

## Context

- The merge of origin/main fd0fe7e57a brought #13237 (`06712738f2`). Its maintainer decision of 2026-11-22: a permanent
  aura and a cooldown stack; support buffs ("does not stack with similar effects", under 5 minutes) keep one per stat.
- Main sorts Horn of War 800086 into `spell_group` 2113005 and Horn of Alacrity 806360 into 2113008, both rule 1
  (`rev_20261122_01_coa_class_buff_cross_class_categories.sql`).
- [ADR 0014](0014-horns-join-the-raid-critical-and-haste-groups.md) instead put the Horns into the rule-3 raid groups
  2000181 and 2000182, which hold Slayer 300968 and the Banner of Swiftness aura 800704.
- The two rules contradict main's scenarios `class-buff-category-aura-and-cooldown-crit` and
  `class-buff-support-haste-one-at-a-time`.

## Options

- (A) Keep ADR 0014 and change main's scenarios.
- (B) Keep main's rule and remove the branch's rows, guard and regression.

## Decision

B, by the owner. "Similar effects" for the Horns means the other support buffs of the same stat:

- Horn of War keeps one with Banner of Conquest 500264, 503719, 560821, 582766 and 680876.
- Horn of Alacrity keeps one with 504215, 560946, 685029 and Tailwind 804035.
- Each Horn stacks with permanent class auras and with cooldowns.

The owner's Q-rg-10 answer `existing_groups` is reversed for the Horns only. Its general clause (engine change if no
global risk, else Ranger side) still governs ADRs 0017, 0027 to 0029, 0031, 0035 and 0037.

## Consequences

- The rows `(2000181, 800086)` and `(2000182, 806360)` (`rev_20261127_10_ranger_horns_similar_effects.sql`), the
  `raidWide` guard of `SpellMgr::IsEffectInSameEffectStackGroup` and the regression
  `ranger-horns-similar-effects-no-stack` are removed.
- `IsEffectInSameEffectStackGroup` is main's text again; the branch's only `SpellMgr.cpp` difference from main is the two
  id-gated diminishing returns rows (Blackjack 520568, Whipvine Arrow 806342).
- Claims 275 and 390 stay status 2 under the new ruling; the count of record is unchanged.
- Main's scenarios are the behaviour evidence: `class-buff-category-aura-and-cooldown-crit`,
  `class-buff-support-haste-one-at-a-time`, `class-buff-support-crit-banner-and-horn` and `ranger-horn-of-war-party-crit`.
  On build 20261130-055955 (worldserver sha256 f06492783645c9fafd1d065459f3197b07b1d1dd711e199a495f855855a41c9d), runs 20261130-060233 and 20261130-060338, `class-buff-category-aura-and-cooldown-crit`, `class-buff-support-haste-one-at-a-time` and
  `ranger-horn-of-war-party-crit` passed in both runs. `class-buff-support-crit-banner-and-horn` fails on this build in both runs, at its SETUP step (Horn of War does not reach the ally that already holds the Banner of Conquest aura). That is a defect on main, not on this branch: the branch changes nothing in the data or code of that path. Since #13264 (d65192a8e0) the ally receives Horn of War only through the Ranger's raid area aura, `Aura::UpdateTargetMap` skips a target whose existing aura fails `CanStackWith` (exclusive group rule), and the scenario's replacement expectation predates #13264 (#13237 ran without it). A diagnostic variant confirmed it: the ally keeps the Banner and has no Horn of War. The scenario is main's to fix.

## References searched

- Mentor decision M-r50. `rev_20261122_01_coa_class_buff_cross_class_categories.sql` lines 111, 135, 221 and 224.
- `git diff c090eb19f7 fd0fe7e57a -- data/sql`: no member added to groups 2000180 to 2000184.

# 0021. Skirmisher's Quiver raises critical damage of every school

- Status: accepted (owner ruling Q-inv9-1 all_schools)
- Date: 2026-11-27

## Context

Skirmisher's Quiver `801069` (server Spell.dbc, Description[enUS]; same in the community snapshots): "Increases your
Physical damage and your critical damage by $s2%." ($s1 = $s2 = 10). Effect[0] is aura 79 MiscValue 1 (Physical
damage +10%); Effect[1] is aura 163 SPELL_AURA_MOD_CRIT_DAMAGE_BONUS with MiscValue 8 (Nature only), BasePoints 9.
The engine adds aura 163 by the spell's school mask (`Unit.cpp:1746`, `2041`, `10695`), so a Physical critical hit
gained nothing.

Measured before the change (fix lane inv9 prove-01, counted pair): a forced ranged critical Quick Shot `572732`
read +10.11 / +10.09% (the Physical +10% only) against +21% (+10% Physical and the whole critical hit +10%, owner
ruling Q-rg-9 whole_crit); a forced critical Falconstrike (Nature) read about +10-11%.

Live logs (9 logs with `801069`) show no rise of the Physical critical multiplier under the quiver (1.001, 0.969,
1.070 relative against 1.10). The owner ruled that the critical damage bonus applies to every school (Q-inv9-1,
against the recommendation to keep the data).

## Options

- (A) Keep MiscValue 8: Nature crits only, as the live logs show.
- (B) MiscValue 127: every school.
- (C) MiscValue 1: Physical only; Nature crits lose the bonus.
- (D) MiscValue 9: Physical and Nature.

## Decision

Option (B). `ApplySkirmishersQuiverCriticalDamageSchools` in `ranger_archery_contracts`
(`AscensionRangerArchery.cpp`) sets Effect[1]'s MiscValue to `SPELL_SCHOOL_MASK_ALL` when the Ranger record still
holds aura 163 with MiscValue 8; any other shape logs an error. Base points are kept. No engine file, no SQL, no
client text.

## Consequences

- Every critical hit of the Ranger under the quiver gains +10% of the critical hit, whatever its school; Physical
  hits also keep the +10% Physical damage, so a Physical critical hit reads 1.10 x 1.10 = 1.21.
- This departs from the live logs, by owner ruling.
- Regression `apps/coa-gameplay-test/scenarios/ranger-skirmishers-quiver-critical-damage-every-school.json`. Run
  `20261127-230100`: native critical damage from a base of 1000 under the quiver against the control, Quick Shot
  (Physical) 1.10 and Falconstrike `806345` (Nature) 1.10; ten forced critical Quick Shots per arm, total ratio
  1.2081 against 1.21 (band 1.19-1.23).
- Class entries `801069 hit_ratio critical` (forced ranged critical Quick Shot, 1.21) and `nature_critical` (forced
  ranged critical Falconstrike, 1.10) carry claim 317 with `physical_damage`.

## References searched

coa-history raw lines of the 9 logs with `801069` (above). Community snapshots: the same tooltip sentence. Nothing
found elsewhere.

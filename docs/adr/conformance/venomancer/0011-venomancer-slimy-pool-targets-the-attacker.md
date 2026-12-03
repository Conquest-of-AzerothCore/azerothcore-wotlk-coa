# 0011. Slimy casts Beetle Slime at the attacker

- Status: accepted (mentor decision D-14, 2026-11-30)
- Date: 2026-11-30

## Context

Slimy 705998: "Direct damage taken now has a $h% chance to create a pool of Beetle Slime under the enemy." The
C-amplitude pair measured the proc firing but no pool: Beetle Slime 704347 failed with cast result 27
(SPELL_FAILED_DONT_REPORT) and no tick reached the attacker in either run.

Cause: the proc cast 704347 at the attacker's coordinates without a target. 704347 effects 0 and 1 use TargetA 53
(TARGET_DEST_TARGET_ENEMY), whose explicit target mask is TARGET_FLAG_UNIT_ENEMY, so
`SpellInfo::CheckExplicitTarget` refuses a cast without a unit (SPELL_FAILED_BAD_TARGETS), and `Spell::SendCastResult`
reports a triggered cast's failure as SPELL_FAILED_DONT_REPORT. Slimy Stingers 706001 casts the same spell at the
struck unit and its pool ticks every 2 sec.

## Options

- Cast 704347 at the attacker unit. Chosen: TargetA 53 then places the pool at the attacker's position, which is the
  tooltip's "under the enemy", and the change stays in the class event handler.
- Change 704347's targets in data. Rejected: Slimy Stingers uses the same spell correctly.

## Decision

The 705998 proc in `AscensionVenomancerEvents.cpp` casts 704347 at the attacker with the class `Cast` helper.

## Consequences

Regression: the class file entry `705998 behaviour_metric_delta tick_period` (Beetle Slime ticks on the attacker every
2000 ms after direct damage taken) and its control arm without the talent.

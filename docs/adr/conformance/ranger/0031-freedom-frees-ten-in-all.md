# 0031. Freedom frees ten in all: the caster and its nine nearest allies

- Status: accepted (mentor decision 19, M-r27; route M-r24-3)
- Date: 2026-11-28

## Context

Freedom `520628` (server Spell.dbc): "Free up to $i nearby allies within $a1 yds of you for $d" ($i = 10, 15 yd,
8 sec). Effects 0-2 are `SPELL_EFFECT_APPLY_AREA_AURA_RAID` (65) on TARGET_UNIT_CASTER, MaxAffectedTargets 10.

Measured before the change (tool lane tool15, Ranger tool ADR 1377, two runs): the caster and 11 grouped allies
standing together all held 520628 after one cast, 12 of 12.

Cause (stock engine). `UnitAura::FillTargetMap`, case `SPELL_EFFECT_APPLY_AREA_AURA_RAID`, keeps the aura owner and
every grouped unit in range (`AnyGroupedUnitInObjectRangeCheck`). `MaxAffectedTargets` is read by
`Spell::SelectImplicitAreaTargets` and two `SpellEffects.cpp` sites, never on the area aura path. 173 area-aura spells
with a cap share this behaviour across about 20 families (mentor scan); family 27 has only Freedom.

## Options

- (A) A Ranger AuraScript on 520628's `DoCheckAreaTarget` hook that accepts the caster and only the nearest grouped
  units up to the cap.
- (B) Enforce `MaxAffectedTargets` in `UnitAura::FillTargetMap` for every area aura. A global behaviour change for
  173 spells whose tooltips were not reviewed; owner ruling Q-rg-10 and the owner goal send it to the Ranger side.

## Decision

Option (A). `aura_ascension_ranger_freedom_recipients` (`AscensionRangerSecondary.cpp`) runs, for each candidate on
every target map refresh, the engine's own grouped-unit search around the caster with the same radius, drops the
caster and the units `sScriptMgr->CanUnitAssist` refuses (the engine's filter at `SpellAuras.cpp:2940-2943`), sorts the rest by exact distance to the caster with ties broken by GUID, and accepts a unit only when it ranks
among the first `MaxAffectedTargets - 1`. The caster is always accepted, so 10 units hold Freedom in all. The cap is
read from the SpellInfo. `rev_20261128_02_ranger_freedom_recipients.sql` binds the script to 520628 (no rank chain and
no earlier binding).

Who counts: the caster is one of the 10. This is the mentor's reading (decision 19, M-r27), not an owner ruling for
Freedom. ADR 0294 ("N in all", owner Q-ext2-2) concerns an explicit enemy target, not the caster. The mentor derives
from it that the stated N bounds every unit the spell reaches: the tooltip's only number is `$i` = MaxAffectedTargets,
and the aura always reaches its owner first, so 10 holders in all, the caster included.

## Consequences

- With 10 or more grouped allies in range, the caster and its 9 nearest allies are freed; the set stays the same on
  every refresh for an unchanged layout, and the next nearest ally takes a slot that a chosen ally leaves. With 9 or
  fewer allies in range nothing changes.
- An ally the engine offers but cannot aura (spell-immune) still takes a ranked slot; a unit `CanUnitAssist` refuses
  (for example a walled unit) is dropped before ranking, as in the engine. Grouped pets in range are ranked like
  players, as the engine search offers them. Target-count modifiers of MaxAffectedTargets are not read by the hook.
- Regression `ranger-freedom-ten-nearest-recipients` (11 allies at 1 to 11 yd): the caster and the allies at 1 to 9
  yd hold Freedom and the allies at 10 and 11 yd do not, 0.5 s and 3 s after the cast; the old code freed all 12, a
  deterministic failure. Control `ranger-freedom-all-recipients-below-cap`: 5 allies, all 6 freed. Verify runs
  20261128-023118 and 20261128-023321 (both PASSED).
- Class file entries `520628 freedom_cap` (11 allies, 10 holders) and `freedom_all` (5 allies, 6 holders) prove claim
  60.
- The 172 other capped area auras are an observation for the owner, not a Ranger change.

## References searched

- Combat logs (coa-history `spell 520628 --by-source`; one source, two logs that are byte-identical copies of one
  Ascension recording of 2026-08-23, so 3 real casts, 17-player raid on Shazzrah). Cast 1 applied Freedom to 10
  distinct units within 1 ms, the caster included, and the recording player "Sub" (a player, not a pet) was added
  about 1 s later with no removal before it: 11 holders at once. Cast 2 applied it to 16 distinct units within 3 ms,
  16 of the 17 raid members, from one source (no second Ranger, no overlapping cast). Cast 3 applied it to 10 together
  and never exceeded 10 concurrent holders afterwards. The only live capture therefore shows no cap enforced: 16 and
  11 holders at once, and only cast 3 stays within 10. G-11 puts the server data (tooltip, MaxAffectedTargets 10)
  ahead of a live capture, so this change follows server data and departs from recorded live behaviour (raid-wide
  Freedom on Ascension). Recorded for the owner as an observation, not a question.
- CoA Knowledge MCP: client DBC records only, no recipient count. Snapshots and videos: not searched.

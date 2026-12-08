# 0001. Stormbringer base spells in extra_spells

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: none

## Context

`CharacterAdvancement.dbc` gives Stormbringer (class 16) 173 spells. Outside it, the server grants further spells
through `AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the
Stormbringer class trainer 900016. `conformance.py audit-extra --class 16`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 37 candidates that no class file entry
accounted for, no unchained rank before the lists existed and no missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001, Knight
of Xoroth ADR 0001, Runemaster ADR 0001), a spell outside `CharacterAdvancement.dbc` enters the class spell set through
`extra_spells` with a combat log event, a live class kit listing (`ascensionsidekick data.js coaKits`), an owner
ruling, or a citation built from grant data.

## Options

- Add all 37 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive, and one is the third rank of
  a spell whose progression chain holds two ranks only.
- Leave all 37 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation, the stock passive in `excluded_extra_spells` with a
  stated reason, and leave the third rank to the audit's `unchained_ranks`. Chosen.

## Decision

`classes/stormbringer.json` gains 35 `extra_spells` entries. Each id comes from the server grant that `audit-extra`
found (`ClassSpells`, `LiveBaseline`, trainer rows); the citation supplies reachability (owner, 2026-11-12,
`spell-sets.md:61`). Every one of the 35 has a `SkillLineAbility` row on skill line 61 Lightning, 62 Wind or 63
Maelstrom (`SkillLine.dbc`), and `SkillRaceClassInfo.dbc` restricts those three lines to ClassMask 32768, class 16
only. No candidate shares its name with a class 16 `CharacterAdvancement` spell (no Dominion trap).

27 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain, carries the entry's name, and comes from a player who casts a
class 16 `CharacterAdvancement` active in the same log. The class 16 active ids share no id with the other 20 classes'
spell sets (checked 2026-12-07). Six have only a `SPELL_CAST_START` event among the qualifying actors (`500040` Call
Lightning, `707044` Storm Alert, `804020` Shock, `804724` Windride, `804763` Conjure Thunder Ale, `807849` Conjure
Thunderkeg) and two only aura events (`572399` Stabilizing Pressure, `803563` Barometric Pressure; the actor holds the
aura). Ten are logged at a higher rank of the chain (base id, logged id): `500038` 501469, `500040` 501394, `575843`
575844, `680282` 680593, `707044` 707905, `800227` 501415, `801844` 501421, `804020` 503327, `804763` 808071, `805288`
807254.

8 carry the citation `ascensionsidekick data.js coaKits Stormbringer <spec> kit, fetched 2026-09-18`. Every name matched
a kit spec equal to the `SkillLineAbility` line of the granted id (61 Lightning, 62 Wind, 63 Maelstrom):

- Lightning: `632621` Electric Ingenuity, `707365` Overload Mechanical.
- Wind: `500923` Gale Guard, `680291` Greater Call of the Wind, `806223` Razorwind.
- Maelstrom: `578311` Call of the Storm, `578316` Greater Call of the Storm, `654545` Call of the Maelstrom.

`578311` and `578316` carry `SPELL_ATTR0_DO_NOT_LOG` (0x100) in the DBC, so no log event is expected for them; the
absence of events in the other kit-cited entries is not used as evidence either way.

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `560034` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike (`ClassSpells`
  L1, `AscensionLiveBaseline`, the level 1 row of each class trainer since the migration `rev_20261205_02`), with no
  `SkillLineAbility` row, no Stormbringer kit entry, `SPELL_ATTR0_DO_NOT_LOG` (no log event expected) and no
  Stormbringer code or SQL override. Bloodmage, Cultist, Felsworn, Knight of Xoroth, Ranger, Reaper, Runemaster,
  Starcaller, Sun Cleric, Templar, Tinker, Venomancer, Witch Doctor and Witch Hunter exclude it, and Guardian excludes
  the legacy id `552011` (checked in their class files, 2026-12-07); Necromancer and Primalist list it, Necromancer
  under owner ruling Q-n1, which is scoped to Necromancer. Reversible by moving it to `extra_spells` under a ruling.
  The legacy `552011` is not granted to class 16 and has no entry.

`707906` Storm Alert Rank 3 (a trainer row at level 56 only) is not a candidate once `707044` is listed: the audit
reports it as `unchained_ranks` (same name, `Rank 3`, `covered_as=[707905]`). The progression header chains `707044` to
`707905` only (`AscensionSpellProgressionData.h:603`), so the ledger judges Rank 2; whether Rank 3 belongs in the chain
is a mentor question and is not changed here.

The Stormbringer mechanic spells in `src/server/coa/AscensionStormbringer*.cpp` that are in none of the grant sources
(Static 803102 and its Add Static helpers, the Stormflow, Drowning, Thunder Orb, Power Sphere, Wind Gate: Evacuate and
Raging Zephyr helpers, and the pet spells) are not candidates and need no entry; the generator closing check measures the resources. `804019` Summon: Air Elemental, `801839` Aeroblast, `804017`
Torrential Wrath, `802354` Updraft and `807105` Brine are granted but already covered as `@s:` pull-ins of
`CharacterAdvancement` spells.

`conformance.py audit-extra --class 16 --strict` then reports `advancement=173 extra=35 excluded=1 stock=4 unchained=1
unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- `classes/stormbringer.json` spans 173 + 35 spells in the generated set; the excluded entry stays out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log event
  would replace the citation with a stronger one.
- `632621` Electric Ingenuity is a passive whose tooltip claim is a profession skill bonus ("Enchanting skill increased
  by $s1"); it is in scope through the Lightning skill line and kit, and its measurement is a tool question.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells` and
  this ADR in the same step, and no spell with ledger clauses stays excluded.

## Amendment (2026-12-08, owner ruling Q-sb-1 A): Storm Alert Rank 3 is chained

The owner chose to chain Rank 3 `707906` (SpellLevel 56) after Rank 2 `707905`: `AscensionSpellProgressionData.h`
holds `{ 16, 707044, 707906, 56 }` and `rev_20261207_06_stormbringer_storm_alert_rank_3.sql` inserts
`spell_ranks (707044, 707906, 3)`. The third option above ("leave the third rank to the audit's
`unchained_ranks`") and the paragraph of the Decision about `707906` describe the state before that ruling.
`conformance.py audit-extra --class 16 --strict` now reports `advancement=173 extra=35 excluded=1 stock=4
unchained=0 unaccounted=0 missing_dbc=0` and exits 0 (closing check, 2026-12-08). The two lists did not change:
35 `extra_spells`, 1 `excluded_extra_spells`.

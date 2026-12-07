# 0001. Tinker base spells in extra_spells

- Status: accepted
- Date: 2026-12-05
- Mentor rulings: none needed so far (no undecided case)

## Context

`CharacterAdvancement.dbc` gives Tinker (class 28) 167 spells. Outside it, the server grants further spells through
`AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the Tinker class
trainer 900028. `conformance.py audit-extra --class 28`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 35 candidates that no class file
entry accounted for, 4 stock generic spells (Auto Shot, Dodge, Block, Auto Attack), no unchained rank and no missing
DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001,
Starcaller ADR 0001, Knight of Xoroth ADR 0001), a spell outside `CharacterAdvancement.dbc` enters the class spell set
through `extra_spells` with a combat log event, a live class kit listing (`ascensionsidekick data.js coaKits`), an
owner ruling, or a citation built from grant data and a class skill line.

## Options

- Add all 35 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive.
- Leave all 35 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation and the stock passive in
  `excluded_extra_spells` with a stated reason. Chosen.

## Decision

`classes/tinker.json` gains 34 `extra_spells` entries. Each id comes from the server grant that `audit-extra` found
(`ClassSpells`, `LiveBaseline`, trainer rows); the citation supplies reachability (owner, 2026-11-12,
`spell-sets.md:65`). Every id sits on a Tinker skill line (`SkillLineAbility` 99 Demolition, 100 Invention,
102 Mechanics; `SkillRaceClassInfo` rows 137, 138, 139 carry ClassMask 0x8000000, class 28 only), and no class 28
`CharacterAdvancement` spell carries the same name.

27 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain, carries the entry's name, and comes from a player who casts
a class 28 `CharacterAdvancement` spell other than Rocket Boots `500241` in the same log: `500232` Sticky Bomb,
`500239` Build: Sentry Turret, `500549` Scrap Shot, `504519` Build: Battle Turret X-13, `534480` Warning Shot,
`541493` Arcane Bionics, `560750` Build: Replenishment Beacon, `653234` Piercing Augmentation, `653236` Explosive
Augmentation, `680315` Greater Power Module, `706742` Power Module, `801707` Repair Shot, `801718` Deploy Blast Mine,
`801799` Build: Shield Beacon, `802175` Defibrillate, `802684` Emergency Heal, `803405` Build: Mechano-Bear, `803436`
Build: Clockwork Assistant, `803437` Build: Rusthound, `803552` Nanobot Recharger, `803658` Mana Module, `803665`
Greater Mana Module, `804690` Parachute Pack, `804707` Build: Portable Sawmill, `805351` Spanner Smash, `806157` Freeze
Ray, `807197` Discombobulate!. Eight citations are `SPELL_CAST_START` lines (cast-time spells: Scrap Shot, Battle
Turret X-13, Repair Shot, Defibrillate, Emergency Heal, Mechano-Bear, Clockwork Assistant, Rusthound); the Portable
Sawmill citation is a `SPELL_CREATE` line, the creation of its sawmill object by the caster.

7 carry the citation `ascensionsidekick data.js coaKits Tinker <spec> kit, fetched 2026-09-18`. Every name matched a
kit spec equal to the `SkillLineAbility` line of the granted id, and the kit text is the spell's own Description with
its `$` tokens dropped:

- Demolition: `804154` 'Pick Lock'.
- Invention: `653130` Aether Augmentation, `653242` Magic Augmentation, `675204` Anti-Cloaking Device.
- Mechanics: `504060` Basic Intuition, `510176` Strength Bionics, `807846` Control Mechanical.

`SPELL_ATTR0_DO_NOT_LOG` is set on `504060` Basic Intuition, so a missing log line for it proves nothing; its citation
is the kit.

Summon spells are player spells: Sentry Turret, Battle Turret X-13, Replenishment Beacon, Blast Mine, Shield Beacon,
Mechano-Bear, Clockwork Assistant, Rusthound and Portable Sawmill are cast by the Tinker and listed. The spells their
creatures cast (for example the Battle Turret X-13 `creature_template_spell` rows 503600, 503602, 503604, 503606) are
not server grants to the player, are not reported by `audit-extra`, and are not `extra_spells`; they reach the ledger,
if at all, as claims of the summoning spell's tooltip. The Mechsuit spells are `CharacterAdvancement` spells.

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `560034` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike
  (`ClassSpells` L1, `AscensionLiveBaseline`, the level 1 row of each class trainer), with no `SkillLineAbility` row,
  no Tinker kit entry and no Tinker code or SQL override. Since 2026-12-05 (`rev_20261205_02_coa_resilient_constitution_560034.sql`,
  PR #14940) it replaces `552011`, which the migration removes from every class's create spells and trainer: `552011`
  is no longer granted to Tinker, so `audit-extra` does not report it and it needs no entry. Bloodmage, Cultist,
  Felsworn, Knight of Xoroth (M-1-A2), Ranger, Reaper (mentor ruling M-r1-14), Starcaller, Sun Cleric, Templar,
  Venomancer, Witch Doctor and Witch Hunter exclude it; Necromancer and Primalist list it under owner ruling Q-n1
  (ADR 0540), which is scoped to Necromancer. Reversible by moving it to `extra_spells` under a ruling.

`conformance.py audit-extra --class 28 --strict` then reports `advancement=167 extra=34 excluded=1 stock=4
unchained=0 unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- `classes/tinker.json` spans 167 + 34 spells in the generated set; excluded entries stay out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log
  event would replace the citation with a stronger one.
- Several listed spells are utilities whose tooltips state no measurable number ('Pick Lock', Portable Sawmill,
  Parachute Pack, Anti-Cloaking Device, Defibrillate out of combat); their clauses may end as unmodelled at the ledger
  step. That is a ledger matter, not a scope matter.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells`
  and this ADR in the same step, and no spell with ledger clauses stays excluded.

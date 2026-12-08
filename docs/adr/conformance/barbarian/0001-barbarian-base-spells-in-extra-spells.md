# 0001. Barbarian base spells in extra_spells

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: none needed so far (no undecided case)

## Context

`CharacterAdvancement.dbc` gives Barbarian (class 12) 176 spells. Outside it, the server grants further spells through
`AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the Barbarian class
trainer 900012. `conformance.py audit-extra --class 12`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 23 candidates that no class file
entry accounted for, 5 stock generic spells (Dodge, Block, Dual Wield, Throw, Auto Attack), no unchained rank and no
missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001,
Starcaller ADR 0001, Knight of Xoroth ADR 0001, Tinker ADR 0001), a spell outside `CharacterAdvancement.dbc` enters the
class spell set through `extra_spells` with a combat log event, a live class kit listing (`ascensionsidekick data.js
coaKits`), an owner ruling, or a citation built from grant data and a class skill line.

## Options

- Add all 23 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive and one is a hidden helper
  passive with no tooltip, so neither has a claim to conform.
- Leave all 23 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation, and the stock passive and the helper passive in
  `excluded_extra_spells` with a stated reason. Chosen.

## Decision

`classes/barbarian.json` gains 21 `extra_spells` entries. Each id comes from the server grant that `audit-extra` found
(`ClassSpells`, `LiveBaseline`, trainer rows); the citation supplies reachability (owner, 2026-11-12,
`spell-sets.md:65`). Every id sits on a Barbarian skill line (`SkillLineAbility` 41 Brutality, 42 Headhunting,
47 Ancestry; `SkillRaceClassInfo` rows 99, 90, 89 carry ClassMask 0x800, class 12 only), and no class 12
`CharacterAdvancement` spell carries the same name.

19 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain, carries the entry's name, and comes from a player who casts a
class 12 `CharacterAdvancement` spell in the same log (no class 12 `CharacterAdvancement` rank is shared with another
class): `500002` Barbaric Whirl, `500919` Whirling Advance, `520523` Headbutt, `560543` Berserker Aura, `570122` Smash
Lock, `707763` Spirit of the Hunt, `707764` Spirit of Conflict, `707775` Spirit of Savagery, `712467` Spirit of War,
`712468` Spirit of Bloodshed, `801576` Ancestral Strike, `801755` Smash, `801758` Onslaught, `801761` Unbridled Rage,
`801768` Battle Vigor, `803814` Carnage, `804136` Throw Weapon, `804748` Ancestral Keg, `804765` Grisly Meal. Two
citations are `SPELL_CAST_START` lines (cast-time spells: Smash Lock, Throw Weapon); the Spirit of Savagery citation is
a `SPELL_AURA_APPLIED` line of its enemy aura with the Barbarian as source, the first event of a qualifying actor in the
earliest log.

2 carry the citation `ascensionsidekick data.js coaKits Barbarian <spec> kit, fetched 2026-09-18`. Each name matched a
kit spec equal to the `SkillLineAbility` line of the granted id, and the kit text is the spell's own Description with
its `$` tokens dropped:

- Brutality: `300857` Brutal Shout.
- Ancestry: `680302` Enduring Shout.

`SPELL_ATTR0_DO_NOT_LOG` is set on every rank of both shouts, so their missing log lines prove nothing; their citation
is the kit.

Summons: `804748` Ancestral Keg is a player spell (Effect 50, gameobject 9000118, a type 22 spellcaster object whose
spell 570762 Ancestral Keg the allies use); it is listed, and the object's spell is not. The Barbarian's other summon,
the Honored Ancestor (creature 51265, summoned by `804834` Ancestor's Call, taught by the `CharacterAdvancement` spell
`804729`), and Spear Thrower `574321` and Clanlord's Totem `804737` are `CharacterAdvancement` spells, not candidates.
The Honored Ancestor's own spells are not server grants to the player, are not reported by `audit-extra`, and are not
`extra_spells`; they reach the ledger, if at all, as claims of the summoning spell's tooltip. The Spirits are not
summons: four are enemy area auras (Effect 129), and Spirit of Bloodshed `712468` is a self aura with a periodic
trigger `712681`.

It gains 2 `excluded_extra_spells` entries (`{"spell", "name", "reason"}`):

- `560034` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike
  (`ClassSpells` L1, `AscensionLiveBaseline`, the level 1 row of each class trainer), with no `SkillLineAbility` row,
  no Barbarian kit entry and no Barbarian code or SQL override. Since 2026-12-05
  (`rev_20261205_02_coa_resilient_constitution_560034.sql`, PR #14940, ADR 1537) it replaces `552011`, which the
  migration removes from every class's create spells and trainer: `552011` is no longer granted to Barbarian, so
  `audit-extra` does not report it and it needs no entry. Bloodmage, Cultist, Felsworn, Knight of Xoroth (M-1-A2),
  Ranger, Reaper (mentor ruling M-r1-14), Starcaller, Sun Cleric, Templar, Tinker, Venomancer, Witch Doctor and Witch
  Hunter exclude it; Necromancer and Primalist list it under owner ruling Q-n1 (ADR 0540), which is scoped to
  Necromancer. Reversible by moving it to `extra_spells` under a ruling.
- `561174` Axe Throw CD Fixer: a hidden helper passive with no tooltip claim to conform. Its Attributes are 0x1C0
  (PASSIVE, DO_NOT_DISPLAY, DO_NOT_LOG), its Description is empty, it has no `SkillLineAbility` row and no kit entry,
  and only `AscensionLiveBaselineData.h:26` (`{12, 0, 561174}`) grants it, with no `ClassSpells` or trainer row. Its one
  effect is an `ADD_PCT_MODIFIER` aura on `SPELLMOD_COOLDOWN`, base -100%, whose family 18 class mask (word 1, 0x40000)
  selects Throw Weapon (`804136` and its seven ranks), Javelin Toss `504217`, Bonzo Axe `572114` and Rapid Throw
  `807236`. Its behaviour is therefore measured through those spells' own claims, as Primalist excludes its internal
  passive `574306` Animal Spirit Visual Aura. Reversible by moving it to `extra_spells` under a ruling.

`conformance.py audit-extra --class 12 --strict` then reports `advancement=176 extra=21 excluded=2 stock=5
unchained=0 unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- `classes/barbarian.json` spans 176 + 21 spells in the generated set; excluded entries stay out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log
  event would replace the citation with a stronger one.
- Some listed spells are utilities whose tooltips state no measurable combat number (Smash Lock, Ancestral Keg, Grisly
  Meal out of combat); their clauses may end as unmodelled at the ledger step. That is a ledger matter, not a scope
  matter.
- Excluding `561174` does not change the server grant: the `AscensionLiveBaseline::Spells` loop in
  `AscensionCompat.cpp` (line 1528) still adds it to class 12 characters, so Throw Weapon claims are measured with
  whatever the server grants. Whether the reference character holds it at measurement time is a ledger-step check.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells`
  and this ADR in the same step, and no spell with ledger clauses stays excluded.

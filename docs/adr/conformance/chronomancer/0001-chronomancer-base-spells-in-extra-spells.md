# 0001. Chronomancer base spells in extra_spells

- Status: proposed
- Date: 2026-12-08
- Mentor rulings: one pending (Rewind 801294, see "Infinite Clone and Rewind")

## Context

`CharacterAdvancement.dbc` gives Chronomancer (class 22) 169 spells, the same 169 that the live-client capture holds
(`docs/coa/chronomancer-completion.md`, reconstruction policy of 2026-09-19). Outside it, the server grants further
spells through `AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the
Chronomancer class trainer 900022. `conformance.py audit-extra --class 22`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 31 candidates that no class file
entry accounted for (30 active spells and the passive 560034), 4 stock generic spells, no unchained rank and no
missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001,
Starcaller ADR 0001, Knight of Xoroth ADR 0001, Tinker ADR 0001, Pyromancer ADR 0001), a spell outside
`CharacterAdvancement.dbc` enters the class spell set through `extra_spells` with a combat log event, a live class kit
listing (`ascensionsidekick data.js coaKits`), an owner ruling, or a citation built from grant data and a class skill
line.

None of the 31 candidates is among the 99 spells that `chronomancer-completion.md` closes as unobtainable: that list
holds another Epoch id (801275), not the granted 801270, and no other candidate id.

## Options

- Add all 31 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive.
- Leave all 31 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation and the stock passive in
  `excluded_extra_spells` with a stated reason. Chosen.

## Decision

`classes/chronomancer.json` gains 30 `extra_spells` entries. Each id comes from the server grant that `audit-extra`
found (`ClassSpells` lines 421-450 of `AscensionCustomClassData.h`, trainer rows 1896-1925 of
`rev_20260923_05_coa_class_trainer_core.sql`); the citation supplies reachability (owner, 2026-11-12,
`spell-sets.md:71`). Every id sits on a Chronomancer skill line (`SkillLineAbility` 79 Infinite, 80 Artificer,
81 Time; `SkillRaceClassInfo` rows 119, 120, 121 carry ClassMask 0x200000, class 22 only), and no class 22
`CharacterAdvancement` spell carries the same name.

25 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain and comes from a player who casts a class 22
`CharacterAdvancement` spell (210 rank ids, none shared with another class): `503875` Discordance, `510236` Fray
Magic, `520043` Past Mistakes, `520175` Wand of Time, `572631` Moment's Reprieve, `572633` Accelerate, `680307`
Greater Chromie's Wisdom, `680389` Temporal Resilience, `680390` Temporal Swiftness, `680456` Temporal Restoration,
`706969` Chronostasis, `800669` Do Over, `800856` Decomposition, `801270` Epoch, `801303` Reverse Wound, `801304`
Hasten, `801523` Chromie's Wisdom, `802229` Time Out!, `804418` Unmake, `804461` Babify, `804490` Roll Back, `804492`
Infinite Clone, `804495` Resynchronize, `804753` Teleport: Caverns of Time, `1200006` Hourglass of Time. Seven
citations are `SPELL_CAST_START` lines (cast-time spells: Discordance, Do Over, Epoch, Reverse Wound, Unmake, Babify,
Teleport: Caverns of Time), the other 18 `SPELL_CAST_SUCCESS` lines. For 24 of them the caster casts a class 22
`CharacterAdvancement` spell in the same log. Teleport: Caverns of Time has a single event in the archive
(2026-08-23, Danzichrono); that player, under the same GUID `0x00000000000BFF59`, casts the class 22 spells Ripple
806296 and Buy Time 520188 on 2026-08-04, not in the same log.

5 carry the citation `ascensionsidekick data.js coaKits Chronomancer <spec> kit, fetched 2026-09-18`. Every name
matched a kit spec equal to the `SkillLineAbility` line of the granted id:

- Time: `572391` Nozdormu's Wisdom, `572396` Greater Nozdormu's Wisdom, `583403` Temporal Return, `706973`
  Backtrack.
- Artificer: `572632` Decelerate.

`SPELL_ATTR0_DO_NOT_LOG` is set on every rank of `572391` Nozdormu's Wisdom, on `572396` Greater Nozdormu's Wisdom and
on `572632` Decelerate, so a missing log line for them proves nothing; their citation is the kit. Temporal Return and
Backtrack have no log event and no DO_NOT_LOG bit; the kit and the grant data carry them, and no exclusion rests on
missing log events. The kit text of Greater Nozdormu's Wisdom ("Share Nozdormu's Wisdom with an allied player,
increasing their Intellect by.") reads like the single-target rank's text, where the installed Description says "with
all party and raid members"; the name, the spec, the class skill line and the grant rows agree.

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `560034` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike
  (`ClassSpells` L1, `AscensionLiveBaseline`, the level 1 row of each class trainer), with no `SkillLineAbility` row,
  no Chronomancer kit entry and no Chronomancer code or SQL override. Its DBC Attributes 0x150 carry PASSIVE and
  `SPELL_ATTR0_DO_NOT_LOG`. Since 2026-12-05 (`rev_20261205_02_coa_resilient_constitution_560034.sql`, PR #14940) it
  replaces `552011`, which the migration removes from every class's create spells and trainer: `552011` is no longer
  granted to Chronomancer, so `audit-extra` does not report it and it needs no entry. Bloodmage, Cultist, Felsworn,
  Knight of Xoroth (M-1-A2), Pyromancer, Ranger, Reaper (mentor ruling M-r1-14), Runemaster, Starcaller, Sun Cleric,
  Templar, Tinker, Venomancer, Witch Doctor and Witch Hunter exclude it (Guardian excludes `552011`); Necromancer and
  Primalist list it under owner ruling Q-n1 (ADR 0540), which is scoped to Necromancer. Reversible by moving it to
  `extra_spells` under a ruling.

### Infinite Clone and Rewind

Infinite Clone `804492` (Effect 140 FORCE_CAST) casts `801299`, which summons creature 50071 Infinite Clone
(Effect 28) and teaches the player Rewind `801294` (Effect 36 LEARN_SPELL); `AscensionCompat.cpp` lists `{801294,
804492}` in `SpellsTaughtByKnownSpells`. Creature 50071 (`npc_ascension_infinite_clone`,
`AscensionChronomancerMovement.cpp:22`) and Unstable Chronoglass creature 506015 (`:23`, summoned by the
`CharacterAdvancement` spell `503836`) have no `creature_template_spell` rows; the helper spells around them (704154,
45204, 572883, 506638, 503870) are cast by the server for the summon and are not grants. Rewind is a player spell:
the kit Time spec lists it with its Description, and Chronomancer players cast it in the archive. `audit-extra` does
not read `SpellsTaughtByKnownSpells`, so Rewind is not a candidate and is not in this list.
Pending mentor ruling M-1 (Rewind as an `extra_spells` entry with a log citation, or Rewind left as a
clause of Infinite Clone).

`conformance.py audit-extra --class 22 --strict` then reports `advancement=169 extra=30 excluded=1 stock=4
unchained=0 unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- `classes/chronomancer.json` spans 169 + 30 spells in the generated set; excluded entries stay out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log
  event would replace the citation with a stronger one.
- Several listed spells are utilities whose tooltips state no measurable combat number (Temporal Return, Teleport:
  Caverns of Time, Hourglass of Time, Do Over and Resynchronize out of combat); their clauses may end as unmodelled at
  the ledger step. That is a ledger matter, not a scope matter.
- Epoch's Description carries `@s:804488:0@`, so Sands of Time `804488` is pulled into the generated set with it.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells`
  and this ADR in the same step, and no spell with ledger clauses stays excluded.

# 0001. Runemaster base spells in extra_spells

- Status: accepted (Branded citation form accepted by the controller, C-7)
- Date: 2026-12-05
- Mentor rulings: none

## Context

`CharacterAdvancement.dbc` gives Runemaster (class 32) 170 spells. Outside it, the server grants further spells through
`AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells`, `AscensionCompatData::TaughtAbilities` and the
`trainer_spell` rows of the Runemaster class trainer 900032. `conformance.py audit-extra --class 32`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 41 candidates that no class file entry
accounted for, no unchained rank and no missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001, Knight
of
Xoroth ADR 0001, Starcaller ADR 0001), a spell outside `CharacterAdvancement.dbc` enters the class spell set through
`extra_spells` with a combat log event, a live class kit listing (`ascensionsidekick data.js coaKits`), an owner ruling,
or
a citation built from grant data.

## Options

- Add all 41 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive.
- Leave all 41 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation and the stock passive in `excluded_extra_spells`
  with
  a stated reason. Chosen.

## Decision

`classes/runemaster.json` gains 40 `extra_spells` entries. Each id comes from the server grant that `audit-extra` found
(`ClassSpells`, `LiveBaseline`, `TaughtAbilities`, trainer rows); the citation supplies reachability (owner, 2026-11-12,
`spell-sets.md:61`).

24 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain, carries the entry's name, and comes from a player who casts a
class 32
`CharacterAdvancement` active in the same log: `500288` Runeshroud, `520269` Leyfeed, `534803` Palm Sigil: Fire,
`561236` Etching of the Leylines, `561239` Etching of the Dextrous, `561242` Greater Etching of the Leylines, `561243`
Greater Etching of the Magi, `561260` Inscription: Leyline, `653022` Weapon Engraving: Fire, `653218` Weapon Engraving:
Earth, `653222` Weapon Engraving: Air, `653264` Weapon Engraving: Ice, `653265` Weapon Engraving: Arcane, `707146`
Runeblade, `502824` Primordial Blast, `800995` Ley Lock, `803757` Runic Tattoos: Earth, `803783` Runic Tattoos: Water,
`502829` Elemental Burst, `802630` Runic Tattoos: Air, `803679` Resonance Rune, `805382` Palm Sigil: Earth, `807822`
Cryobrand, `807835` Runic Tattoos: Frost. Six of them have only a `SPELL_CAST_START` event among the
qualifying actors (`520269`, `534803`, `800995`, `802202`, `803679`, `805382`) and one only an aura event of its rank
(`807834`, logged as `807835`; the actor holds the aura).

15 carry the citation `ascensionsidekick data.js coaKits Runemaster <spec> kit, fetched 2026-09-18`. Every name matched
a
kit spec equal to the `SkillLineAbility` line of the granted id (116 Glyphic, 117 Engravement, 119 Riftblade); no
candidate
shares its name with a class 32 `CharacterAdvancement` spell:

- Riftblade: `500639` Palm Sigil: Water, `524930` Ice Rune, `561265` Leyline Adjustment, `805380` Palm Sigil: Arcane,
  `805381` Palm Sigil: Frost, `807013` Palm Sigil: Wind.
- Glyphic: `560295` Etching of the Magi, `560316` Homebound Runestone, `561241` Greater Etching of the Dextrous,
  `804674` Scrying Orb, `807823` Whisperwind, `807828` Cinderwake.
- Engravement: `653213` Weapon Engraving: Water, `801106` Runic Tattoos: Fire, `803748` Runic Tattoos: Arcane.

1 carries a talent-snapshot and grant citation: `707717` Branded, a level 50 passive of the Engravement tree taught by
`AscensionTaughtAbilityData.h:49` under `707876` Power Overwhelming (a `CharacterAdvancement` spell). It is a talent
node of
the live game (`ascensionsidekick data.js` talent id 9802, level 50, auto-granted; `bindmysoul talents.normalized.json`
node
32-85-10-8; fetched 2026-09-18). It is a passive with `SPELL_ATTR0_DO_NOT_LOG` and no `SkillLineAbility` row, so no log
event
or skill line exists to cite.

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `560034` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike (`ClassSpells`
  L1,
  `AscensionLiveBaseline`, the level 1 row of each class trainer since the migration `rev_20261205_02`), with no
  `SkillLineAbility` row, no Runemaster kit entry, `SPELL_ATTR0_DO_NOT_LOG` (no log event expected) and no Runemaster
  code or
  SQL override. Bloodmage, Cultist, Felsworn, Knight of Xoroth, Ranger, Reaper, Starcaller, Sun Cleric, Templar,
  Venomancer, Witch Doctor and
  Witch Hunter leave it out (checked in their class files, 2026-12-05); Necromancer and Primalist list it, Necromancer
  under owner ruling
  Q-n1, which is scoped to Necromancer. Reversible by moving it to `extra_spells` under a ruling. The legacy `552011` is
  no longer granted to any class
  and has no entry.

The sigil resource spells `500282`, `500271` and `500285` (`AscensionCustomResourceData.h:74-76`) and the Echoes spells
(`521211`, `712325` `CharacterAdvancement`; `712389` pulled in by the `@s:712389:0@` mark of `521211`) are in none of
the grant
sources: they are not candidates and need no entry; the generator closing check measures the resources.

`SPELL_ATTR0_DO_NOT_LOG` is set on `560034` and `707717` only; no other candidate carries it.

`conformance.py audit-extra --class 32 --strict` then reports `advancement=170 extra=40 excluded=1 stock=6 unchained=0
unaccounted=0 missing_dbc=0` and exits 0.

## Rank roots without ledger clauses

Twelve `extra_spells` ids carry no clause of their own in the ledger: `534803`, `561237`, `561260`, `707141`, `800732`,
`801094`, `801106`, `801107`, `802202`, `803748`, `805380`, `807834`. Each is the first spell of a rank chain in
`AscensionSpellProgressionData.h` (`{32, <root>, <rank>, <level>}`); the class map judges the rank a level 60 character
holds (`classes.class_spells`, `max_rank`), and the clauses sit on that rank, where the ledger holds 1 to 4 claim
entries for each:

| root | name | held rank at level 60 | rank level | clauses on the held rank |
|---|---|---|---|---|
| `534803` | Palm Sigil: Fire | `534807` | 50 | 4 |
| `561237` | Etching of the Dextrous | `561240` | 60 | 2 |
| `561260` | Inscription: Leyline | `561263` | 52 | 3 |
| `707141` | Runeblade | `573447` | 60 | 3 |
| `800732` | Primordial Blast | `502827` | 56 | 1 |
| `801094` | Runic Tattoos: Earth | `803758` | 58 | 2 |
| `801106` | Runic Tattoos: Fire | `803752` | 60 | 2 |
| `801107` | Runic Tattoos: Water | `803785` | 48 | 3 |
| `802202` | Elemental Burst | `502834` | 60 | 1 |
| `803748` | Runic Tattoos: Arcane | `803762` | 60 | 2 |
| `805380` | Palm Sigil: Arcane | `807323` | 50 | 4 |
| `807834` | Runic Tattoos: Frost | `807838` | 58 | 2 |

No root is a gap: a root needs no clause of its own while its held rank carries them. The other 28 `extra_spells` ids
are their own held rank and carry clauses directly. `560034` Resilient Constitution, the only excluded spell, has no
ledger clause either, as the Decision section says.

## Consequences

- `classes/runemaster.json` spans 170 + 40 spells in the generated set; the excluded entry stays out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log event
  would replace the citation with a stronger one.
- Branded is judged from its own tooltip (guaranteed critical strike of the next Runic Brand after Power Overwhelming);
  its citation form is new and awaits the mentor.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells` and
  this
  ADR in the same step, and no spell with ledger clauses stays excluded.

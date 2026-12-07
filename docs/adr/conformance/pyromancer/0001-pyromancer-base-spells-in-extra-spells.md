# 0001. Pyromancer base spells in extra_spells

- Status: proposed
- Date: 2026-12-07
- Mentor rulings: one pending (Echo of Nozdormu ranks, see "Echo of Nozdormu ranks")

## Context

`CharacterAdvancement.dbc` gives Pyromancer (class 24) 173 spells. Outside it, the server grants further spells through
`AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the Pyromancer class
trainer 900024. `conformance.py audit-extra --class 24`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 30 candidates that no class file
entry accounted for, 4 stock generic spells, 9 unchained ranks (Echo of Nozdormu Rank 2-10) and no missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001,
Starcaller ADR 0001, Knight of Xoroth ADR 0001, Tinker ADR 0001), a spell outside `CharacterAdvancement.dbc` enters the
class spell set through `extra_spells` with a combat log event, a live class kit listing (`ascensionsidekick data.js
coaKits`), an owner ruling, or a citation built from grant data and a class skill line.

## Options

- Add all 30 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive.
- Leave all 30 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation and the stock passive in
  `excluded_extra_spells` with a stated reason. Chosen.

## Decision

`classes/pyromancer.json` gains 29 `extra_spells` entries. Each id comes from the server grant that `audit-extra`
found (`ClassSpells` lines 501-530 of `AscensionCustomClassData.h`, trainer rows 2206-2234 of
`rev_20260923_05_coa_class_trainer_core.sql`); the citation supplies reachability (owner, 2026-11-12,
`spell-sets.md:65`). Every id sits on a Pyromancer skill line (`SkillLineAbility` 85 Incineration, 86 Flameweaving,
87 Draconic; `SkillRaceClassInfo` rows 125, 126, 127 carry ClassMask 0x800000, class 24 only), and no class 24
`CharacterAdvancement` spell carries the same name.

24 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain and comes from a player who casts a class 24
`CharacterAdvancement` spell in the same log: `504707` Ember Skin, `504720` Ashen Skin, `560749` Cauterize, `570170`
Greater Seal of Alysrazor, `680387` Magma Skin, `681314` Dragon Skin, `706867` Phoenix Rebirth, `800103` Eruption,
`800196` Seal of Alysrazor, `800792` Explode, `800806` Cinderheart, `800808` Spellburn, `801911` Flame Step, `801915`
Flames of Neltharion, `802119` Draconic Invocation, `803546` Supernova, `803819` Kindle, `803950` Lava Shard, `804231`
Reborn from Ash, `805476` Cindergrip, `805500` Blaze, `1119751` Descension of Thaurissan, `1119754` Descension of
Executus, `1119901` Descension of Ragnaros. Seven citations are `SPELL_CAST_START` lines (cast-time spells: Phoenix
Rebirth, Explode, Cinderheart, Flames of Neltharion, Kindle, Reborn from Ash, Cindergrip), Descension of Executus is
cited by a `SPELL_AURA_APPLIED` line of its party aura, and the other 16 by `SPELL_CAST_SUCCESS` lines. The three Descension spells are logged
under their live names "Ascension of Thaurissan", "Ascension of Executus" and "Ascension of Ragnaros" with the same
spell ids (1119751, 1119754, 1119953); the installed `Spell.dbc` names them "Descension of ...", and the kit uses the
live names too. As for Necromancer's renamed entries, the citation keeps the logged name.

5 carry the citation `ascensionsidekick data.js coaKits Pyromancer <spec> kit, fetched 2026-09-18`. Every name matched
a kit spec equal to the `SkillLineAbility` line of the granted id, and the kit text is the spell's own Description with
its `$` tokens dropped:

- Incineration: `804662` Melt Lock.
- Flameweaving: `570121` Conjure Campfire, `803649` Seal of Al'ar, `804868` Flame Seeker, `808060` Greater Seal of
  Al'ar.

`SPELL_ATTR0_DO_NOT_LOG` is set on every rank of `803649` Seal of Al'ar and on `808060` Greater Seal of Al'ar, so a
missing log line for them proves nothing; their citation is the kit. Conjure Campfire, Melt Lock and Flame Seeker have
no log event and no DO_NOT_LOG bit; the kit and the grant data carry them, and no exclusion rests on missing log events.

Summon spells: the three Pyromancer summons are `CharacterAdvancement` spells, not candidates: Phoenix Egg `800796`
(Effect 28, creature 50258 Phoenix), Roaring Pyre `704278` (creature 50359) and Firestorm `802791` (creature 52258),
all routed through `AscensionPyromancerSummons.cpp`. The spells those creatures cast or that the player casts on their
behalf (for example 706855, 803704) are not server grants to the player, are not reported by `audit-extra`, and are
not `extra_spells`. Draconic Aspect `802117` is pulled in by the `@s:802117:0@` mark of the `CharacterAdvancement`
passive `92128`; Echo of Nozdormu Rank 1 `802174` by the `@s:802174:0@` mark of `520937`.

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `560034` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike
  (`ClassSpells` L1, `AscensionLiveBaseline`, the level 1 row of each class trainer), with no `SkillLineAbility` row,
  no Pyromancer kit entry and no Pyromancer code or SQL override. Since 2026-12-05
  (`rev_20261205_02_coa_resilient_constitution_560034.sql`, PR #14940) it replaces `552011`, which the migration removes
  from every class's create spells and trainer: `552011` is no longer granted to Pyromancer, so `audit-extra` does not
  report it and it needs no entry. Bloodmage, Cultist, Felsworn, Knight of Xoroth (M-1-A2), Ranger, Reaper (mentor
  ruling M-r1-14), Starcaller, Sun Cleric, Templar, Tinker, Venomancer, Witch Doctor and Witch Hunter exclude it;
  Necromancer and Primalist list it under owner ruling Q-n1 (ADR 0540), which is scoped to Necromancer. Reversible by
  moving it to `extra_spells` under a ruling.

### Echo of Nozdormu ranks

The talent `520937` Echo of Nozdormu ("Transforms your Explode into Echo of Nozdormu.") makes
`AscensionPyromancer::Refresh` teach every rank of `PyromancerEchoRanks` (`AscensionPyromancerData.h:103-104`) whose
spell level the player has reached, Rank 1 `802174` always (PR #7440), and replace each known Explode rank with the
highest one. A level 60 Pyromancer casts Rank 10 `567590`. Trainer 900024 also offers Rank 2-10 with a
`ReqAbility1` chain (PR #6840 gates them to the Draconic specialization and the talent).

No rank chain source of the tool holds these ranks: `AscensionSpellProgressionData.h` has no `802174` row,
`AscensionTalentReplacementData.h` has no class 24 row, and `spell_ranks` has no `802174` chain. `audit-extra` therefore
reports Rank 2-10 as `unchained_ranks` (same name as the covered `520937` and `802174`, `Rank N` text). They need no
`extra_spells` entry: the ability is in scope through `520937`, and `--strict` does not count unchained ranks.

The generated set reads Rank 1 at the `@s:802174:0@` mark (`$m1` 144 instead of 1297 at Rank 10), the gap that
[ADR 1500](../../1500-talent-replacement-ranks-are-chains-in-the-conformance-tool.md) closed for Knight of Xoroth.
Pending mentor ruling (tool extension reading the Echo chain, a Guardian-style Rank 10 entry, or
Rank 1 kept).

`conformance.py audit-extra --class 24 --strict` then reports `advancement=173 extra=29 excluded=1 stock=4
unchained=9 unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- `classes/pyromancer.json` spans 173 + 29 spells in the generated set; excluded entries stay out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log
  event would replace the citation with a stronger one.
- Several listed spells are utilities whose tooltips state no measurable number (Conjure Campfire, Melt Lock, Flame
  Seeker, Phoenix Rebirth and Reborn from Ash out of combat); their clauses may end as unmodelled at the ledger step.
  That is a ledger matter, not a scope matter.
- Until the Echo ruling, Echo of Nozdormu value clauses read Rank 1.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells`
  and this ADR in the same step, and no spell with ledger clauses stays excluded.

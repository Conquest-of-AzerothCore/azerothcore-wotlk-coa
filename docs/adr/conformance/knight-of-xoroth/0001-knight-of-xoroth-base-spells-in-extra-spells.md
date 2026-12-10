# 0001. Knight of Xoroth base spells in extra_spells

- Status: accepted
- Date: 2026-12-02
- Mentor rulings: M-1-A1, M-1-A2, M-1-A3, M-1-B

## Context

`CharacterAdvancement.dbc` gives Knight of Xoroth (class 17) 170 spells. Outside it, the server grants further spells
through `AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the
Knight of Xoroth class trainer 900017. `conformance.py audit-extra --class 17`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 36 candidates that no class file
entry accounted for, 11 unchained ranks (Warbringer Rank 2-6, Shieldgore Rank 2-7) and no missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001,
Starcaller ADR 0001), a spell outside `CharacterAdvancement.dbc` enters the class spell set through `extra_spells`
with a combat log event, a live class kit listing (`ascensionsidekick data.js coaKits`), an owner ruling, or a
citation built from grant data and a class skill line (Felsworn's Fel Rifts, Reaper's Dominion).

## Options

- Add all 36 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive.
- Leave all 36 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation and the stock passive in
  `excluded_extra_spells` with a stated reason. Chosen.

## Decision

`classes/knight_of_xoroth.json` gains 35 `extra_spells` entries. Each id comes from the server grant that
`audit-extra` found (`ClassSpells`, `LiveBaseline`, trainer rows); the citation supplies reachability (owner,
2026-11-12, `spell-sets.md:61`).

24 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain, carries the entry's name, and comes from a player who casts
a class 17 `CharacterAdvancement` active in the same log: `500020` Flesh Hook, `500904` Sever, `706589` Mark of
Korth'azz, `707693` Mark of Blaumeux, `712460` Greater Mark of Blaumeux, `800168` Skulltaker, `800169` Snarl, `800340`
Meatsaw, `801002` Unleash Pestilence, `801016` Infernal Strike, `801042` Flay Corpse, `801059` Flames of Xoroth,
`802344` Pestilence of Famine, `802345` Pestilence of War, `803334` Melt, `803667` Mark of Rivendare, `803671` Mark of
Zeliek, `803730` Greater Mark of Rivendare, `803731` Greater Mark of Zeliek, `803889` Hellrider, `804683` Hell's Forge,
`804703` Xorothian Warsteed, `804773` Drag Through Hell, `804774` Dreadsteed Portal.

6 carry the citation `ascensionsidekick data.js coaKits Knight of Xoroth <spec> kit, fetched 2026-09-18`. Every
name matched a kit spec equal to the `SkillLineAbility` line of the granted id (64 War, 65 Hellfire, 66 Defiance):

- War: `680300` Greater Mark of Korth’azz, `801053` Pestilence of Conquest.
- Defiance: `801067` Imprison, `804168` Hellbound Leash, `804345` Demon's Blood, `807730` Demonic Power.

`804345` Demon's Blood: the kit text is the Description of its buff `800999`, which the 804345 Description embeds
(`@s:800999:0@`); no other class 17 grant carries the name, so the match reaches 804345. `680300`: the kit text is the
spell's own aura tooltip.

5 carry a grant and skill-line citation: `704964` Bloodrider, `804702` Dreadrider's Stomp, `804704` Hellfire Trample,
`804785` Hellfire Stirrups, `804788` Hellfire Advance. They have no kit entry (the kit lists the three specializations
only). Each is granted only to class 17 (`ClassSpells`, trainer 900017) and sits on skill line 526 Mounted Combat, which
`SkillRaceClassInfo` restricts to class 17 (ClassMask 0x10000), which the class file's `skill_lines` already lists, and
which holds the `CharacterAdvancement` active `807247` Hellbound Charge. The db.exil.es export
(`skill_line_ability.csv`, 2026-09-13) has the same rows. `704964` carries `SPELL_ATTR0_DO_NOT_LOG`. Each citation names
mentor ruling M-1-A1; the form is the one of Reaper's Dominion (M-r1-13) and Starcaller's Mu'sha's Blessing (M-1-A3).

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `552011` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike
  (`ClassSpells` L1, `AscensionLiveBaseline`, the level 1 row of each class trainer), with no `SkillLineAbility` row,
  no Knight of Xoroth kit entry, no log event and no Knight of Xoroth code or SQL override. Bloodmage, Cultist,
  Felsworn, Ranger, Reaper (mentor ruling M-r1-14), Starcaller, Sun Cleric, Templar, Witch Doctor and Witch Hunter
  leave it out; Necromancer and Primalist list it under owner ruling Q-n1 (ADR 0540), which is scoped to Necromancer.
  Reversible by moving it to `extra_spells` under a ruling (mentor ruling M-1-A2, as Starcaller M-1-A3).

The log citations of `500904`, `801016`, `803667`, `804774` and `802345` were checked against the raw logs (M-1-A2):
each cited line exists, the logged id is a rank of the entry's chain, and the actor casts class 17 abilities in the same
log.

`707666` Impcaller and `520292` Hellfire Bellows are not listed (M-1-A3): they are the replacement spells of the talents
`706755` and `807587` and reach the ledger as claims of those talents (`@s:<id>:0@` expansion), as Reaper's Shudder
Scythe and Wraith Claw do.

`SPELL_ATTR0_DO_NOT_LOG` is set on `704964`, `804345` and `807730`, so a missing log line for them proves nothing; their
citation is the kit or the grant data.

The 11 unchained ranks need no entry: `802582`-`802586` and `806869`-`806874` are ranks of Warbringer `802581` and
Shieldgore `804353`, which the server grants through `AscensionTalentReplacementData.h` under the talents `570727` and
`301302`. `AscensionSpellProgressionData.h` holds no chain for them, so the generated set judges Rank 1 of both (M-1-B);
see Consequences. The server already teaches and casts the right ranks (`SynchronizeTalentReplacements`,
`AscensionCompat.cpp:1160-1260`); the gap is in the tool only.

`conformance.py audit-extra --class 17 --strict` then reports `advancement=170 extra=35 excluded=1 stock=7 unchained=11
unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- `classes/knight_of_xoroth.json` spans 170 + 35 spells in the generated set; excluded entries stay out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log
  event would replace the citation with a stronger one.
- Warbringer and Shieldgore are judged at Rank 1 until the conformance tool reads multi-rank `TalentReplacements` rows
  as rank chains (mentor ruling M-1-B, option a: a tool extension, finished-class snapshots byte-identical, guide 9.7);
  a level 60 value claim for either is not counted from Rank 1 numbers. Adding header chain rows for them was rejected:
  it would change the server through the restore loop, battleground catch-up, charge roots, the client spell patch and
  the class ability list, with no defect behind it.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells`
  and this ADR in the same step, and no spell with ledger clauses stays excluded.

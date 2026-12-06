# 0001. Guardian base spells in extra_spells

- Status: accepted
- Date: 2026-12-03
- Mentor rulings: M-1-A1, M-1-A2, M-1-A3

## Context

`CharacterAdvancement.dbc` gives Guardian (class 18) 182 spells. Outside it, the server grants further spells
through `AscensionCompatData::ClassSpells`, `AscensionCompatData::UnresolvedTrainerSpells`,
`AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the Guardian class trainer 900018.
`conformance.py audit-extra --class 18` ([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md))
reported 55 candidates that no class file entry accounted for, no unchained rank and no missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001,
Starcaller ADR 0001, Knight of Xoroth ADR 0001), a spell outside `CharacterAdvancement.dbc` enters the class spell set
through `extra_spells` with a combat log event, a live class kit listing (`ascensionsidekick data.js coaKits`), an
owner ruling, or a citation built from grant data and a class skill line.

## Options

- Add all 55 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive, and 14 are lower ranks of
  the two Ballads that a level 60 Guardian never casts.
- Leave all 55 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation, the Ballads by the rank cast at level 60, and
  the stock passive in `excluded_extra_spells` with a stated reason. Chosen.

## Decision

`classes/guardian.json` gains 40 `extra_spells` entries. Each id comes from the server grant that `audit-extra`
found (`ClassSpells`, `UnresolvedTrainerSpells`, `LiveBaseline`, trainer rows); the citation supplies reachability
(owner, 2026-11-12, `spell-sets.md:65`). Every id sits on a Guardian skill line (`SkillLineAbility` 67 Vanguard,
68 Inspiration, 69 Gladiator; `SkillRaceClassInfo` ClassMask 0x20000, class 18 only).

24 carry an Ascension combat log citation (`<date> <time>, spell <logged id> <name>, Ascension combat log, private
archive`). Each logged id is a rank of the entry's chain, carries the entry's name, and comes from a player who casts
a class 18 `CharacterAdvancement` spell in the same log: `500168` Raise Shield, `500170` Advance, `500257` Shield
Challenge, `500260` Standard of Recovery, `500547` Standard of Spellwarding, `574340` Ballad of the Conqueror,
`574364` Ballad of the Dragonslayer, `582533` Fire Protection, `582536` Greater Fire Protection, `653131` Spiked
Reinforcement, `653277` Weighted Reinforcement, `653279` Jagged Reinforcement, `704159` Shield of Denial, `800311`
Pulverize, `800316` Reprisal, `800317` Tower Formation, `800319` Standard of Valiance, `800346` Standard of Supremacy,
`802197` Battle Rush, `802284` Ram, `803130` Line Formation, `803417` Assault Formation, `804691` Cavalry Charge,
`805150` Broad Sweep. The three Reinforcement citations are `SPELL_CAST_START` lines, the only events of those spells; a
player-initiated cast start by a qualifying class 18 actor proves reachability (M-1-A2, as Knight of Xoroth M-1-A2
accepted 804774 Dreadsteed Portal on a `SPELL_CAST_START` line). If a log citation is ever withdrawn, the same-spec kit
listing is the recorded fallback. The spot-check of five citations (500168, 802284, 704159, 653277, 804691) found every
line, a logged id in the entry's chain and an actor casting class 18 abilities in that log (M-1-A3).

16 carry the citation `ascensionsidekick data.js coaKits Guardian <spec> kit, fetched 2026-09-18`. Every name
matched a kit spec equal to the `SkillLineAbility` line of the granted id, the kit text is the spell's own
Description, and no class 18 `CharacterAdvancement` spell carries the same name:

- Vanguard: `300856` Honor, `500269` Unyielding Stand, `572904` Shoulder The Burden, `680280` Greater Honor,
  `707170` Turn The Blade, `803895` Guard.
- Inspiration: `500344` Assume Peak Posture, `504149` Chivalry, `504910` Heroic Resolve, `574339` Reclaim Standards,
  `653278` Poised Reinforcement, `653280` Magic Reinforcement, `706805` Standard of Might, `707372` Triumphant,
  `804723` Call To Arms, `806220` Linebreaker.

`SPELL_ATTR0_DO_NOT_LOG` is set on `300856`, `504149`, `504910`, `574339`, `680280` and `707372`, so a missing log line
for them proves nothing; their citation is the kit.

Ballads (M-1-A1): the talent `505344` Inspiring Leader makes `AscensionGuardianTalents.cpp` replace Pulverize and Broad
Sweep
by the highest Ballad of the Conqueror and Ballad of the Dragonslayer rank whose spell level the player has reached,
and removes the other ranks. At level 60 that is Rank 9, `574340` and `574364` (spell level 58), which are listed.
The 14 lower ranks granted to class 18 (`501066`-`501074`, `572717`-`572719`, `574341`, `574363`) need no entry:
`audit-extra` reports them as unchained ranks of the listed Rank 9 spells. No progression or talent replacement
header chains the Ballads, and the talent's Description holds no `@s:` mark, so without these two entries no Ballad
clause would reach the ledger. Mentor ruling M-1-A1 accepts exactly these two entries; both citations end with `; mentor
ruling M-1-A1`. The level policy judges the class at 60, where Rank 9 is the one a player casts: the 16 ranks would add
14 value claims no level 60 player casts, and excluding all would leave a reachable ability without a clause (Exxoguard
casts Conqueror 97 and Dragonslayer 148 times, Evolution 343 and 248, `SPELL_CAST_SUCCESS`, in the cited logs).

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `552011` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike
  (`ClassSpells` L1, `AscensionLiveBaseline`, the level 1 row of each class trainer), with no `SkillLineAbility` row,
  no Guardian kit entry, no log event and no Guardian code or SQL override. Bloodmage, Cultist, Felsworn, Knight of
  Xoroth, Ranger, Reaper (mentor ruling M-r1-14), Starcaller, Sun Cleric, Templar, Venomancer, Witch Doctor and Witch
  Hunter leave it out; Necromancer and Primalist list it under owner ruling Q-n1 (ADR 0540), which is scoped to
  Necromancer. Reversible by moving it to `extra_spells` under a ruling. Checked again in M-1-A3: `{N, 1, 552011}`
  appears 21 times in `AscensionCustomClassData.h` (all custom classes) and no `AscensionGuardian*` file names it.

`conformance.py audit-extra --class 18 --strict` then reports `advancement=182 extra=40 excluded=1 stock=6
unchained=14 unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- `classes/guardian.json` spans 182 + 40 spells in the generated set; excluded entries stay out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log
  event would replace the citation with a stronger one.
- The Ballads are judged at Rank 9 only. A generated scenario that learns `574340` or `574364` directly must also
  hold `505344` Inspiring Leader, since the talent synchronisation removes a Ballad the talent does not want. The
  class file maps `574340` and `574364` in `spell_weapon_sets` to the weapon set `Inspiration Ballads`, whose
  `weapon_set_spells` learn `505344` ([ADR
  1182](../../1182-a-weapon-set-can-learn-the-spells-it-needs-to-be-equipped.md),
  ADR 0002); `505344` itself stays on `Inspiration`, because `check_weapon_set_relearns` refuses a scenario that
  learns a set spell the set already holds.
- Ballad probe (the M-1-A1 condition; runs 20261203-190559, two scenarios generated from the Ballad hit scenarios
  with `Inspiration Ballads`): after the base steps and before the Ballads are learned `574340` is known and
  `574364` is not; after learning both and a 1500 ms wait both are known, and the scenarios cast them 246 and 245
  times (`spell_cast_count`) with every cast step completed. The set route holds the Ballads without
  `800311` Pulverize or `805150` Broad Sweep in the set, so no per-spell prerequisite field is needed.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells`
  and this ADR in the same step, and no spell with ledger clauses stays excluded.

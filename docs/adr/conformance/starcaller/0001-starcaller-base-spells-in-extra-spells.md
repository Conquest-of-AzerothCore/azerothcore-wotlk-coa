# 0001. Starcaller base spells in extra_spells

- Status: accepted
- Date: 2026-12-01
- Mentor rulings: M-1-A1, M-1-A2, M-1-A3

## Context

`CharacterAdvancement.dbc` gives Starcaller (class 26) 207 spells. Outside it, the server grants further spells
through `AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the
Starcaller class trainer 900026. `conformance.py audit-extra --class 26`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 33 candidates that no class file
entry accounted for, no unchained rank and no missing DBC record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002, Ranger ADR 0001, Reaper ADR 0001), a
spell outside `CharacterAdvancement.dbc` enters the class spell set through `extra_spells` with a combat log event, a
live class kit listing (`ascensionsidekick data.js coaKits`), an owner ruling, or, as Felsworn's Fel Rifts and
Reaper's Dominion do, a citation built from grant data and a class skill line.

## Options

- Add all 33 candidates to `extra_spells`. Rejected: one is a class-neutral stock passive.
- Leave all 33 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the class abilities in `extra_spells` with a checked citation and the stock passive in
  `excluded_extra_spells` with a stated reason. Chosen.

## Decision

`classes/starcaller.json` gains 32 `extra_spells` entries. Each id comes from the server grant that `audit-extra`
found (`ClassSpells`, `LiveBaseline`, trainer rows); the citation supplies reachability (owner, 2026-11-12,
`spell-sets.md:61`).

28 carry the citation `ascensionsidekick data.js coaKits Starcaller <spec> kit, fetched 2026-09-18`. Every name
matched a kit spec equal to the `SkillLineAbility` line of the granted id (91 Moon Guard, 92 Moon Priest,
93 Sentinel, 502 Warden); Arcane Protection is listed in the Moon Guard and Warden kits and cites Moon Guard, its
skill line:

- Moon Guard (7): `570217` Eclipse of Fury, `573343` Arcane Protection, `573348` Greater Arcane Protection,
  `801126` Celestial Aegis, `801181` Celestial Cleave, `804386` Command, `807731` Lunar Authority.
- Moon Priest (10): `300255` Celestial Mind, `520869` Elune's Purification, `570124` Grace of the Moon,
  `574360` Aspect of the Moonwell, `680301` Greater Celestial Mind, `800370` Moonwell Splash, `800386` Lunar
  Eclipse, `801793` Tidal Rebirth, `801795` Celestial Awakening, `801990` Hand of Elune.
- Sentinel (6): `524643` Huntress Saber, `680220` Huntress Shot, `800501` Stellar Drift, `801132` Lunar Lance,
  `801972` Moon Arrow, `805356` Aspect of the Huntress.
- Warden (5): `800496` Celestial Strike, `800510` Aspect of the Stars, `801127` Starsunder, `801128` Aspect of the
  Warden, `802797` Vigil of the Moon.

Four carry another citation:

- `575039` Silverstream (no kit entry under this name): combat log citation
  `2026-08-23 22:35:10.356, spell 575051 Silverstream, Ascension combat log, private archive`; 575051 is rank 5 of the
  575039 chain, and the same player casts Moonflow, a `CharacterAdvancement` active of class 26, in that log. Grant:
  `AscensionCustomClassData.h:607` (`ClassSpells` L32), trainer L32, skill line 92 Moon Priest.
- `800292` Mu'sha's Blessing (mentor ruling M-1-A3): grant and skill-line citation, `AscensionCustomClassData.h:595` (`ClassSpells` L12),
  `rev_20260923_05_coa_class_trainer_core.sql:2614` (trainer 900026, L12), `SkillLineAbility` 86449 on line 92 Moon
  Priest with ClassMask 0x2000000 (class 26 only). The Moon Priest kit lists the same text ("Increases your swimming
  speed by %, and allows you to breathe underwater at all times.") under the name "Flask of Moonwell Water", which no
  `Spell.dbc` record carries; the name differs, so the kit is not cited.
- `573711` Starcaller Auto Shot Range and `805527` Starcaller Range Passive: hidden passives
  (`SPELL_ATTR0_DO_NOT_DISPLAY`, `SPELL_ATTR0_DO_NOT_LOG`) granted only to class 26 (`AscensionCustomClassData.h:581`
  and `:585`, `ClassSpells` L1) and learned on login by `AscensionStarcaller.cpp:369` (PR #11178). They have no
  `SkillLineAbility` row, no trainer row and no kit entry; as for Dominion and Fel Rifts, the citation is the grant
  data plus a mentor ruling (M-1-A1, M-1-A2). They are the only class-only grants over the whole `ClassSpells` array
  that carry `SPELL_ATTR0_DO_NOT_DISPLAY`, so no other class file had to decide one.
  - `573711`: effect aura 107 `SPELLMOD_RANGE` on Auto Shot 75, 35 + 10 = 45 yd; its text ("Matches auto shot range to
    their abilities.") states the same, so DBC and text agree.
  - `805527`: effect 1 aura 107 `SPELLMOD_RANGE` +15 on Moon Arrow, Starfire Shot, Trueshot, Huntress Shot and
    Starfire Barrage (30 to 45 yd); issues #9278 and #10106 report the live 45 yd range. The text ("Gives Celestial
    Strike a chance to proc Scattered Stars.") matches neither effect: effect 0 is a dummy aura with no trigger spell and
    no code consumer, the sentence is template text shared with 706391 and 804380, and 164 Celestial Strike events in
    the archived combat logs show 2 same-timestamp Scattered Stars applications, below a 10% chance. Under the trust
    order live, then DBC, then text, the expectation is the range effect; the text clause is recorded at status 2 with
    a text-align note, no server change. The generated clause stays a claim; if the owner rules that the text governs,
    it moves to status 5.

It gains 1 `excluded_extra_spells` entry (`{"spell", "name", "reason"}`):

- `552011` Resilient Constitution: a class-neutral stock passive granted to all 21 custom classes alike
  (`ClassSpells` L1, `AscensionLiveBaseline`, the level 1 row of each class trainer), with no `SkillLineAbility` row,
  no Starcaller kit entry and no Starcaller code or SQL override. Bloodmage, Cultist, Felsworn, Ranger, Reaper
  (mentor ruling M-r1-14), Sun Cleric, Templar, Witch Doctor and Witch Hunter leave it out; Necromancer and Primalist
  list it under owner ruling Q-n1 (ADR 0540), which is scoped to Necromancer. Reversible by moving it to
  `extra_spells` under a ruling.

`SPELL_ATTR0_DO_NOT_LOG` is set on `300255`, `680301`, `807731`, `573711` and `805527`, so a missing log line for them
proves nothing; their citation is the kit or the grant data.

## Consequences

- `classes/starcaller.json` spans 207 + 32 spells in the generated set; excluded entries stay out of the
  ledger.
- A kit citation matches by name only (the snapshot carries no spell ids); the id is the server grant's, and a log
  event would replace the citation with a stronger one. Archived combat logs hold events for most of the kit-cited
  spells by name.
- The lists are living data: a ruling that moves a spell in or out updates `extra_spells` / `excluded_extra_spells`
  and this ADR in the same step, and no spell with ledger clauses stays excluded.

## Amendment 2026-12-02: Lunar Phase driver 524781 (mentor ruling M15-2)

`audit-extra` lists spells that `ClassSpells`, `AscensionLiveBaseline` and the class trainer grant. The Lunar Phase driver
`524781` is granted by code instead: `AscensionStarcaller.cpp:303-304` (`Refresh`) casts it on holders of Lunar Eclipse
`800386` that lack the aura, so the audit cannot list it and the first decision above never covered it. A generator
with no label is a gap in the closing check, so M15-2 requires it in the class spell set.

- `classes/starcaller.json` gains one `extra_spells` entry, `524781` Lunar Phase, cited from the code grant (the
  citation names the file and lines, the 4000 ms amplitude of the periodic effect of `706301` and the ruling).
- `starcaller_clauses.json` gains the clause "Passively gain 1 stack of Lunar Phase every $706301t1 sec." for
  `524781`, linked to the lot X behaviour labels `tick_before_4s`, `tick_first`, `tick_second` and `driver_granted`.
- `conformance.py audit-extra --class 26 --strict` now reports `extra=33 excluded=1 unaccounted=0 missing_dbc=0`.
- The spell set grows to 207 + 33 spells. The kit-citation limits of the Consequences section still hold; the new
  entry's citation is code, not a kit listing or a log event.

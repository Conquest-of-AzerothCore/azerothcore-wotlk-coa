# 0029. Blackjack saps players for 8 seconds

- Status: accepted (mentor decision 15, M-r22-2)
- Date: 2026-11-28

## Context

Blackjack `520568` (server Spell.dbc): "Knock an enemy over the head, sapping them for $520568d (8 sec vs players)."
DurationIndex 64 (40 s, `$d`), Effect[1] aura 12 SPELL_AURA_MOD_STUN with EffectMechanic 30 (MECHANIC_SAPPED),
SpellFamilyName 27 (Ranger). Measured before the change (fix lane inv12, enemy player race 2, PvP on): 9791 ms left
0.2 s after the cast, still present at 9.6 s, gone at 10.4 s, so 10 s on a player. On a creature the 40 s duration is
proved (s5a prove-06).

Cause (stock engine). `GetDiminishingReturnsGroupForSpell` puts MECHANIC_SAPPED in DIMINISHING_DISORIENT, a
duration-limited group. `GetDiminishingReturnsLimitDuration` has no entry for 520568 and returns the default 10 s;
`Spell.cpp` passes it to `Unit::ApplyDiminishingToDuration`, which caps the duration before the diminishing factor
when a player caster hits a player target.

## Options

- (A) One branch gated on spell 520568 in `GetDiminishingReturnsLimitDuration`, beside the six existing CoA
  8-second player limits (Frogduck 991522, Stone Grip 800145, Gaze of Ysera 806148, Amphibimorph 500952, Hir'eek's
  Jinx 803325, Scarlet Delirium).
- (B) A Ranger AuraScript that shortens the aura on a player target. It would rebuild the limit-then-diminish order the
  engine already applies, duplicating engine logic for one spell.

## Decision

Option (A): `if (spellproto->SpellFamilyName == 27 && spellproto->Id == 520568) return 8 * IN_MILLISECONDS;` after the
six precedents in `SpellMgr.cpp`, with the same one-line tooltip comment. The function is a pure lookup on group and
spell; the branch changes no other spell's limit and keeps every later step (diminishing levels, factor, immunity).
It meets owner ruling Q-rg-10 ("engine change allowed if no global risk"); no shared calculation changes.

## Consequences

- An enemy player is sapped for 8 s before diminishing returns; a creature keeps 40 s.
- Known and accepted, as for the six precedents: the limit also applies to creatures flagged
  `CREATURE_FLAG_EXTRA_ALL_DIMINISH` when the caster is a player (`Unit::ApplyDiminishingToDuration`), so such a
  creature is sapped for 8 s.
- Regression `ranger-blackjack-eight-seconds-versus-players` (level 60, Elude 801345 set before each cast): on an enemy
  player the sap has 7791 ms left 0.2 s after the cast, is present at 7.6 s and gone at 8.4 s; the control on Kobold
  Vermin 6 has 39794 ms left at 0.2 s and is present with 31579 to 31582 ms left at 8.4 s. Passed twice (verify runs
  20261128-014018 and 20261128-014055 at e2d12609ba).
- Class file entries `520568 player_lasts` and `player_ends` prove claim 44, with the proved `sap_duration` creature
  entry (40 s) as control.

## References searched

- Combat logs (coa-history): one Blackjack application in 186 logs, broken by a spell (SPELL_AURA_BROKEN_SPELL); it
  shows no duration on a player.
- Snapshots and CoA Knowledge: nothing beyond the tooltip and the server DBC.

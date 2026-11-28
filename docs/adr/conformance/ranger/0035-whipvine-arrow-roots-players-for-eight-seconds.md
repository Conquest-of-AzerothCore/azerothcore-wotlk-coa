# 0035. Whipvine Arrow roots players for 8 seconds

- Status: accepted (mentor decision 23, M-r31-3)
- Date: 2026-11-28

## Context

Whipvine Arrow `806342` (server Spell.dbc 4e4ed9ba): "Launch an arrow with magical vines attached to it at your
target, dealing ${$m2+0+$RAP*.33} Nature damage and rooting them for $d (8 sec vs players)." DurationIndex 64 (40 s,
`$d`), Effect[0] aura 26 SPELL_AURA_MOD_ROOT with EffectMechanic 7 (MECHANIC_ROOT), CastingTimeIndex 90 (1700 ms),
Speed 25, SpellFamilyName 27 (Ranger). Measured before the change (s5b prove-04, runs 298fae034761 and 361bccd53f9f,
enemy player race 2, PvP on): the root was still present 9521 ms after the cast, more than 6.7 s after it landed,
in both runs. On a creature the 40 s duration is proved (`root_creature`).

Cause (stock engine). `GetDiminishingReturnsGroupForSpell` puts MECHANIC_ROOT in DIMINISHING_CONTROLLED_ROOT
(DIMINISHING_ROOT when triggered), both duration-limited groups. `GetDiminishingReturnsLimitDuration` has no entry for
806342 and returns the default 10 s; `Spell.cpp` passes it to `Unit::ApplyDiminishingToDuration`, which caps the
duration before the diminishing factor when a player caster hits a player target.

## Options

- (A) One branch gated on spell 806342 in `GetDiminishingReturnsLimitDuration`, after the Blackjack row (Ranger ADR
  0029) and the six earlier CoA 8-second player limits.
- (B) A Ranger AuraScript that shortens the aura on a player target. It would rebuild the limit-then-diminish order the
  engine already applies, duplicating engine logic for one spell.

## Decision

Option (A): `if (spellproto->SpellFamilyName == 27 && spellproto->Id == 806342) return 8 * IN_MILLISECONDS;` directly
after the Blackjack row in `SpellMgr.cpp`, with the same one-line tooltip comment. The function is a pure lookup on
group and spell, called only from `Spell.cpp`; the branch changes no other spell's limit and keeps every later step
(diminishing levels, factor, immunity). It meets owner ruling Q-rg-10 ("engine change allowed if no global risk");
no shared calculation changes.

## Consequences

- An enemy player is rooted for 8 s before diminishing returns; a creature keeps 40 s.
- Known and accepted, as for the precedents: the limit also applies to creatures flagged
  `CREATURE_FLAG_EXTRA_ALL_DIMINISH` when the caster is a player (`Unit::ApplyDiminishingToDuration`), so such a
  creature is rooted for 8 s.
- Regression `ranger-whipvine-eight-seconds-versus-players` (level 60, caster 15 yd from the target, one Advantage
  stack): the root lands 2750 ms after the cast on the enemy player (7741 ms left 3009 ms after the cast), is present
  7621 ms after it lands and gone 8410 ms after it lands; the control on Kobold Vermin 6 lands 2734 ms after the cast
  (39725 ms left at 3009 ms) and is present with 31563 ms left 8437 ms after it lands. Passed twice on one build
  (verify runs 20261128-033538 and 20261128-033622).
- Class file entries `806342 root_player_lasts` and `root_player_ends` prove claim 380, with the proved
  `root_creature` entry (40 s) as control.

## References searched

- Combat logs (coa-history): 0 events for 806342 and for "Whipvine Arrow" in 186 logs; no player duration evidence.
- CoA Knowledge: the `spell:806342` client record carries the same tooltip and DurationIndex 64.
- Snapshots: 806342 appears in acquisition lists only (ascension-data, bindmysoul), with no duration data.

# 0013. Skirmisher carries its Toxic Dart damage and tick rate aura

- Status: accepted (mentor decision M-r7-1, fix note N14; owner Q-sql-1 row 12)
- Date: 2026-11-27

## Context

- Skirmisher `92115` (server Spell.dbc): "Increases the damage and tick rate of Toxic Dart by $500022s1%." Its own
  effects are a dummy, a 10 s periodic trigger and an armor ignore against poisoned targets. The modifiers live only
  in `500022`: Effect[0] aura 108 `SPELLMOD_ACTIVATION_TIME` -30%, Effect[1] aura 108 `SPELLMOD_DOT` +30%, class mask
  `0x8000` (Toxic Dart).
- The talent tree grants `92115` only (CharacterAdvancement row 2196, `SpellbookTreeSpellData.h`); nothing in the
  repository grants `500022`. Fix-lane runs read Toxic Dart's period at 2987.5 ms with `92115` learned against 2100,
  and 2100 with `500022` set directly.

## Options

- A. A Ranger AuraScript on `92115` that adds and removes `500022`.
- B. A `spell_linked_spell` aura link `(92115, 500022, 2)`, the channel the Ranger's Elude and Skirmish already use.

## Decision

Option B (owner Q-sql-1 row 12): `rev_20261127_09_ranger_skirmisher_toxic_dart.sql`. The link applies `500022` with
Skirmisher's aura and removes it with it (`SpellAuras.cpp:1273-1325`), so it follows learning and unlearning.

## Consequences

- With Skirmisher, Toxic Dart ticks every 2100 ms instead of 3000 ms (12 ticks in 24 s instead of 9) and each tick
  deals 30% more. The Toxic Dart ranged haste factor of Ranger ADR 0006 applies before the -30%.
- Regression `apps/coa-gameplay-test/scenarios/ranger-skirmisher-toxic-dart-tick-rate.json`: control 3000 ms and 9
  ticks; Skirmisher learned: `500022` present, 2100 ms, 12 ticks, mean tick 1.30 times the control's within the
  G-19 band; unlearning removes `500022`.

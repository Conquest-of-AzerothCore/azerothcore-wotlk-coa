# 0003. Ranger attack power coefficients from the tooltips

- Status: accepted (mentor decisions M-r2-1, M-r2-3, M-r2-4, M-r2-5; owner Q-r1-1 authorizes the coefficient rows)
- Date: 2026-11-27

## Context

The Ranger (class 21) conformance run on the owner's DBC set (Spell.dbc sha256 `4e4ed9ba1c2e`) raised power-term
alerts for eight spells. A three-arm measurement reproduced them at level 60 on the first rank of each chain: a base
arm (Daggers set, attack power 291, ranged attack power 240), an arm with fixture QA Test +1000 RaP `300114` (Effect[0]
aura 124) and an arm with fixture Test Blessing of Might `619740` (Effect[0] aura 99), both set by harness `set_aura`
as precondition fixtures (G-21 point 6). Counted pair `20261127-162923` / `20261127-163256`, worldserver rev
`1c5cf3880b1b`, binary sha256 `d02bb3dc3b403da6`, no flip.

| Spell | Tooltip term | Effect | Engine stat | Measured slope (99%) | Expected slope |
|---|---|---|---|---|---|
| Neurotoxin Arrow `500071` | `$RAP*0.360687` | e0 school damage | ranged (`USES_RANGED_SLOT`) | 0.0004 [-0.0035, 0.0043] | 0.375 |
| Incendiary Shot `524870` | `$RAP*0.27` | e0 school damage | ranged | 0.012 [-0.034, 0.057] | 0.259 |
| Quel'dorei Poison `586212` (text of `560802`) | `$RAP*.15` per tick | e0 periodic damage | melee (DmgClass 1, no ranged slot) | -0.002 [-0.010, 0.005] | 0.120 |
| Hookshot `800360` | `$AP*0.4785` | e0 school damage | melee (family 27, no ranged mask) | 0 exact | 0.350 |
| Emerald Arrow `804712` | `$RAP*0.2` | e0 school damage | ranged | 0.0000 [-0.0010, 0.0009] | 0.208 |
| Whipvine Arrow `806342` | `$RAP*.33` | e1 school damage | ranged | 0.000 [-0.005, 0.005] | 0.264 |
| Woodland Arrow `806368` | `$RAP*0.35` | e0 school damage | ranged | -0.0001 [-0.0011, 0.0008] | 0.332 |
| Ravage `803851` | `$AP*0.080055` per tick | e0 periodic damage (bleed) | melee | 0 exact | 0.064 |

Expected slopes are the coefficient times the same run's multiplier (class tuning aura `887009` -20% against creatures,
Advantage spell modifiers, and the armor read for Physical direct hits). None of the eight ids or their first ranks has
a `spell_bonus_data` row, a script that adds a power term, a coefficient spell modifier reaching its family flags, or a
nonzero `EffectBonusMultiplier`. `Unit::SpellDamageBonusDone` takes the attack power coefficient from `ap_bonus`
(direct) or `ap_dot_bonus` (periodic) and selects ranged attack power when `UseRangedAttackPowerForDamage` is set, or
for a ranged weapon spell whose damage class is not melee. Serrated Shot `500073` already has its row and measures
0.2000 = 0.25 x 0.8 exactly (mentor M-r2-2: already works).

## Options

- A `spell_bonus_data` row per spell, keyed on the first rank, with the tooltip coefficient in the column the
  engine reads, and Ranger C++ that selects ranged attack power where the engine would not.
- A Ranger script adding the term at damage time: a second channel next to the native one, and the existing Ranger
  rows already use `spell_bonus_data`.
- No change: every tooltip states the term explicitly, and the measured slopes are 0.

## Decision

`data/sql/updates/pending_db_world/rev_20261127_05_ranger_power_coefficients.sql` adds `ap_bonus` 0.360687, 0.27,
0.4785, 0.2, 0.33 and 0.35 for `500071`, `524870`, `800360`, `804712`, `806342`, `806368`, and `ap_dot_bonus` 0.15
and 0.080055 for `586212` and `803851`, with `direct_bonus` and `dot_bonus` 0 (no tooltip names a spell power term).
The coefficients are the tooltip tokens of Spell.dbc `4e4ed9ba1c2e`. `SpellMgr::GetSpellBonusData` falls back to the
first rank, so ranks `802394`-`802397`, `803859`-`803864`, `806921`-`806924` and `806444`-`806448` follow by the chain;
`802398`, `806925` and `572579` are above level 60 (M-r1-9) and outside the verdict.

`ranger_secondary_contracts::OnLoadSpellCustomAttr` (`AscensionRangerSecondary.cpp`) sets
`UseRangedAttackPowerForDamage` for `586212` next to `801935`, so its row reads ranged attack power as the learned
spell's tooltip (`560802`: `+$RAP*.15` every `$586212T1` sec) states. The row without the flag would read melee
attack power; the flag without the row adds nothing (M-r2-4).

## Consequences

- The nine three-arm scenarios move into the gameplay catalog as `scenarios/ranger-<spell>-power-arms.json`, judged by
  `check_ranger_power_coefficients.py`: the stated-stat slope inside the G-19 band around coefficient x m (m = base
  probe / (1000 + coefficient x base stat), times the armor read for Physical direct hits), its 99% half-width at
  most 0.8 of half the band, and the other-stat slope interval holding 0 (the control; for `586212` the attack power
  arm proves the stat flag). Nature and Fire hits are read as landed plus resisted damage
  (`spell_damage_with_resist_total` over `spell_log_count`, non-critical; `periodic: true` for Quel'dorei Poison's
  ticks), because the level-60 dummy resists them: average resist 12% read by `spell_resist_chance` (the linear
  monster resistance, M-r4-1), absorbs 0 (each arm reads `spell_absorb_total` and the checker asserts 0). Landed
  plus resisted is the damage before target mitigation, which coefficient x m describes (M-r2-5, M-r4-1, M-r4-2).
  Incendiary Shot and Quel'dorei Poison set their fixtures to amounts 10000 and 5000 (harness `set_aura` `amount`)
  and cast 20 and 10 times per arm for that precision. Serrated Shot's scenario stays as the positive control of an
  existing row.
- Hits of these spells grow by the stated power term, ranks included by the first-rank fallback.
- Observations not acted on (M-r2-10): Whipvine Arrow's base hit sits below its model, and Quel'dorei Poison's per-cast
  tick mean spreads from 87 to 112.

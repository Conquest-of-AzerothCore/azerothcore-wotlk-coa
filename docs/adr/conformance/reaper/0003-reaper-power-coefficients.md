# 0003. Reaper attack power coefficients from the tooltips

- Status: accepted (mentor decisions M-r2-1 to M-r2-5)
- Date: 2026-11-30

## Context

The Reaper (class 30) conformance run on the owner's DBC set (Spell.dbc sha256 `4e4ed9ba1c2e`) left four tooltip
attack power terms without effect. A two-arm measurement reproduced them at level 60 on the rank each chain teaches by
level 60: a base arm (Harvest set, polearm `15811`, attack power 394) and an arm with fixture Test Blessing of Might
`619740` (Effect[0] aura 99, attack power 1394), set by harness `set_aura` as a precondition fixture (G-21 point 6),
each with its own level-60 dummy 36. Counted pairs `20261130-123551` / `20261130-123705` (Requiem, Siphon Essence)
and `20261130-123938` / `20261130-124011` (Deathchaser, Spectre Stride), worldserver rev `66e4985fff62`, binary
sha256 `7a07bf1aae72`, no flip. Slopes are pooled over the pair, landed plus resisted damage.

| Spell (rank cast, first rank) | Tooltip term | Effect | Engine stat | Measured slope (99%) | Expected |
|---|---|---|---|---|---|
| Requiem `806844`, `805717` | `$AP*0.4` | e0 school damage | melee | 0.0026 [-0.0038, 0.0090] | 0.400 |
| Siphon Essence `807740`, `806125` | `$AP*0.310294` | e1 health leech | melee | -0.0001 [-0.0003, 0.0001] | 0.310 |
| Deathchaser `573053`, `805190` | `$AP*.08` per tick | e0 periodic damage | melee | 0.0016 [-0.0015, 0.0047] | 0.080 |
| Spectre Stride `802426`, `801624` | `$AP*0.5` | `803742` e1 damage | melee | -0.0100 [-0.0354, 0.0155] | 0.500 |

Expected slopes are the coefficient times the run's multiplier; the `spell_damage_done` probe read 1000 in both arms
for every spell, so the multiplier was 1.0 and the engine added no attack power term at all. None of the ids or
their first ranks has a `spell_bonus_data` row, a script that adds a power term, a family-36 coefficient spell
modifier, or a nonzero `EffectBonusMultiplier`. `Unit::SpellDamageBonusDone` takes the attack power coefficient from
`ap_bonus` (direct) or `ap_dot_bonus` (periodic); the health leech goes through it as a direct amount, and the
periodic amount is computed once per application. Every Spectre Stride rank deals no damage itself: its Effect[0]
`SPELL_EFFECT_TRIGGER_MISSILE_SPELL_WITH_VALUE` passes the rank's value to `803742`, whose hit carries the damage.

## Options

- A `spell_bonus_data` row per chain, keyed on the first rank (on `803742` for Spectre Stride), with the tooltip
  coefficient in the column the engine reads.
- A Reaper script adding the term at damage time: a second channel next to the native one, and the existing Reaper
  rows (Soulrend, Soulslam) already use `spell_bonus_data`.
- No change: every tooltip states the term explicitly, and the measured slopes are 0.

## Decision

`data/sql/updates/pending_db_world/rev_20261130_10_reaper_power_coefficients.sql` adds:

| Entry | Spell | Column | Value |
|---|---|---|---|
| `805717` | Requiem, first rank | `ap_bonus` | 0.4 |
| `806125` | Siphon Essence, first rank | `ap_bonus` | 0.310294 |
| `805190` | Deathchaser, first rank | `ap_dot_bonus` | 0.08 |
| `803742` | Spectre Stride damage | `ap_bonus` | 0.5 |

`direct_bonus` and `dot_bonus` stay 0 (no tooltip names a spell power term). The coefficients are the tooltip tokens
of Spell.dbc `4e4ed9ba1c2e`. `SpellMgr::GetSpellBonusData` falls back to the first rank, so ranks `806840`-`806844`,
`807737`-`807740` and `560428`, `560429`, `561032`-`561034`, `573052`, `573053` follow by the chain; every Spectre
Stride rank (`801624`, `802422`-`802428`) triggers `803742` and shares its row. Requiem `806845` and Spectre Stride
`802427`, `802428` are learned above level 60 (G-32, G-33) and outside the verdict.

## Consequences

- Four two-arm scenarios join the gameplay catalog as `scenarios/reaper-<spell>-power-arms.json`, judged by
  `check_reaper_power_coefficients.py`: the attack power slope inside the G-19 band (+-5%) around coefficient x m
  (m = base probe / (1000 + coefficient x base attack power)) and its 99% half-width at most 0.8 of half the band.
  Each casts the level-60 rank and keeps the `first_rank_spell` probe that the bonus lookup falls back on. Samples are
  landed plus resisted damage (`spell_damage_with_resist_total` over `spell_log_count`, non-critical; `periodic:
  true` for Deathchaser's ticks), because the level-60 dummy resists Shadow and Frost (average resist 12% read by
  `spell_resist_chance`); absorbs 0 (each arm reads `spell_absorb_total` and the checker asserts 0). The dummies
  stand in front of their casters (Deathchaser and Spectre Stride need facing). The fixture carries amount 5000
  (harness `set_aura` `amount`) for the precision Deathchaser and Spectre Stride need. The exploratory scenarios of
  the measurement are replaced by these.
- After the change, counted pair `20261130-125715` / `20261130-125845` (binary sha256 `415fec41515231a8`) measured
  Requiem 0.40028 / 0.39994 (band 0.37980-0.41978), Siphon Essence 0.31020 / 0.31021 (0.29471-0.32573), Deathchaser
  0.08035 / 0.07989 (0.07596-0.08396) and Spectre Stride 0.51094 / 0.50070 (0.47500-0.52500), no flip.
- Hits of these spells grow by the stated power term, ranks included by the first-rank fallback. Anima Ambusher
  `705424` takes a share of the `803742` landed damage and grows with it, as its tooltip implies; its value claims
  are remeasured (M-r2-5).

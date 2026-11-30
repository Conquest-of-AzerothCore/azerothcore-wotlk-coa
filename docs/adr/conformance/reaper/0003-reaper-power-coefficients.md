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

## Addendum 2026-11-30: Bloodshatter and Ghastly Screech (mentor decision M-r3-6)

This addendum extends the decision above to two more tooltip attack power terms through the same channel, method and
regression standard; the sections above are unchanged. It is an addendum rather than a new record because nothing
new is decided: no other option arises, the checker and scenario shape are the same, and a separate record would
split one decision across two files.

| Spell (rank cast, row) | Tooltip term | Effect | Engine stat | Before the fix |
|---|---|---|---|---|
| Bloodshatter `505326`, `505326` | `$AP*.2` | e0 school damage | melee | ratio 1.00 against 1.428 (+980 AP) |
| Ghastly Screech `807721`, `806147` | `$AP*.25` at the end | `806147` e0 school damage | magic | 360 in both arms |

The before reads are the conformance pairs `20261130-124009` / `20261130-124102` (lot A, Bloodshatter, no-resist
fixture `823764`, Attack Power 980 `35785`) and `20261130-122349` / `20261130-122431` (lot D, Ghastly Screech,
`823764`, QA Test `10031`), rev `66e4985fff62`. Bloodshatter has no rank chain: Redshade `524735` teaches the single
spell, cast in place of Reap while `525299` is up. Every Ghastly Screech rank (`806146`, `807719`, `807720`, `807721`;
`807721` learned at level 60) deals its end damage through `806147`: Effect[2] aura 227
(`SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE`, amplitude 3800 ms) casts it with the rank's `$m3` as its base points,
the Reaper as caster (it needs an explicit unit target). Its school damage goes through
`Unit::SpellDamageBonusDone` as direct damage with `806147` as the spell, so the row sits on `806147`; a row on the
`806146` chain would never be read. Neither id has a `spell_bonus_data` row, a script that changes its damage, a
family-36 coefficient modifier, or a nonzero `EffectBonusMultiplier`, and both are Reaper-only.

`data/sql/updates/pending_db_world/rev_20261130_11_reaper_bloodshatter_ghastly_screech_coefficients.sql` adds:

| Entry | Spell | Column | Value |
|---|---|---|---|
| `505326` | Bloodshatter | `ap_bonus` | 0.2 |
| `806147` | Ghastly Screech end damage (all ranks) | `ap_bonus` | 0.25 |

Two more catalog scenarios, `scenarios/reaper-bloodshatter-power-arms.json` and
`scenarios/reaper-ghastly-screech-power-arms.json`, use the same arms, fixture amount 5000 and judge. Bloodshatter
sets its caster aura `525299` before each cast; Ghastly Screech casts rank `807721` with runic power set before each
cast and reads the `806147` hits its aura 227 tick casts, so the row is proven through the trigger.
After the change, counted pair `20261130-132855` / `20261130-133026` (binary sha256 `4b1869dbd6dbc3a1`, all six
power-arms scenarios) measured Bloodshatter 0.20072 / 0.19993 (band 0.18986-0.20984) and Ghastly Screech 0.25000 /
0.25000 (0.23739-0.26238); the four rows above stayed inside their bands (Requiem 0.40052 / 0.40044, Siphon Essence
0.31017 / 0.31018, Deathchaser 0.07983 / 0.08085, Spectre Stride 0.49978 / 0.49593), no flip. Hits of both spells
grow by the stated power term; the Ghastly Screech row serves every rank through the shared `806147`.

## Addendum 3, 2026-11-30: Doomrend, Darkrend Scythe bleed and Blood Frenzy (mentor decisions M-r6-1, M-r6-2)

This addendum extends the decision above to four more tooltip attack power terms through the same channel; the
sections above are unchanged. Nothing new is decided, so it is an addendum rather than a new record. The regression
differs in shape only: Doomrend's hit also carries a weapon part that scales with attack power, so the slope judge of
the power-arms scenarios does not fit it, and the four terms are proven by conformance hit ratios plus a probe
scenario.

| Spell (row) | Tooltip term | Effect | Before the fix (lot A prove-15, run 1 / run 2) |
|---|---|---|---|
| Doomrend `567532` (and first rank `800172`) | `${$m1+0+$AP*.35}` plus `$s2%` weapon | e0 school damage | ratio 1.5192 / 1.5244 against 1.848 |
| Darkrend Scythe bleed `704256` | `${$704256m1*$<scalingbp>+$AP*0.085}` per tick | e0 periodic damage | 0.9982 / 0.9991 against 1.933 |
| Blood Frenzy tick `530295` | `${$m1+0+$AP*.36}` | e0 school damage (triggered by `803039` aura 23) | 1.0 / 1.0 against 2.135 |
| Blood Frenzy end hit `530296` | `${$530296m1+$530296ppl1+$AP*.45}` | e0 school damage | 1.0 / 1.0 against 1.695 |

The ratios contrast the reference attack power 394 with Attack Power 980 `35785` (+980) on the same non-critical hit
(pair `/home/fab/.t3/worktrees/azerothcore-wotlk-coa/reaper-lot-a/.agents/plans/reaper-conformance/lot-a/prove-15`,
rev `66e4985fff62`). None of the five ids had a `spell_bonus_data` row or a script that adds a power term, and
their school damage effects have `EffectBonusMultiplier` 0 (567532 is also in `AscensionStockCoefficientData.h`).
Rank rule: `SpellMgr::GetSpellBonusData` looks up the exact id, then the first rank (`SpellMgr.cpp:1031-1044`).
Every Doomrend rank (`800172`, `502668`-`502671`, `567531`, `567532`) states the same term, so the row sits on the
level-60 rank `567532` and on the first rank `800172`, which serves the others. `704256`, `530295` and `530296`
have no rank chain. The Blood Frenzy base follows the DBC (M-r6-2): 169 per tick (`530295` BasePoints 164 + 1,
RealPointsPerLevel 4 over BaseLevel 59) every 999 ms (`803039` EffectAmplitude[0]); the tooltip's `$m1` reads
`803039` Effect[0] and its "0.75 sec" are text to align, not server values.

`data/sql/updates/pending_db_world/rev_20261130_12_reaper_doomrend_darkrend_blood_frenzy_coefficients.sql` adds:

| Entry | Spell | Column | Value |
|---|---|---|---|
| `567532` | Doomrend, level-60 rank | `ap_bonus` | 0.35 |
| `800172` | Doomrend, first rank (lower ranks by fallback) | `ap_bonus` | 0.35 |
| `704256` | Darkrend Scythe bleed | `ap_dot_bonus` | 0.085 |
| `530295` | Blood Frenzy tick | `ap_bonus` | 0.36 |
| `530296` | Blood Frenzy end damage | `ap_bonus` | 0.45 |

Regression: catalog scenario `reaper-group-c-power-terms.json` reads the `spell_damage_done` probe (1000 base,
Effect[0], periodic for the bleed) at attack power 394 and 5394 (fixture `619740` amount 5000), rank 6 `567531`
and rank 1 `800172` included: 1137 / 2887 (Doomrend, all three ids), 1033 / 1458, 1141 / 2941, 1177 / 3427, each
`1000 + int32(coefficient x attack power)`; before the rows every probe read 1000. Catalog runs
`20261130-142232` and `20261130-142318` read exactly these values. The conformance entries `567532 ap_term`,
`805205 bleed_ap`, `707899 tick_ap` and `707899 end_ap` prove the landed hits: counted pair `20261130-142018` /
`20261130-142057` (worldserver sha256 `2b5ac16367217586`, both runs ok, no flip) measured 1.8480 / 1.8510
(expected 1.848), 1.9356 / 1.9346 (1.933), 2.1387 / 2.1387 (2.135) and 1.6956 / 1.6956 (1.695). Hits of these
spells grow by the stated power term.

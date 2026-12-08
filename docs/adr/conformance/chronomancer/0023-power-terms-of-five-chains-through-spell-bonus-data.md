# 0023. Five Chronomancer chains take their tooltip power terms through spell_bonus_data rows

- Status: accepted
- Date: 2026-12-08
- Number: provisional (lane LE, cycle 2); the integrator renumbers it if another lane used 0023
- Owner ruling: Q-ch-10 = A, answered 2026-12-08 (one SQL file with the text's coefficients; the PR carries
  `sql-change-authorized`)
- Mentor rulings: M-2-5 (confirmed defect, item F29), M-1c-5 (same finding for Epoch, class ADR 0018)
- Claims (cycle 0 claim indexes): 232 Accelerated Recovery, 249 Reverse Wound, 291 Fortify Timeline, 63 Arc Collision,
  19 Discordance (audit rows 232, 252, 294 of lot R1 and the alert entries `524853 slope_arc`, `582760 slope_discordance`)

## Context

Every rank of five chains states a power term in its tooltip (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`; ranks from `spell_ranks` in the test world
database):

| Spell | Chain head and ranks | Tooltip term (all ranks identical) | Effect |
|---|---|---|---|
| Reverse Wound | `801303`; `501805`-`501811`, `572628` | `${($m1+0+$bh*0.9)*((100+$887010ppl3)/100)}` | heal (10) |
| Accelerated Recovery | `800857`; `501772`-`501778` | `${(($d*1000/$T1)*($m1+0+$bh*0.23))*((100+$887010ppl3)/100)}` | periodic heal (aura 8) |
| Fortify Timeline | `804491`; `807455`-`807458` | `${($m1+0+$SP*0.4)*((100+$887010ppl3)/100)}` | heal (10) |
| Arc Collision | `524853` (one rank, no chain) | `${($d*1000/$T1)*($m1+0+$SP*0.12)}` | periodic damage (aura 3) |
| Discordance | `503875`; `503876`-`503880`, `582758`-`582760` | `${$m1+0+$SP*0.250505}` | school damage (2) |

No rank had a `spell_bonus_data` row and every rank has `EffectBonusMultiplier` 0. `SpellMgr::GetSpellBonusData`
(`SpellMgr.cpp:1035-1049`) then returns nothing, so `Unit::SpellDamageBonusDone` (`Unit.cpp:10073-10081`) and
`Unit::SpellHealingBonusDone` (`Unit.cpp:11036-11045`) keep the coefficient 0 and add no power term
(`Unit.cpp:10107-10118`, `11063-11073`). The cycle 1 slope entries read 0 per point twice with passing controls
(Correct the Mistake, Fabric of Time). Live non-critical medians lie well above the base roll for all five spells
(M-2-5), so a power term exists on live; spell power is not in the logs, so the text's coefficients are the expected
values (card Q-ch-10, recommendation A).

## Options

- A: rows with the text's coefficients on the chain heads. Chosen (owner Q-ch-10 = A).
- B: lower coefficients for Accelerated Recovery and Fortify Timeline from the indirect live estimate (about two thirds
  of the text). Not chosen by the owner.
- Coefficients times the class tuning (0.8). Rejected: the class aura `887010` effect 2
  (`SPELL_AURA_MOD_HEALING_DONE_PERCENT`, -20 % at level 60) already multiplies the whole heal, power term included,
  as for Epoch (ADR 0018) and Correct the Mistake `572352` (row 0.42 under the same factor).
- One row per rank. Not needed: the lookup falls back to the chain's first rank and every rank states the same term.
- Class code adding the terms. Rejected: the class takes its spell power coefficients from `spell_bonus_data`.

## Decision

One new file `data/sql/updates/pending_db_world/rev_20261208_03_chronomancer_power_terms.sql` (DELETE then INSERT):

| entry | direct_bonus | dot_bonus |
|---|---|---|
| `801303` | 0.9 | 0 |
| `800857` | 0 | 0.23 |
| `804491` | 0.4 | 0 |
| `524853` | 0 | 0.12 |
| `503875` | 0.250505 | 0 |

`ap_bonus` and `ap_dot_bonus` stay 0. A periodic coefficient applies per tick (each tick's amount passes through the
bonus function with `DOT`), as both periodic texts state. The level-60 ranks the entries read (`572628` level 60,
`807458` and `501777` level 58, `582760` level 60, `524853` level 57 with MaxLevel 0) take no level penalty
(`Unit::CalculateLevelPenalty`). Fortify Timeline's `$SP` is read by the server as bonus healing (a heal); the QA aura
`10030` raises both.

## Consequences

- Expected slopes per point with QA aura `10030` at 1000 and 3000: Reverse Wound 0.72, Fortify Timeline 0.32,
  Accelerated Recovery 0.184 per tick (heals x 0.8), Arc Collision 0.12 per tick, Discordance 0.250505. Regressions:
  the class-file entries `572628 bh_slope`, `807458 sp_slope`, `501777 bh_slope`, `524853 slope_arc`,
  `582760 slope_discordance`.
- Rapid Acceleration `570149` (+15 % `SPELLMOD_BONUS_MULTIPLIER` on Accelerated Recovery, remapped by the class
  contract) now multiplies 0.23 instead of 0: new entries `570149 rapid_slope` (0.23 x 1.15 x 0.8 = 0.2116 per tick)
  and `570149 rapid_heal_slope` (the instant heal `804500`, 15 % of the 15 ticks: 0.4761 per point) measure it.
- At zero spell power and bonus healing the rows add nothing, so the value labels read at the reference stats are
  unchanged.
- Everything that recasts these spell ids grows with them once: Accelerated Recovery spread by Keep Accelerating and
  Resilience, the Arc Collision area, Discordance's extra targets.
- Reversible by deleting the five rows.

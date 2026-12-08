# 0018. Epoch heals for 0.5 of the spell power through one spell_bonus_data row

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0006 -> 0018 at integration (lane FC wrote it as 0006; commit fc5f4b04f4 names no ADR number)
- Owner ruling: Q-ch-4 = A (the Epoch `spell_bonus_data` row is authorized; the PR carries `sql-change-authorized`)
- Mentor rulings: M-1c-5 (confirmed defect, lane F8), M-1e-2 (fix note H2-5 was an incorrect test; F8 unchanged)

## Context

All eight Epoch ranks (chain head `801270`, then `501779`-`501784` and `504575`, one `spell_ranks` chain; server
`Spell.dbc`, sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) say: "healing them for
`${($m1+0+$SP*0.5)*((100+$887010ppl3)/100)}`". `$887010ppl3` is the class aura `887010` Effect[2]
(`SPELL_AURA_MOD_HEALING_DONE_PERCENT`, -0.4 per level from level 10, -20 at level 60), so the factor is 0.8 at level 60.

No `spell_bonus_data` row existed for any rank (query of the test world database), and for the CoA class spells
`spell_bonus_data` is the only spell power channel (`.agents/docs/systems/ascension-spell-parity.md`): the heal ignored
spell power. Lane F567's entry `504575 behaviour_hit_ratio sp_slope` measured -0.0024 heal per point against 0.4
(20 + 20 non-critical heals at 1000 and 3000 spell power), and lot H1's run at +1000 spell power stayed inside the
base roll. Live non-critical Epoch heals have medians of 1398, 1493 and 1573 for three casters against 638-673 for
the base roll after tuning (M-1c-5): a power term exists on live, but spell power is not in the logs, so the text's
0.5 is the expected value.

## Options

- Row value 0.4 (the text's 0.5 times the tuning). Rejected: `Unit::SpellHealingBonusDone` adds the spell power term
  before it multiplies the heal by the caster's healing done percent, so `887010` already scales that term; 0.4 would
  give 0.32 per point.
- Row value 0.5 on the chain head. Chosen: the factor stays with the aura, as for Correct the Mistake `572352`, whose
  text `${($m1+0+$BH*0.42)*((100+$887010ppl3)/100)}` has the row 0.42 (`rev_20260919_10_coa_stock_coefficient_carryover.sql`).
- One row per rank. Not needed: `SpellMgr::GetSpellBonusData` falls back to the chain's first rank, and every rank
  states the same 0.5.
- Class code adding the term. Rejected: the class uses `spell_bonus_data` for its heal coefficients.

## Decision

One new file `data/sql/updates/pending_db_world/rev_20261208_02_chronomancer_epoch_spell_power.sql`:
`spell_bonus_data` row `801270`, `direct_bonus` 0.5, every other column 0. The heal is (base + 0.5 x bonus healing)
x 0.8 at level 60. The QA spell power aura `10030` (aura 345 plus aura 135) feeds the healing bonus, so the slope is
0.4 heal per point.

## Consequences

- Regression: class-file entry `504575 behaviour_hit_ratio sp_coefficient` (`hit_ratio` heal + `stat_slope`, QA
  aura `10030` at 1000 and 3000, 20 + 20 non-critical heals on a grouped ally at 50 % health, coefficient 0.4). Lane
  F567's `sp_slope` entry is the same read; this one carries the fix's label so the two do not collide.
- At zero spell power the row adds nothing (`DoneAdvertisedBenefit` is 0), so the heal value labels read at the
  reference stats are unchanged.
- Everything that copies the Epoch heal grows with it once: the Aeon effects (Renewal, Protection, Oblivion) read the
  gross heal, and the Epic Recovery copies are full Epoch casts scaled to 50 % after the heal is computed.
- Claim 234 (part F8) is judged by the regression. Accelerated Recovery and Fortify Timeline have no row either
  (M-1c-5); not changed here.
- Reversible by deleting the row.

# 0038. Fabric of Time's Timeblender rank takes the chain's bonus healing coefficient

- Status: accepted
- Date: 2026-12-09
- Owner ruling: Q-ch-17 = A, answered 2026-12-09 (decisions C-165; one SQL row, the PR carries
  `sql-change-authorized`)
- Mentor rulings: M-3b-1 (row 74 confirmed defect of our data), M-4-2 (lane LS: family scan first, then the row)
- Claim: row 74 (Timeblender 555737, "Alter the fabric of time, healing an ally for
  ${($m2+0+$BH*0.85)*((100+$887010ppl3)/100)}."), entries `572378 fab_bh_slope` (regression) and `572378 fab_amount`

## Context

Fabric of Time's Timeblender rank `572378` and the chain ranks state the same heal (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`):
`${($m2+0+$BH*0.85)*((100+$887010ppl3)/100)}`. `EffectBonusMultiplier[1]` is 1.61 on every rank.

- `spell_bonus_data` row `806299` (direct_bonus 0.85) covers the chain through `spell_ranks` (`806299`, `570177`-`570179`,
  `572361`-`572363`). `572378` has no `spell_ranks` row and had no `spell_bonus_data` row.
- `572378` is not in `AscensionStockCoefficientData.h`, so its DBC column is not cleared at load.
  `SpellMgr::GetSpellBonusData` found nothing (no own row, no chain head), and `Unit::SpellHealingBonusDone` used the
  DBC's 1.61. Lot P2 read `fab_bh_slope` at 1.93 per point twice (1.61 x 0.8 x 1.5).
- Live (M-3b-1): 40 paired Timeblender heals give a median coefficient of 0.70; 38 of the 40 lie nearer 0.85 than
  1.61. Chain rank 5 reads 0.74 the same way.

Family scan (M-4-2): every `SpellFamilyName` 28 spell whose description carries a power term (`$SP`, `$BH`, `$AP`,
`$RAP` and similar times a number: 102 of 925), checked against `spell_ranks`, `spell_bonus_data` (test world database
plus the pending files) and `AscensionStockCoefficientData.h`. Two are off their namesakes' chains: `572378` and Unmake
`807310`. `807310` has a single effect, 164 (remove aura `520186`), and no damage effect, so no coefficient applies to
it. `572378` is the only talent-replaced rank off its chain that heals or damages with a text coefficient.

## Options

- A row for `572378` at the text's 0.85. Chosen (owner Q-ch-17 = A).
- Keep 1.61 and change the text (Q-ch-17 B). Not chosen.
- A `spell_ranks` row that adds `572378` to the chain. Rejected: it changes how ranks are learned and replaced.

## Decision

New file `data/sql/updates/pending_db_world/rev_20261209_02_chronomancer_fabric_of_time_timeblender_coefficient.sql`
(DELETE then INSERT): `spell_bonus_data` (`572378`, direct_bonus 0.85, dot_bonus 0, ap_bonus 0, ap_dot_bonus 0). The
class tuning factor is the class aura `887010`, which `Unit::SpellHealingBonusDone` applies to the whole heal. The
row therefore carries the text's 0.85, as `806299` does.

## Consequences

- Prove `k3-fab` runs 1 and 2 (`--behaviour 572378`): `fab_bh_slope` +2039 and +2033 per hit for +2000 bonus healing
  against the stated +2040 (1.02 per point); `fab_amount` 671 and 680 at 0 bonus healing (668 to 692). The other
  three `572378` entries stay `ok`.
- At 0 bonus healing nothing changes. At high bonus healing the Timeblender heal drops by about a third and matches
  the chain ranks.
- Reversible by deleting the row.

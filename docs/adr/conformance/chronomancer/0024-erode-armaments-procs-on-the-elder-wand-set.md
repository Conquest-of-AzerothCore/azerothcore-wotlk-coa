# 0024. Erode Armaments procs on the Elder Wand set of wand attacks

- Status: accepted
- Date: 2026-12-08
- Number: provisional (lane LE, cycle 2); the integrator renumbers it if another lane used 0024
- Owner ruling: Q-ch-11 = A, answered 2026-12-08 (the Elder Wand set; the row joins the Q-ch-10 SQL file, PR label
  `sql-change-authorized`)
- Mentor ruling: M-2-3 (uncertain expectation put to the owner, item F30)
- Claim: 45 (cycle 0 claim index), behaviour entries `520386 erode_se` and `520386 erode_cc`

## Context

Erode Armaments `520386`: "Your Wand attacks now reduce enemy attack power by ... for ...". Its effect 0 is aura 42
triggering `300157`; `Spell.dbc` gives the record ProcFlags 0, so the proc depends on its `spell_proc` row
(`rev_20260918_38_chronomancer_erode_armaments_proc.sql`): family 28, mask `0 / 0x100000 / 0x200` (Wand of Time and
Artificer's Wand), ProcFlags 256, AttributesMask 0, Chance 100. Lot A2 measured the debuff after a Wand of Time hit and
after an Artificer's Wand cast (ok), and none after Shatter Echo or Crystal Cannon (alert entries `erode_se`,
`erode_cc`).

Elder Wand `560129` uses the same words ("Your Wand attacks") and its set was fixed on live logs
(`rev_20261126_12461_chronomancer_elder_wand_proc.sql`): mask word 2 `4628` = Artificer's Wand `0x200` + Crystal
Cannon `560134` `0x1000` + Shatter Echo `0x14`, AttributesMask 2 because Crystal Cannon is cast by the periodic aura
of `704481`. Crystal Cannon's own text calls its hits "lesser Wand attacks". Live has no event of `520386` or
`300157`, so the set of Erode Armaments cannot be read on live (M-2-3).

A raw read of the family 28 records of the server `Spell.dbc` (sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) gives, for word 1 `0x100000` or word 2 bits of
`4628`: Wand of Time `520165`, `520175`, `520702`-`520707`, `524960`; Crystal Cannon `560134`; Artificer's Wand
`561064`; Shatter Echo `804503`, `807950`-`807953`, `572417`. Nothing else.

## Options

- A: the Elder Wand set. Chosen (owner Q-ch-11 = A).
- B: keep Wand of Time and Artificer's Wand only. Not chosen.
- Class code granting `300157` on the extra hits. Not needed: the SQL file of Q-ch-10 is authorized and the proc
  table already defines the class's other wand-attack sets.

## Decision

In `data/sql/updates/pending_db_world/rev_20261208_03_chronomancer_power_terms.sql` (the Q-ch-10 file), DELETE then
INSERT the `spell_proc` row `520386`: family 28, mask `0 / 1048576 / 4628`, ProcFlags 256, SpellTypeMask 1,
SpellPhaseMask 2, HitMask 0, AttributesMask 2, Chance 100, the other columns 0, the Elder Wand row with Erode's own
chance. The older files stay unchanged; the new file runs after them.

## Consequences

- Shatter Echo and Crystal Cannon hits now apply `300157`: entries `erode_se` and `erode_cc` expect the debuff;
  `erode_wot`, `erode_aw`, `erode_amount` and `erode_duration` keep their readings.
- With AttributesMask 2, a triggered Wand of Time or Shatter Echo cast also procs, as for Elder Wand.
- Singularity Core `804437` (word 0 `0x400`) stays outside the set, as for Elder Wand.
- Reversible by restoring the `rev_20260918_38` row.

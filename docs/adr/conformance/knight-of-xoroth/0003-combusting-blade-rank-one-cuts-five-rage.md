# 0003. Combusting Blade rank 1 cuts Infernal Strike by 5 Rage

- Status: accepted (mentor M-3-A1, 2026-12-02)
- Date: 2026-12-02

## Context

Combusting Blade `704999` (claim 159): "Increases your Intellect by $s1% and reduces the Rage cost of Infernal Strike
by $/10;s2." In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba...`) Effect[1] is aura 107
SPELL_AURA_ADD_FLAT_MODIFIER, MiscValue 14 (SPELLMOD_COST), class mask word 1 = 512 (Infernal Strike `501518`,
ManaCost 400 tenths), EffectBasePoints -51 with DieSides 1: -50 tenths of Rage, rendered 5 Rage by `$/10`. Rank 2
`707837` has -101 (-100 tenths, 10 Rage).

`AscensionXorothContracts.cpp` rebuilds the rank 1 effect (#4845, #699) with `BasePoints = -5`, read as 5 tenths. The
bindmysoul snapshot prints the rendered value "-5", and the same file already writes -50 for Black Skull Shield
`804354` (DBC -51). Lot H counted pair p04 read 5 Rage left of a 400 cost (cost 395) where 50 is expected; rank 2,
which keeps its DBC value, read 100. The combat logs record no power cost (no live read).

## Options

- Drop the override and let the DBC effect apply.
- Keep the override (it carries the combined Infernal Strike and Shieldgore class mask `flag96(0, 768, 0)`, a
  deliberate choice) and write the value in tenths.

## Decision

The override keeps its mask and writes `BasePoints = -50` (DieSides 0). The Intellect effect is unchanged.

## Consequences

- Infernal Strike `501518` costs 350 tenths (35 Rage) with rank 1 instead of 395; the Shieldgore discount moves the
  same way, through the existing mask.
- The gameplay scenario `knight-of-xoroth-combusting-blade-int-and-cost` asserted the old -5; it now asserts -50
  (tenths) and quotes the DBC value.
- Regression: the corrected gameplay scenario, and lot H's class-file behaviour `704999 metric_delta rage_cost`
  (Rage left 0 before the learn, 50 after one real Infernal Strike cast) with `707837 rage_cost` as the control (100),
  proven on this build in counted pair f1 (both runs); the entry lands with lot H.

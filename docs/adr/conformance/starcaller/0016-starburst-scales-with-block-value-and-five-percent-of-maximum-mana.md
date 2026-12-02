# 0016. Starburst scales with block value and 5% of maximum mana

- Status: accepted (owner rulings Starcaller Q-sc-1 and Q-sc-7, 2026-12-02)
- Date: 2026-12-02

## Context

Starburst `801996` reads "dealing ${$m1+$spa*0.3+$AP*0.15+0} Arcane damage, scaling with block value and maximum
mana". The text gives no coefficient for block value or maximum mana. The class code added 0.5 x block value
(`AscensionStarcallerContracts.cpp`, `801996` effect 0) and 0.02 x maximum mana (`AscensionStarcallerData.h`,
`801996` row), values with no DBC or text source.

Live combat logs 11 (2026-05-17) and 158 (2026-08-22) were fitted with hit = 2 + 0.15 AP + 0.3 SP + c x block value
+ k x maximum mana:

- Every Starburst cast under Blanket of Stars `804381` (block value doubled) hits about 15% harder (log 11: 333 to
  384 and 287 to 329, four casts of four); casts outside its windows are not raised. The live spell has a block
  value term; the server's 0.5 is consistent with the measured +51.
- The end of Whispers of N'Zoth `561386` (-690 maximum mana) and the spell power and attack power bound give
  k between 0.049 and 0.054.

On the lane F fixture ("Moon Guard", level 60, attack power 107, spell power 0, block value 26, maximum mana 2564)
the pre-fix server read 82, and +10000 maximum mana added 200.

## Options

- Keep 0.5 x block value and set the mana coefficient to 0.05 (owner card Q-sc-7, option A).
- Drop the block value term and set the mana coefficient to 0.062 (option B, the first wording of Q-sc-1 A).

## Decision

The owner chose A on 2026-12-02. The `801996` maximum mana coefficient is 0.05; the block value term, the 0.3 spell
power and the 0.15 attack power terms are unchanged.

## Consequences

- The fixture hit is 2 + 16.05 + 0.5 x 26 + 0.05 x 2564 = 159.25; +10000 maximum mana adds 500; Blanket of Stars
  adds 0.5 x (53 - 26) = 13.5.
- The tooltip still shows only 2 + 0.3 SP + 0.15 AP; the client text is aligned in a separate change.
- Regression: class-file behaviours `801996 behaviour_metric_delta strike_damage`, `power1_hit` and `block_value`.

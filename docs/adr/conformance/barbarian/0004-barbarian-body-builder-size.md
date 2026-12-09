# 0004. Barbarian Body Builder size

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-bb-2 B (2026-12-07)

## Context

Body Builder `706481` says "Increases your size by `$706508s2`% and your melee attack power by `$s1`% of your
Strength." Its helper `706508` Effect[1] is `SPELL_AURA_MOD_SCALE` with BasePoints 6 and DieSides 1, i.e. 7%, in the
server DBC and in the last live patch. `ApplyAscensionBarbarianSpellChanges` (`src/server/coa/AscensionBarbarian.cpp`)
rewrote it to 4 (5%). That value arrived with the initial compatibility import (d077a19a6f) with no live or
maintainer source; combat logs hold no scale events.

## Options

- Keep 5% and change the client text.
- Follow the text and DBC: 7%.

## Decision

Owner ruling Q-bb-2 B: drop the rewrite; Body Builder increases size by 7%. The Strength lower than unbuffed Agility
attack power rule (#12452, #12521, maintainer decisions 2026-11-15/16) is unchanged: it reads `706481` Effect[0] only.

## Consequences

- The claim "Increases your size by `$706508s2`%" reads 7 (`706481 effect_value 706508e1 #0`).
- The object scale with Body Builder is 1.07 on both sides of the Strength rule; scenario
  `barbarian-body-builder-strength-attack-power-12131` asserts it, with 1.0 before learning and after unlearning.
- Client text: none; the server aligns to the text and DBC.

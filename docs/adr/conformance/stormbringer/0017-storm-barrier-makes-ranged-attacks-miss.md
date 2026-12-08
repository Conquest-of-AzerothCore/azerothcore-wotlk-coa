# 0017. Storm Barrier makes ranged attacks miss past the 60% clamp

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-sb-13 A (2026-12-08); engine file `Unit.cpp`, gated on the Lightning Cage aura and its amount

## Context

Storm Barrier 707204 says "While Lightning Cage is active your Magic Damage taken is now reduced by $s1% and you are
unable to be hit by ranged attacks." Its Effect[1] is aura 107 (SPELLMOD_EFFECT2) with BasePoints -101 + DieSides 1:
-100 on Lightning Cage 560032 Effect[1], aura 185 SPELL_AURA_MOD_ATTACKER_RANGED_HIT_CHANCE (DBC BasePoints -1 + 1, 0
without the talent). `Unit::GetUnitMissChance` subtracts the aura total (5 + 100 = 105), but
`Unit::MeleeSpellMissChance` ends with the stock clamp `if (missChance > 60.0f) return 60.0f;` (AzerothCore, 2016), so
40% of ranged attacks landed: the class file's `707204 cage_ranged_taken` read 49 and 38 of 120 shots landing on the
holder, control 116 and 113 of 120. The tooltip and the DBC value agree. Witch Doctor ADR 0025 settled the same case
for Slither 806295 (aura 185 at -100, same clamp).

Live observation (mentor M-16a-1, not a basis for the value): 560032 appears on every cage in the logs (199 for 199
casts of 560030, 13 logs). Three ranged attacks hit a caged player in log 2026-08-30-18.19.46 (Shoot 3018 from
raid members turned hostile during the Nefarian fight): one fully absorbed, one 500, one 983 critical, none missed.
The player's talent state is not in the logs, and the same evening the barrier reduced magic damage by about 40%
where the present DBC says 25%, so the talent version of that night is unknown. Three events do not overrule the
DBC, and they do not confirm it.

## Options

- Keep the stock clamp: 40% of ranged attacks hit through "unable to be hit".
- Owner choice A: a ranged attack misses a holder of 560032 whose Effect[1] amount is -100 or lower.

## Decision

Option A. `Unit::MeleeSpellMissChance` returns 100 for a `RANGED_ATTACK` when the victim holds 560032 with an Effect[1]
amount of -100 or lower, next to the Slither line. The gate reads the amount, not the bare aura: Lightning Cage
without Storm Barrier carries 0 and keeps the stock roll. `SPELL_ATTR7_NO_ATTACK_MISS` returns before the gate and
still hits; the Starcaller override in `MeleeSpellHitResult` keeps its hit. The clamp itself and every other spell
are unchanged; no SQL.

## Consequences

- Both callers take the gate: ranged spells through `MeleeSpellHitResult` and white ranged swings through
  `RollMeleeOutcomeAgainst`.
- Residue: `MeleeSpellHitResult` rolls `urand(0, 10000)` against `missChance x 100` = 10000, so a roll of exactly
  10000 still lands: 1 in 10001 per attack, about 0.48% over the 48 treatment strikes of the regression.
- Regression: the class file's `707204 cage_ranged_taken` (treatment lands 0 of 48) and `cage_magic_taken` unchanged.
- An engine-file edit: under the owner's targeted-rerun rule the finished-class check is the Witch Doctor entries
  `500947 slither_ranged_miss` and `slither_spell_miss`, the only finished-class entries on the edited lines.

# 0014. To The Bone raises the Magic damage its target takes by 2%

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-bb-9, answer A (2026-12-07); mentor decision M-7-2, fix note F-bb-14

## Context

To The Bone `712673`: "Damage dealt by Breath of the North now reduces enemies' resistances by
`${-($803513m1+$803513ppl1)}` and increases their Magic damage taken by `$803513s2`% for `$803513d`." The debuff
`803513` (aura text "Magic Damage taken increased by `${$w2}`%") has Effect[1] aura 87
`SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN` on the six magic schools (126) with BasePoints -3 and DieSides 1: an amount of
-2, which lowers the damage taken. Its twin Cursed Blood `803722` carries BasePoints +1 on the same effect (+2).
Live had the same -2 and the same result (median ratio 0.980 over 632 pairs of one log of 2026-08-31). The owner
chose the text (answer A).

## Options

- A: the debuff raises the magic damage taken by 2%, as the text and the debuff's own aura text say.
- B: keep the server and live, align the client text to "reduces".
- C: change nothing.

## Decision

A, class code only. `AscensionBarbarian::ApplyContracts` gives `803513` Effect[1] the BasePoints of `803722` Effect[1]
(1), so the amount is +2 (`SpellEffectInfo::CalcValue` adds the one-sided die roll). The resistance half and the 8 s
duration are unchanged. No SQL, no client row: the debuff's aura text shows the amount the server sends (not checked on
a client).

## Consequences

- An enemy holding To The Bone takes 2% more damage of the six magic schools, from every source, for 8 s. The server
  departs from live by the owner's ruling.
- Scenario `barbarian-to-the-bone-raises-magic-damage-taken`: a fixed Frost hit (Clanlord's Totem bonus `560529`, attack
  power x 0.35, no die roll, critical hits removed, magic resistance floored at 0 by spell penetration `823764` in both
  arms) is read once without the talent and once on the debuffed dummy: 3849 then 3925, a ratio of 1.0197 against
  1.02 within 0.005; the debuff's amount reads +2.
- `classes/barbarian.json`: `712673` entries `curse_duration`, `magic_amount` (+2) and `magic_hit` (the same fixed hit
  as a ratio, 1.02 within 0.005). Row 226 holds two stated claims.

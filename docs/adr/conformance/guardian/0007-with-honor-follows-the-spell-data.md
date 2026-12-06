# 0007. With Honor follows the spell data

- Status: accepted (owner ruling Q-gd-1 C, 2026-12-04)
- Date: 2026-12-04

## Context

With Honor `504383` (claim 92): "Reduces the cooldown of Ram by $/1000;s1 sec and its critical strike chance by $s2%."
In Spell.dbc (sha256 `4e4ed9ba...`) Effect[1] is aura 107 SPELLMOD_CRITICAL_CHANCE with BasePoints 24 and DieSides 1, a
value of +25 on Ram. `AscensionGuardianResources.cpp` rewrote BasePoints to -26 so the server matched the word "reduces"
(already present when CoA became a core component, #4780; the gameplay scenario `guardian-with-honor-ram-crit-8474`,
from #8685, pinned the -25). The conformance label `504383 effect_value e1 #1` read -25 against the DBC +25.

You Shall Not Fall! `505200` and its aura `525043` (claim 108) raise the resist chance against stuns and grips; the
server sets both effects of `525043` to +20% (`AscensionGuardianCompletion.cpp`), the sign the tooltip text gives.

Owner question Q-gd-1 asked which sign each spell follows.

## Options

- Keep both rewrites (text sign).
- Follow the DBC for both.
- Follow the DBC for With Honor and keep the text sign for You Shall Not Fall! (option C).

## Decision

Owner ruling Q-gd-1 C: With Honor follows the DBC (+25% Ram critical strike chance); the BasePoints rewrite of
Effect[1] is removed, and the cooldown part (Effect[0] class mask) is unchanged. You Shall Not Fall! keeps its +20%
(text sign kept, no server change). The With Honor tooltip text is aligned to the DBC separately.

## Consequences

- With Honor raises Ram's critical strike chance by 25 points and lowers its cooldown by 4 seconds.
- Regression: `504383 effect_value e1 #1` reads +25, and the passive deltas on Ram `573211` and `802285` read +25
  critical chance (lane F3, both runs). The gameplay scenario `guardian-with-honor-ram-crit-8474` now expects +25.

# 0023. Mounted Champion's Warsteed cooldown is applied by the Knight's code

- Status: accepted (owner Q-kx-10 b, 2026-12-03; mentor M-12 A8)
- Date: 2026-12-03

## Context

Claim 170: Mounted Champion `706295`, "Your Xorothian Warsteed is now instant cast and prevents roots and slows for 2 sec
when cast, but now has a $/1000;s2 sec cooldown." Effect[1] is aura 107 SPELL_AURA_ADD_FLAT_MODIFIER on SPELLMOD_COOLDOWN
with BasePoints 9999 + 1 = 10000 ms on a class mask that carries the Warsteed `804703`. The shared
`Player::AddSpellAndCategoryCooldowns` applies that modifier only above a base cooldown of 0, and the Warsteed has none,
so the 10 seconds were never applied (fix note `c2/lot-m/fix-notes/mounted-champion-cooldown.md`). The owner answered
card Q-kx-10 with option b: fix it for the Knight only.

## Options

- Change the shared cooldown path for every class.
- Apply the cooldown in the Knight's own cast hook (chosen).
- Accept the missing cooldown.

## Decision

In the existing `706295` branch of the Warsteed cast (`AscensionXorothAbilities.cpp`), the Knight also adds a cooldown of
`Amount(706295, EFFECT_1)` milliseconds on `804703` with `Player::AddSpellCooldown` (its `end_time` is a duration added
to the game clock) and sends it with `BuildCooldownPacket` so the client shows it.

## Consequences

- A Warsteed cast with Mounted Champion learned leaves a 10 second cooldown; without it there is none.
- Regressions (lot F9b): `706295` `cooldown_read` (about 9500 ms left 500 ms after the cast) and `cooldown_control`
  (0 without the passive).

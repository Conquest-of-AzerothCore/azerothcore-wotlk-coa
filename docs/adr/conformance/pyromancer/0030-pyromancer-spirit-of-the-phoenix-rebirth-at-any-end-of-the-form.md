# 0030. Pyromancer Spirit of the Phoenix rebirth comes at any end of the form

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-11 (F19 follow-up, claim 3)

## Context

Spirit of the Phoenix 92126 and its form 573220 read "At the end of the duration, you will be reborn." ADR 0020 moved
the rebirth 573231 to the removal of the form's last effect, after its immunity, and kept the old conditions: the
form expired and the Pyromancer is alive. An early end (the player's cancel, a dispel) therefore gave no rebirth.

Live, mentor's own parse: 50 windows of 573220 by 7 players. 46 run their 15 s; 4 end at 4.3, 4.7, 7.3 and 11.6 s
(one player, 2026-08-17 and 2026-08-30). All 50 are followed by the heal and the energize of 573231, the four early
ones within 10 ms. No dispel line names 573220, so the four are most likely cancelled by the player. The text speaks
of the end of the duration and is silent on an early end; live decides.

## Options

- Keep the expiry condition: contradicts live in 4 of 4 early ends.
- Drop it: the rebirth comes whenever the form ends while the Pyromancer is the form's target and is alive.

## Decision

The second option. `Reborn()` in `AscensionPyromancerAuras.cpp` keeps "the target is the Pyromancer" and "alive" and
no longer reads the remove mode. A death ends the form after the death state is set, so `IsAlive()` still refuses
the rebirth then. Only the player's cancel is evidenced on live; an enemy dispel follows the same rule (settled line
on the owner page).

Regression: `scenarios/pyromancer-spirit-of-the-phoenix-rebirth.json`, new arm 3. A form set by fixture at 1000
health and 100 mana and cancelled by the player (`cancel_aura`) at 5 s is followed by one 573231, and health and mana
each rise by half their maximum. Arms 1 and 2 (the lethal hit and the fixture form that expires) are unchanged.

## Consequences

- Claim 3 is judged against a rebirth at any end of the form; lot G1 (W3b item a) expects the rebirth in the early-end
  arm.
- No text change; no engine file and no other class.

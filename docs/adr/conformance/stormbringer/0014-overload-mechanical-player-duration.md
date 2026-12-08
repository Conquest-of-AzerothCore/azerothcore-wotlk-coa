# 0014. Overload Mechanical lasts 8 sec on a player

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-14 (F-30), confirmed defect, no owner card

## Context

Overload Mechanical 707365 says "disorienting them for $d (8 sec vs players)" (DurationIndex 64 = 40 s, Effect[0]
`SPELL_AURA_MOD_CONFUSE`, Mechanical targets only). The engine limits a crowd-control aura on a player only through its
diminishing returns group (`GetDiminishingReturnsLimitDuration`), and 707365 has none, so a Mechsuit Tinker player kept
the disorient for 40 s (lane T td01 read it at 8.5 s and 38.5 s).

## Options

- A `SpellMgr.cpp` row giving 707365 a diminishing group and its 8 s limit. A group also brings diminishing returns,
  which the tooltip does not state.
- A class script that caps the aura's maximum duration at 8 s when its owner is a player.

## Decision

The class script `stormbringer_overload_mechanical_player_duration` (`AllSpellScript`, `OnCalcMaxDuration`) caps
707365 at 8000 ms on a player owner. It is registered before the Crushing Pressure crowd-control duration hook, so that
hook's increase still applies on top of the player duration
(`EnabledHooks` runs in registration order: by reading, not measured).

## Consequences

- Creatures keep the 40 s duration; players get 8 s; no diminishing returns are added.
- The caster's own `SPELLMOD_DURATION` modifiers still apply after the cap (`Aura::CalcMaxDuration`).
- Whether Overload should diminish on players stays an open observation for the PR.
- Scenario `stormbringer-overload-mechanical-player-duration` reads 7997 ms on the Tinker player, present at 7.5 s and
  gone at 9 s, and 39990 ms on a Mechanical creature; the class file's `707365 player_ends` and `duration` entries
  prove the same.

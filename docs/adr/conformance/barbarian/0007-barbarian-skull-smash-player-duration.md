# 0007. Barbarian Skull Smash lasts 8 seconds against players

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-3-2 (fix F-bb-6, 2026-12-07)

## Context

Skull Smash `560532`: "Pick up a rock and hurl it at an enemy's skull, disorienting them for `$d` (8 sec vs players)."
In the server Spell.dbc, DurationIndex 64 is 40000 ms, Effect[1] is `SPELL_AURA_MOD_CONFUSE` and Mechanic 14 puts
the spell in `DIMINISHING_DISORIENT`. `GetDiminishingReturnsLimitDuration` (`SpellMgr.cpp`) had no branch for it and
returned the stock 10 seconds, which `Unit` applies when a player hits a player. Conformance lot S measured the aura
present 9500 ms and gone 10500 ms after the cast on an enemy player, and 40000 ms on a creature.

## Options

- Keep the stock 10 seconds and leave the tooltip's player duration unmet.
- Add a branch for `560532` beside the other CoA spells whose tooltips state eight seconds against players.

## Decision

`GetDiminishingReturnsLimitDuration` returns 8 seconds for SpellFamilyName 18 and id `560532`, with the comment its
neighbours carry.

## Consequences

- An enemy player is disoriented for 8 seconds before diminishing returns; creatures keep the 40-second duration.
- The branch returns early only for spell `560532`; no other spell, class or creature path changes. `SpellMgr.cpp` is
  an engine file, so the finished-class conformance rerun applies to this change.
- Scenario `barbarian-skull-smash-player-duration` asserts presence at 7500 ms and absence at 8500 ms on the player,
  and presence at 39000 ms and absence at 41000 ms on the creature.

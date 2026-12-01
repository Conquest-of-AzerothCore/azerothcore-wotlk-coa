# 1437. Dragon Leap climb limit only in battlegrounds

Supersedes [1336](1336-dragon-leap-climb-limit-and-rank-one-arc.md).

## Context

ADR 1336 refused Dragon Leap (806611 and ranks 807615-807619) more than 3 yd above the caster on every map, and
gave rank 1 the arc of the later ranks. The abuse it answers is a battleground one, and the owner found that
decision too wide.

## Options

- Keep 1336.
- Keep the climb limit in battlegrounds and arenas.
- Keep the climb limit in battlegrounds only.

## Decision

Owner ruling of 2026-12-01:

- In battlegrounds, every rank is refused with `SPELL_FAILED_NOPATH` when the destination is more than 3 yd above
  the caster.
- Arenas and all other maps have no climb limit.
- No rank's arc is changed: rank 1 keeps its own 10 yd arc again.

## Consequences

- Legitimate battleground leaps onto ledges higher than 3 yd are refused too.
- Several short climbs can still be chained, one cooldown each.
- 3 yd is a chosen value, not one read from client data.

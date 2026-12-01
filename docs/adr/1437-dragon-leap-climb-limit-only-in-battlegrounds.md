# 1437. Dragon Leap climb limit only in battlegrounds

Supersedes the climb limit scope of [1336](1336-dragon-leap-climb-limit-and-rank-one-arc.md).

## Context

ADR 1336 refused Dragon Leap (806611 and ranks 807615-807619) more than 3 yd above the caster on every map. The
abuse it answers is a battleground one, and the owner found that scope too wide.

## Options

- Keep 1336.
- Keep the climb limit in battlegrounds and arenas.
- Keep the climb limit in battlegrounds only.

## Decision

Owner ruling of 2026-12-01:

- In battlegrounds, every rank is refused with `SPELL_FAILED_NOPATH` when the destination is more than 8 yd above
  the caster.
- Arenas and all other maps have no climb limit.
- The rank 1 arc ruling of 1336 stands: rank 1 takes the arc values of rank 2 (807615) at load, on every map.

## Consequences

- Legitimate battleground leaps onto ledges higher than 8 yd are refused too.
- Several short climbs can still be chained, one cooldown each.
- 8 yd is a chosen value, not one read from client data.

# 1336. Dragon Leap climb limit and rank one arc

## Context

Players used the Pyromancer's Dragon Leap (806611 and ranks 807615-807619) to reach places other players cannot,
for example a hill face in Warsong Gulch from (1069.7, 1394.7, 324.4) to (1053.8, 1395.2, 339.6). The leap lands
on the clicked point, so the height of its arc does not limit the height reached. The navmesh joins those two
points by a 183 yd walk, so a path check would not refuse them.

Rank 1 also jumps with a 10 yd arc (effect 1 MiscValue 100) while ranks 2-6 use 5.5 yd (55).

## Options

- Require a walking path to the destination: does not catch the reported climb.
- Forbidden zones per map: one entry for each reported perch.
- Lower the arc: the leap still ends on the clicked point.
- Limit how far above the caster the destination can be.

## Decision

Owner ruling of 2026-11-29:

- Every rank is refused with `SPELL_FAILED_NOPATH`, on every map, when the destination is more than 3 yd above the
  caster.
- Rank 1 takes the arc values of rank 2 (807615) at load.

## Consequences

- Legitimate leaps onto ledges higher than 3 yd are refused too.
- Several short climbs can still be chained, one cooldown each.
- 3 yd is a chosen value, not one read from client data.
- Both rules differ from the client DBC, on purpose.

# 0010. Call of the Maelstrom lasts eight seconds against players

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-10 (F-22), confirmed defect, no owner card

## Context

Call of the Maelstrom 654545 (family 22, DurationIndex 64 = 40 s, Elemental targets only) says "Banish the target
hostile elemental for up to $d (8 sec vs players)". No DBC field carries the player limit, so
`GetDiminishingReturnsLimitDuration` (`SpellMgr.cpp`) returned its generic 10 s and a player in an elemental form
stayed banished 10 s (lot X fix note 04). The same function already holds the "eight seconds against players" rows of
ten other CoA spells of finished classes.

## Options

- A duration cap in a class script: it would act after diminishing returns instead of before.
- A row in `GetDiminishingReturnsLimitDuration`, keyed on the family and the id, like the other CoA rows.

## Decision

The row: family 22 and id 654545 return 8 s. Creature targets are not limited and keep 40 s.

## Consequences

- `SpellMgr.cpp` is a shared engine file: the source stage prints the all-class rerun; the controller runs the
  finished-class short screen at integration. The row matches only this id.
- Scenario `stormbringer-call-of-the-maelstrom-player-duration` reads 8 s on an enemy player in Tree of Life form and
  40 s on an elemental creature; the class file holds lot X's `player_ends` arm.

# 0052. Pyromancer Fiery Passion spreads to the enemy that needs it most

- Status: accepted
- Date: 2026-12-15
- Issue: #15671
- Source: owner ruling of 2026-12-15 (decision page, answer B)
- Extends: ADR 0051 and the Fiery Passion spread of PR #15263 (class entries `560525 one_target_*`)

## Context

Fiery Passion 560525 reads "... to spread your periodic damaging effects from your target. This can only spread to one
target per cast." The text names no target choice. The class walked the enemies within 5 yd of the target (Fiery
Passion 573277 effect 0, radius index 8) in ascending GUID order (`Nearby`) and gave the copy to the first one for
which at least one listed effect was missing or had less time left than on the target. So the same enemy, the one
with the lowest GUID, was refilled whenever its copy was shorter than the target's, even beside an enemy without any
effect (#15671). Archived live logs could not separate spread events from ordinary casts (decision card), so no live
rule exists. The owner ruled: first an enemy that has none of the effects, otherwise the one with the least remaining
time; no damage change; still one target per cast.

## Options

- Keep the GUID order: rejected by the ruling.
- Random or nearest enemy: not the ruling.
- Order the eligible enemies by need, as the ruling states.

## Decision

The third option, for Fiery Passion only (`SpreadFieryPassion`, `AscensionPyromancer.cpp`). "The effects" are the
effects being spread: those of Ignite 800791, Blaze 805500, Scorched 680962, Infernus 706874 and Pyroclasm 520826 that
the Pyromancer has on the target (or kept from it at its death, ADR 0051). For each valid enemy (alive, in the same
phase, within the radius, a valid attack target in the Pyromancer's line of sight, not the target itself) the class
computes, over those effects only and counting only auras of the same spell cast by this Pyromancer:

- "has none of the effects": the enemy carries none of them;
- "remaining time": the smallest remaining duration among them, where an effect the enemy lacks counts as 0 ms and
  a permanent one as unlimited.

Enemies that carry none come first; the others follow in increasing remaining time; ties keep the ascending GUID
order. The copy goes to the first enemy in that order that receives at least one effect, with the existing per-effect
rule (an effect the enemy already has with as much time left as on the target is not copied). One enemy per cast,
the same amounts and timers as before.

The generic `Spread` used by Overwhelming Flames 704813 (Lava Shard 803950) keeps its GUID order: the ruling covers
Fiery Passion only.

Regression: `scenarios/pyromancer-fiery-passion-spread-target-choice-15671.json`: three neighbours 2, 3 and 4 yd from
the primary target, Blaze cast 1.5 s apart so each has a different time left, then a forced critical Explode under
Fired Up!. With the middle neighbour bare, it gets Blaze and the two burning neighbours are not refreshed; with all
three burning and the middle one shortest, its time left rises by at least 3 s and the two others are not raised. The
tested neighbour is the middle one of three summoned in order, so the GUID order, in either direction, would have
picked another.

## Consequences

- Class entries `560525 one_target_explode` and `one_target_neltharion` keep their expected value (one copy): their
  three bare neighbours tie and keep the GUID order. The `spread_*` entries have one neighbour. No class entry or
  clause changes.
- No engine file, no SQL and no other class.

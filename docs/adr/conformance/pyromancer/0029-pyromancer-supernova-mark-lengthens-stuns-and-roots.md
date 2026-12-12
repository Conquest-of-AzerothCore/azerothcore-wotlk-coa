# 0029. Pyromancer Supernova's mark lengthens stuns and roots in the class script

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-6 (lot C1 fix note 803546, claim 323)

## Context

Supernova 803546 reads "Enemies inside have their movement speed slowed by `$803553s2`% and the duration of stun and
root effects on them increased by `$803553s1`%." In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) 803546
effect 0 is a persistent area aura 232 (`SPELL_AURA_MECHANIC_DURATION_MOD`) with MiscValue 12 (stun) and +50. Its
three effect slots are used, so the mark has none for roots; the text names them and nothing contradicts it (G-44's
second sentence, as for Legacy of Ragnaros). Lot C1 measured a Hammer of Justice on a marked enemy at 2695 ms
against 2697 ms unmarked. Live logs are silent (one stun on a marked enemy, ended by death at 0.2 s).

The engine reads aura 232 in `Unit::ModSpellDuration` (`Unit.cpp`), which keeps a raising mechanic-duration aura
only for spell family 19 (Witch Doctor fields); the mark's family 30 +50 is dropped there.

## Options

- Extend the family 19 exception in `Unit::ModSpellDuration`: a shared engine file, every finished class reruns, and
  roots would still have no slot.
- Lengthen the aura in the class `UnitScript` `OnAuraApply` hook (class files only).

## Decision

The second option. `LengthenUnderSupernova` in `AscensionPyromancerContracts.cpp` runs from `OnAuraApply`: a harmful
aura with the stun (12) or root (7) mechanic, on a unit that holds a Pyromancer's 803546 effect 0, gets its maximum
and remaining duration multiplied by (100 + that effect's amount) / 100 (50, read from the aura). On a fresh
application the hook runs after the spell has set the duration (`Spell::DoSpellHitOnUnit` registers the aura last).
On a refresh the engine first recomputes the base duration (`Aura::RefreshTimers`), so a second application while
marked is again 1.5 times, never 2.25. Snares and fears are untouched. No engine file changes.

Regression: `scenarios/pyromancer-supernova-lengthens-stun-root.json`, level 60. During one Supernova, Hammer of
Justice 853, Entangling Roots 339 and a second Hammer of Justice on a marked dummy last 1.5 times the same casts on an
unmarked dummy of the same run (band 0.03); Slow 31589 keeps a ratio of 1.0, and Fear 5782 keeps 1.0 on two Young
Wolves 299 placed the same way (the dummy, entry 36, is immune to fear: `creature_immunities` -93).

## Consequences

- Claim 323 is judged against +50% on stuns and roots; lot G1 re-proves `stun_longer` and `root_longer` as a ratio to
  the unmarked arm. The root part rests on the text alone (settled line on the owner page).
- The engine still drops raising mechanic-duration auras outside family 19 (mentor's note for the owner).
- Observation, not examined: 803547 effects 1 and 2 (aura 232 on fear and root, +35, no duration).
- No engine file and no other class.

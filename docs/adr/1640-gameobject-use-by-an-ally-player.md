# ADR 1640 — `use_gameobject_after` accepts an `ally_player` user

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-A item T7 (row 321, gap G-C2-2); shared tool change
  under O-12
- **Extends:** the `metric_delta` options `use_gameobject_after` and `ally_player`

## Context

- Ancestral Keg 804748: "Place a keg on the ground for $d that allies can use to restore their health and mana."
  The keg (gameobject 9000118, spellcaster, Data0 570762) gives its user 570762, whose ticks cast 572066 (Effect[0]
  HEAL_PCT 4, Effect[1] ENERGIZE_PCT 4 of mana). The health half is proven through `grouped_ally` (lot S2).
- The mana half needs an ally with mana. `grouped_ally` adds a player of the caster's class (a Barbarian, Energy);
  `ally_player` adds a grouped player of a stated class and power, but `use_gameobject_after` refused any ally user
  without `grouped_ally` ("needs grouped_ally"), so no entry could have a mage use the caster's keg.

## Options

1. Let `use_gameobject_after` accept either `grouped_ally` or `ally_player` for an ally user.
2. Add a class key to `grouped_ally`: it would duplicate `ally_player`, which already sets the class, groups the
   players and zeroes the stated power each phase.

## Decision

Option 1: an ally user needs one of `ALLY_OPTIONS` = {`grouped_ally`, `ally_player`}. The steps are unchanged (the
ally uses the object the caster owns, `owner: caster`); `ally_player` keeps its own checks (the trigger is cast at the
ally and the ally is read).

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after, without the new entry:
  every scenario file and manifest is byte-identical (`diff -r`). The refusal text names both options.
- Unit test: `metric_delta_options/test_use_gameobject_after.test_an_ally_player_of_another_class_uses_the_object_of_
  the_caster` (run by `test_kinds.py`).

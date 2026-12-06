# 1535. A caster aura gate honours the spell's minimum range and an ally target

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-03

## Context

`kinds/caster_aura_gate.py` placed the dummy with `cast_distance(records, spell)`, which returns 3 yd for a
`SpellRange` whose `Flags` is not ranged, even when `RangeMin[0] > 0`, and always attempted the gated spell at the
dummy. Guardian (class 18) has three gated spells this cannot judge, all on `SpellRange` 95 (8-25 yd, `Flags` 0):

- Spear Throw `572145` and Battle Rush `501548` (enemy targets): the allowed arm measured
  SPELL_FAILED_TOO_CLOSE (128) at 3 yd.
- Guard `803895` (`TARGET_UNIT_TARGET_ALLY`, a charge to an ally): the allowed arm measured
  SPELL_FAILED_BAD_TARGETS (12), the `SpellInfo::CheckExplicitTarget` answer for an ally-only spell aimed at a
  hostile unit.

The blocked arms already measured SPELL_FAILED_CASTER_AURASTATE (22).

## Options

- An entry option `dummy_distance`, or the class-wide `honour_min_range` key (ADR 1316): the option repeats a DBC
  fact on each entry; the class key also moves every Guardian value and hit scenario with a minimum range.
- Honour the minimum range inside `caster_aura_gate` only and take the attempt's target from the spell's implicit
  targets. Chosen.

## Decision

- `caster_aura_gate` places the dummy at `cast_distance(records, spell, min_range=True)`: the midpoint of the
  spell's range when it is ranged or has `RangeMin[0] > 0`, 3 yd otherwise.
- A spell with a friend target (`FRIEND_TARGETS`, `TARGET_UNIT_TARGET_ALLY`) and no hostile target is attempted at
  a second player of the class (`ally`), relocated along x to the same distance; every other spell is still
  attempted at the dummy.

## Consequences

- No finished class has a `caster_aura_gate` spell with `RangeMin[0] > 0` or an ally-only target (checked on
  2026-12-03 for Felsworn, Reaper, Sun Cleric, Venomancer and Witch Hunter entries), so their generated scenarios and
  snapshots are byte-identical.
- Guardian claims 66 (Spear Throw), 338 (Battle Rush) and 389 (Guard) can be proven by the gate.

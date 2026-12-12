# ADR 1564 — A minion proc part ends inside the minion's lifetime

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decisions M-4-6 and designs-m4 (lane T2 item T2-b); shared tool change under O-12
- **Extends:** ADR 0340 (minion procs)

## Context

- Tinker claims 426, 56 and 111 roll on Sentry Turret 50046 damage. Build: Sentry Turret 500239 lasts 300000 ms
  (DurationIndex 5). A minion proc part fills the scenario budget (about 540 s of game time), so the turret expired
  mid-part in the first smoke run and the end read of the excluded 706700 hits failed ("Spell damage observation needs
  a present owned creature").
- `min_parts` raises the number of parts but keeps the per-part attempts.

## Considered options

1. Re-summon the turret inside a part: the second cast of 500239 deconstructs the turret, and the summon is replaced
   while a turret stands.
2. A per-entry part budget bound to the minion's lifetime. Chosen.

## Decision

- Optional key `minion_lifetime_ms` (with `minion_lifetime_source`) on a proc_rate entry with a minion trigger, a
  whole number above `DRAIN_MS + 5000`. The part budget becomes the smaller of the scenario budget and
  `minion_lifetime_ms - DRAIN_MS - 5000`, so the baseline arm, the attempts, the drain and the reads end inside the
  lifetime. The rule states the lifetime and its source.
- The trigger kinds refuse the key.

## Consequences

- Turret entries run about 120 attempts a part (more parts, same trials).
- Without the key the plan is unchanged; finished classes regenerate byte-identical.
- Tests: `test_minions.py` `MinionCasterAuraTest.test_a_minion_lifetime_ends_each_part_inside_it`.

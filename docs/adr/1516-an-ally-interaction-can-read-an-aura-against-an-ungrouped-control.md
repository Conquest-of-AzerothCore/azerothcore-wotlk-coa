# ADR 1516 — An ally interaction can read an aura against an ungrouped control

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-7-D item 4 (tool item T6); shared tool change under O-12
- **Extends:** ADR 1220 (`ally_interact`)

## Context

- Dreadsteed Portal 804774 (claim 340): "Allies can interact with the portal to mount a Dreadsteed." The portal 50268's
  `sGossipHello` casts 23161 on the interacting player when it is the summoner or in its group or raid, alive, out of
  combat and within 5 yd (`AscensionXorothSummons.cpp:175-183`).
- `ally_interact` had the blink form (the ally's displacement) and the lockout form (a timed refusal); neither reads an
  aura the interaction grants, and neither can show that the group is the condition.

## Considered options

1. The caster interacts with its own portal: the summoner always qualifies, so the ally clause is not read.
2. The blink form with an aura arm: the uncast before phase is no control of the group condition.
3. A third form reading the ally's aura, with an ungrouped interaction as the before phase. Chosen: existing harness
   steps (`leave_group`, `group`, `gossip_hello`), no harness change.

## Decision

- `metric_delta_options/ally_interact.py` form `{"entry", "aura"}`: `cast_in_before: true`, the ally's `aura` or
  `aura_apply_count` of `aura`. Before phase: `leave_group` on the ally, trigger cast, wait (DBC cast time + 1500 ms),
  interaction. After phase: `group` caster and ally, the same cast, wait and interaction. Other keys with `aura` are
  refused. The model records `{"aura", "control": "ungrouped"}`.

## Consequences

- Claim 340 can be read as 0 ungrouped and 1 grouped (exploratory read of a draft entry, 2026-12-03); lot M4 writes the
  entry and proves it.
- Without the `aura` key the blink and lockout forms are unchanged; finished classes regenerate byte-identical
  (snapshot suites).
- Test: `metric_delta_options/test_ally_interact.py` `AuraReadTests` (parse, step order and cast-time wait, refused
  shapes, judged readings with a grant outside the group alerting).

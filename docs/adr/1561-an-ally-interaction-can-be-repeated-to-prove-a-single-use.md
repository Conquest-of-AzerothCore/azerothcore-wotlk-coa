# ADR 1561 — An ally interaction can be repeated to prove a single use

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-2-2 (lane T item T-3, claim 390); shared tool change under O-12
- **Extends:** ADR 1516 (`ally_interact` aura form)

## Context

- Battery Recharge Station 805308 (claim 390): "Build a Battery Recharge Station for $d that allies can interact with
  once". The station 506051's `sGossipHello` charges a grouped interacting player (Charged Battery 570716) only when
  `used.insert(guid)` succeeds (`AscensionTinkerSummons.cpp:623-642`).
- The aura form of `ally_interact` interacts once per phase, so it shows that a grouped ally can interact, not that a
  second interaction is refused.
- The harness `gossip_hello` with an `entry` picks the nearest living creature of that entry, so a station left over
  from the control phase could take the repeat.

## Considered options

1. Read the aura's presence after two interactions: a refused repeat and an accepted repeat both leave the aura.
2. A lockout form: the station has no lockout aura; the rule is a per-player set.
3. Repeat the aura-form interaction in each phase, the aura removed before each repeat, and read the application
   count. Chosen: existing steps only (`wait`, `set_aura`, `gossip_hello`).

## Decision

- `ally_interact` aura form takes an optional `interactions` (2 to 5). After the first interaction of each phase,
  each repeat waits 1500 ms, removes `aura` from the ally (`set_aura` stacks 0) and interacts again (labels
  `... grouped 2`, `... ungrouped 2`). An accepted repeat would apply the aura again and raise the count.
- With `interactions`, `expire_ms` must be at least the trigger's DBC duration, so the control phase's creature is gone
  and each phase meets only its own creature; a shorter `expire_ms` is refused. `interactions` without `aura` is
  refused. The model adds `interactions`.

## Consequences

- Claim 390's "interact with once" is read as 0 applications ungrouped and 1 (not 2) grouped (`interact_once`,
  ok x2).
- Without `interactions` the aura, blink and lockout forms are unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_ally_interact.py` `RepeatedInteractionTests` (parse, step order, the refused short
  phase gap, judged readings with a second charge alerting, the unchanged one-interaction form).

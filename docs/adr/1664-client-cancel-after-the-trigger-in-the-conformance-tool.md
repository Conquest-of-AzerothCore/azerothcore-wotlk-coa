# ADR 1664 — Client cancel after the trigger in the conformance tool

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Pyromancer mentor decision M-2h-4 (tool item T-h1); shared tool change under O-12
- **Amends:** ADR 0582 (`metric_delta` option modules)

## Context

Supernova 803546 says "While channeling, you are immune to crowd control but cannot move or cancel the effect once
begun." The harness has a `cancel_aura` step (CMSG_CANCEL_AURA), but no `metric_delta` entry could send it after the
trigger and keep its reading: `channel_lengths` voids a cast whose channel survives, and `clear_trigger_after_ms`
removes an aura server-side, which is not the client's cancel. A hand-written scenario does not count for the audit.

## Considered options

1. A new option module on the `after_trigger_steps` point.
2. A new kind for cancel claims: it would repeat the phases and reads `metric_delta` already has.

## Decision

Option 1: `cancel_aura_after_ms` `{"spell", "ms"}`. In the treatment phase only, the caster sends `cancel_aura` for
`spell` `ms` after the trigger cast. Its `fixtures` point shortens the following wait by `ms`, so the reading stays
`wait_ms` after the cast and `ms` must be below `wait_ms`. Other after-trigger timings are refused with it.

## Consequences

- Claim 326 can be proven: the aura stays after the cancel, with a control that the same step ends the cancellable
  Ignis Ultimatus 680369 channel.
- No generated scenario changes without the option; no server or harness code changes.

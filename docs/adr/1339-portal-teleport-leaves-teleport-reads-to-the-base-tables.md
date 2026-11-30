# 1339. The portal teleport kind leaves teleport reads to the base coverage tables

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29
- Amends: ADR 1341 (portal teleport kind), for the `map_id` and `position_y` rows only

## Context

ADR 1341 registered `map_id` (`state`, promised by `teleport\w*|return\w*`) and `position_y` (`state`, no promise
words) on `kinds/portal_teleport.py`, at a time when `coverage.py` had no row for either metric. ADR 1332 (#14102,
Felsworn) then added base rows: `map_id` as `readback` with no promise words, and `position_y` as `state` promised by
`teleport\w*` (ADR 1332's text lists `map_id` as `state`; its code and test hold `readback`, which this decision
follows). Merging `origin/main` into the Primalist branch made the kind's rows override both base rows for every class.
The cross-class guard (`KIND_ROW_OVERRIDES` is empty) and Felsworn's coverage test then failed: a Fel Rift `map_id`
read proved "teleporting group members to Stormwind" as behaviour instead of data.

Every verdict the portal teleport kind writes carries `nearby_gameobject_count`. No Primalist class file entry measures
`map_id` or `position_y` as its metric, and none of the 173 archived Primalist verdict files under
`.agents/plans/primalist-conformance/` holds a verdict with either metric. The two rows prove nothing for Primalist.

## Options

- Allow the overrides in `KIND_ROW_OVERRIDES`: changes Felsworn's coverage against ADR 1332.
- Drop the kind's `map_id` and `position_y` rows and its `map_id` promise, so the base rows apply. Chosen.

## Decision

- `kinds/portal_teleport.py` keeps only `METRIC_EVIDENCE = {'nearby_gameobject_count': 'event'}` and no
  `STATE_PROMISES`.
- `kinds/test_portal_teleport.py` asserts the module rows, the base rows, and the coverage of a learned `map_id` read
  (data for every clause) and a learned `position_y` read (behaviour for a teleport clause, data otherwise).

## Consequences

- Merged `metric_evidence()` and `state_promises()` equal `origin/main`'s for `map_id` and `position_y`.
- No Primalist coverage row changes, and `conformance.py generate --class 31` output is unchanged.
- A later Primalist claim proved by a `map_id` read alone stays data; a destination proof reads `position_y`.

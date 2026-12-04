# 1553. An ally arm may group up to 21 allies

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Strength In Unison 300860: "Increases your melee haste by 1% for each ally within $a1 yds, up to a maximum of 20%."
The per-ally part is proven with three and four grouped allies. The cap needs more allies in range than the cap, so
at least 21, but `metric_delta` `ally_arm` stopped at 16 (`ALLY_IDS`, `ally` to `ally16`; ADR 1343). Scenario
schema 2 admits 25 players (`run.py` `MAX_PLAYERS`, `MaximumPlayers` in `CoAGameplayTest.cpp`), so 21 allies and the
caster fit without a harness change (Guardian claim 21).

## Options

- Count caster-owned player-controlled units next to 16 allies: mixes two kinds of unit in one count, and the cap
  would rest on how the script counts pets.
- Extend the ally ids to `ally21`. Chosen: the same grouped players, the same steps, five more ids.

## Decision

- `ALLY_IDS` runs from `ally` to `ally21`; `allies` takes 0 to 21. `ally17` to `ally19` join raid subgroup 4 and
  `ally20` and `ally21` subgroup 5 (`Group::AddMember` fills the first subgroup with fewer than five), so a read on
  them needs a `reach_source`, as for `ally5` to `ally16`.
- Opt-in: an entry of 16 allies or fewer generates exactly as before.

## Consequences

- Every finished class regenerates byte-identical.
- Guardian Strength In Unison 300860 `cap`: 21 grouped allies at the caster read attack time 2300 / 1.20 ms, not
  2300 / 1.21 ms.
- Test: `test_ally_arm.AllyArmScenarioTests`
  `.test_twenty_one_allies_take_schema_two_and_the_last_two_stand_in_raid_subgroup_five`.

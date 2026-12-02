# 1479. A pushback reduction entry can co-learn spells

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Amends: [ADR 0543](0543-a-pushback-reduction-is-judged-from-game-time-cast-ends.md) (adds one optional entry field)

## Context

The `pushback_reduction` kind learns `cast_spell` and `reducer_spell` (or learns the reducer between the phases with
`reducer_learn`), and nothing else. Weaver Form 804980 is taught by the talent Weaver Form 706940: the Venomancer
refresh (`AscensionVenomancer.cpp`, run when the form is applied and every 500 ms) unlearns 804980 when neither the
talent aura nor the talent spell is known. The Venomancer entry `804980 behaviour_metric_delta pushback_game_time`
therefore lost the form before its reduced casts and read 0% against the tooltip's 70% (mentor decision D-18, root
cause c5 item 2). The form must hold through the casts, so the talent must be known before the first cast.

## Options

- `caster_auras: [[706940, 1]]`. Rejected: it removes and sets the aura before each cast, and a refresh in that gap
  unlearns the form.
- Learn the talent as the reducer (`reducer_learn`). Rejected: the reduction would no longer be the form's own cast.
- An optional `co_learn` list learned with `cast_spell` before the first cast. Chosen.

## Decision

- `pushback_reduction` accepts `co_learn` (`[spell, ...]`): the spells are learned right after `cast_spell` (and the
  reducer when it is not `reducer_learn`), before the first cast; the contract names them. The model is unchanged.
- Without the field the scenario is unchanged.
- The Venomancer Weaver Form entry co-learns 706940.

## Consequences

- Classes 13, 14, 15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27 and 31 regenerate byte-identically against the
  base ea436b49b2.
- Tests: `kinds/test_pushback_reduction.py` checks the learn precedes the first cast and that an empty list leaves the
  scenario unchanged.

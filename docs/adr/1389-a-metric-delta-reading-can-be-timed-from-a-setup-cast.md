# 1389. A metric-delta reading can be timed from a setup cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29
- Extends: the `metric_delta` `game_time` stamps (`behaviours.with_game_time`, ADR 0501) through a new option module
  (`metric_delta_options/game_time_anchor.py`, ADR 0582)

## Context

Ranger Barbed Quills 800077 (claim 265): "Damage dealt by Quills now spreads your periodic effects ... and extends
their duration by 2 sec." `aura_ascension_ranger_barbed_quills` (`AscensionRangerTalents.cpp`) adds 561161
Effect[0] (1999 + 1 = 2000 ms) to the remaining duration of each of the caster's negative family-27 periodic auras on
the struck enemy. The claim needs a periodic that exists before the Quills hit (Ravage 803864, 12000 ms) and a reading
that shows it ending 14000 ms after its own cast. `game_time` stamps the trigger cast (Quills), so its windows bound a
reading from Quills, not from Ravage: the gap between the two casts is only the nominal `setup_wait_ms`. An
`aura_duration_ms` gain would time it, but that metric is a readback (`coverage.METRIC_EVIDENCE`), so the claim would
stay data. `apply_stamp` (ADR 1236) times an aura apply through the encounter timeline, which needs a striker and
makes the scenario exclusive in a simulated-clock batch.

## Decision

- New option `game_time_anchor`: `{"setup_spell", "after", optional "expired", "source"}` on an entry with
  `game_time` whose `setup_casts` name `setup_spell` (never the trigger); `expired` exactly when the entry reads an
  expiry; no attack swings.
- `fixtures`: one `game_time_ms` read right before the treatment phase's last setup cast of `setup_spell`
  (`<spell> game_time setup <setup_spell>`); every other step, including the entry's own `game_time` stamps, is
  unchanged.
- `verdict`: the after (and expired) stamp minus the setup stamp must lie in its window, else `alert` (the rule of the
  trigger windows); a missing stamp is `unmeasured`; an `unmeasured` base verdict is kept. The trigger windows still
  apply.
- Evidence is the entry's metric: `aura` is an event, so an expiry pair timed from the setup cast is behaviour under
  the learned contrast, as the trigger-timed pairs (Assassin 807626).

## Consequences

- Entries without the option generate and judge as before: classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25 and
  27 regenerate byte-identically (tool18 guard, `flow/tool18/progress.md`).
- Tests (`metric_delta_options/test_game_time_anchor.py`): the stamp sits right before the treatment Ravage cast,
  after the before reading and before the trigger stamp; without the option only that stamp is missing; the verdict is
  `ok` inside both windows, `alert` when the after or the expired reading leaves its window from the setup cast,
  `unmeasured` without the stamp, and a failed reading stays an alert; the refusals.
- Ranger tool18: `extend_ravage` (Ravage present 13450..13950 ms and gone 14150..14650 ms after its cast, Quills
  1600 ms after it) and the control `extend_ravage_control` (Wild Strike instead: present 11550..11950 ms, gone
  12150..12650 ms); runs in `flow/tool18/progress.md`.

# ADR 1652 — Attack power arms: an opt-in recast, and no event log without it

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-E (mentor batch M-14, M-14-1, row 329); shared tool
  change under O-12
- **Extends:** the `metric_delta` `attack_power_arms` option (ADR 1284)

## Context

- Ale of The God-King 573064 ("Empower your Honored Ancestor's melee attacks to deal additional Frost damage scaling
  with your attack power.", row 329): the Ale aura on the Ancestor makes each of its melee swings cast 805785 with a
  base point read from the Barbarian's attack power at that swing (`AscensionBarbarianEvents.cpp`, the Ale proc
  handler). The entry `ale_ap` read `spell_damage_total` of 805785 with `attack_power_arms` and alerted "not rising"
  in all four stored runs: after and learned high were 170 / 170, 260 / 260, 911 / 911 and 825 / 825.
- `attack_power_arms` sets its fixture aura after the after reading and reads the metric again. It repeats no cast,
  so on an event log (a total, a count, a minimum or a maximum of logged events) no event enters between the two
  reads of an arm: learned high equals after on every server. The option was written for Burning Commander 92089
  (Felsworn), whose Armor and resistances are states recomputed by a passive tick.
- No other option gives a pet proc its own hits at a second attack power: `stat_arms` `active_recast` repeats the
  cast block but judges the running total, so a flat hit reads "rising"; `phase_since` refuses a before phase
  without a cast; `power_term_direction` reads the player's own casts and has no pet.

## Options

1. An opt-in `recast` on `attack_power_arms`: the learned arm repeats the entry's treatment cast block at the high
   attack power, on a running maximum only; and the option refuses an event log without it.
2. A new kind for proc amounts against attack power: a second judge for the same direction claim.
3. Read the per-hit amount with a time window on the event log (harness C++): wider than the row needs.

## Decision

Option 1, in `metric_delta_options/attack_power_arms.py`:

- `recast` (optional, `true` or `false`; absent or `false` = the scenario, the model and the verdict of ADR 1284,
  byte for byte). With it the learned arm repeats, between its high attack power read and its high metric read, the
  steps after the last `let the first effect fully expire` wait up to the after reading (the block `stat_arms`
  `active_recast` repeats). The control arm is unchanged: the spell is not learned there.
- `recast` needs `cast_in_before: false` and a running-maximum metric (`spell_damage_max`, `spell_heal_max`): read
  again after new events, a maximum is larger only if a larger event was logged, so the unchanged judge (high gain
  above the low gain plus `tolerance`) keeps its meaning. A total or a count rises with any new event and is refused.
- Without `recast` the option refuses an event-log metric (`spell_damage_*`, `spell_heal_*`, absorb, resist and log
  counts, `melee_damage_*`, `melee_attack_count`, `owned_creature_*` damage, heal, cast and proc reads,
  `pet_melee_*`, `spell_energize_*`, `spell_proc_count`, `spell_cast_count`, `spell_go_count`): no event can enter
  between its two reads. State metrics (Armor, resistances, stats, aura amounts) stay accepted.
- A labelled read inside the repeated block (here `<spell> summoned_pet engaged after`) is relabelled
  `<label> attack_power_arms recast`, so the `summoned_pet` judge keeps reading the first block's engagement (the
  harness keeps the last value of a repeated label). The verdict is void when a repeated read differs from the first
  block's read by more than 0.5: the second block did not start as the first.
- When the added waits pass `METRIC_DELTA_UNTIMED_WAIT_MS`, or the scenario already had a timeout, the scenario's
  timeout is recomputed (`hits.timed`), as `stat_arms` does.
- The contract gains one sentence for `recast`. No C++ change: the game server's behaviour is unchanged.

## Consequences

- Entries without the key generate unchanged: `conformance.py generate` on the class files and on 19 with `--stack`
  is byte-identical before and after (`diff -r`), Felsworn's seven `attack_power_arms` entries (Armor and six
  resistances, all state metrics) included.
- `metric_delta_options/test_attack_power_arms.py` (run by `test_kinds.py`): the absent and `false` key give the
  same scenario and model; the step order with `recast`; the relabelled repeated read and its void; the refusals
  (`recast` with `cast_in_before`, `recast` on a total, an event log without `recast`, a non-boolean `recast`).
- Barbarian row 329 (`573064 ale_ap`, D-m14-1): `spell_damage_max` of 805785 by the pet on the dummy, `critical`
  false, `tolerance` 30, `recast`. Result in the TL-E report.

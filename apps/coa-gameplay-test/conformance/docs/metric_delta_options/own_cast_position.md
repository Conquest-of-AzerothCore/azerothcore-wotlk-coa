# Own-cast position (`metric_delta` `own_cast_position`, ADR 1692)

`own_cast_position: true` is for an entry that reads where a unit stands after the caster's own cast: `metric` is
`position_x`, `position_y`, `map_id` or `distance_2d`, `trigger_spell` is the entry's spell, `cast_in_before` is
false (the before phase makes no cast), and setup casts, if any, are repeated in the before phase
(`setup_in_before`), so the cast is the only difference between the two readings. `expected` and `before_expected`
must lie more than twice the `tolerance` apart, so one reading cannot pass in both phases. Refused with
`setup_only_after`, `gate_timing` `start`, `trigger_only_after`, swings, a trigger item, a forced chance, an
`evidence_metric` or `displacement`. ADR 1703 (provisional) also refuses `before_at_least`, `after_at_least`,
`after_at_most`, `after_auras`, `before_auras`, `expected_ratio`, `phase_power` and `setup_only_before`: each widens the
acceptance of a phase or adds a difference besides the own cast.

With [`binder_activate`](binder_activate.md) the rule inverts: both phases cast (`cast_in_before` true, the bind is
the only difference between them) and `cast_in_before` false is refused.

The scenario is unchanged. The model names the evidence metric `own_cast_position`, a state the module declares,
promised by `teleport\w*|swap\w* places|back to|rewind\w*|yank\w*|pull\w*|location|position`: a conformant verdict
of a clause with one of these words counts as behaviour (`coverage.promised_state`, the learned contrast of the
plain metric_delta). Without the key, `position_x` stays an unpromised state and `map_id` a readback: data.

Chronomancer (class 22, mentor M-2-21 item T6): Temporal Return 583403 `return_x`, Dimensional Divergence 802790
`swap_caster`, Teleport: Caverns of Time 804753 `caverns_map` and `caverns_x`; Rewind 801294 `rewind_x` with
[`recorded_shift`](recorded_shift.md).
Temporal Return 583403 `inn_return` (row 135), with [`binder_activate`](binder_activate.md).

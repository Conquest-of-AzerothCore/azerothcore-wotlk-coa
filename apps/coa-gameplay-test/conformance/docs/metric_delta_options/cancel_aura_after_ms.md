# Client cancel after the trigger (`metric_delta` `cancel_aura_after_ms`, ADR 1657)

`cancel_aura_after_ms` is `{"spell": id, "ms": n}`. In the treatment phase only, `ms` after the trigger cast, the caster
sends the client's cancel of aura `spell` (the harness `cancel_aura` step, CMSG_CANCEL_AURA). The reading keeps its
time: it follows the trigger cast by `wait_ms`, so `ms` must be below `wait_ms`. Refused with `attack_swings`, with a
strike or `target_health_after` timed after the trigger, and with another option that adds after-trigger steps. Absent,
the scenario is unchanged.

Use it for a claim that an effect can or cannot be cancelled. Pair it with a control that the same step ends an effect
that can be cancelled, so a harness that sends nothing does not pass.

Named points: `after_trigger_steps` (the wait and the cancel) and `fixtures` (the rest of the wait).

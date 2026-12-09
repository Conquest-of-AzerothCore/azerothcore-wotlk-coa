# Target health refresh (`metric_delta` `target_health_refresh`, ADR 1596, provisional)

`target_health_refresh` is `{"every_ms": N, "count": N, "pct": N}`. Right after each cast of the entry's
`trigger_spell` (named point `after_trigger_steps`), the scenario waits `every_ms` and sets the dummy's health to `pct`
percent of its fixture maximum (harness `set_health` on the dummy), `count` times. The reading follows the last refresh
by `wait_ms`. It is a precondition fixture: it keeps the dummy alive through a reading that outlasts a spell's own
damage to it, such as a charm whose periodic share of the target's health would kill it first. The trigger must be cast
at the dummy, without attack swings; `every_ms` is at least 1000, `count` 1 to 10 and `pct` 1 to 100. Absent, the
scenario is unchanged. `set_health_pct` cannot serve: it only lowers health.

Tinker: Control Mechanical 807846 `control_lasts` (the charm still holds at 90% of its 5 min duration and is gone past
110% of it, while its 2% per 3 sec short-circuit would kill the dummy at about 150 s).

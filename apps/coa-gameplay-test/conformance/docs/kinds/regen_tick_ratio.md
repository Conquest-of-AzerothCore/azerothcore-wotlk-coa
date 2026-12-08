# Regeneration tick ratio (`behaviour_metric_delta`, `kind: "regen_tick_ratio"`, ADR 1642)

A health regeneration percent claim ("increasing their health regeneration by $805843s3%") is judged on the size of
one out-of-combat regeneration tick. The entry names `aura` (it must carry `SPELL_AURA_MOD_HEALTH_REGEN_PERCENT`, 88),
`aura_source` (why that aura stands for the claim), `expected_ratio` (from the tooltip), `start_health`, `reads` and
`read_ms`; `label_suffix` defaults to `regen_tick_ratio`.

Three arms run in turn on the caster: `control` (the aura removed), `treatment` (the aura set by the harness) and
`control after` (removed again). Each arm sets the caster's health to `start_health` and reads it `reads` times,
`read_ms` apart. `read_ms` is below the 2000 ms regeneration timer (`Player::RegenerateAll`) and the window holds at
least four ticks, so each rise between two reads is one tick.

An arm needs at least three rises, all of one size; a fall, fewer rises, several sizes or a `control after` tick that
differs from the `control` tick is `unmeasured`. `Player::RegenerateHealth` truncates the tick, so a control tick `C`
stands for an amount in `[C, C + 1)`. The treatment tick must lie in `[floor(r x C), ceil(r x (C + 1)) - 1]` for the
ratio `r`, or the verdict is `alert`. The model metric is `health` (event evidence).

Barbarian: Ramhorn Rage 805804 `regen_ratio`, with 805843 (the aura Ramhorn Rage adds to party members); two runs
read ticks of 13 without it and 27 with it, inside `[26, 27]`. The grant to a grouped ally is the `metric_delta` aura
read `ally_regen_aura`.

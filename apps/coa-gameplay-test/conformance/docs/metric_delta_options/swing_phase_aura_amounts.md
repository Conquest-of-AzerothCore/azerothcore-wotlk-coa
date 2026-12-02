# Swing phase aura amounts (`metric_delta` `swing_phase_aura_amounts`, ADR 1470)

`swing_phase_aura_amounts` is `true` or absent. `phase_aura_amounts` adds its amount steps through `phase_steps`,
which only `cast_steps` calls, so an `attack_swings` flow sets the phase aura without its amount. With this option,
through the named point `attack_phase_steps`, each auto-attack phase sets every `phase_aura_amounts` triple right
after the phase aura steps, before the settle wait and the first swing; `fixtures` names the amounts in the contract.
It needs `attack_swings` and `phase_aura_amounts`, and every amount must name a phase aura (an auto-attack phase sets
no after aura).

It is opt-in because Cultist 92131 `damage_melee` (a finished class) carries `phase_aura_amounts` in a swing flow and
its counted scenario must regenerate unchanged.

Use: Starcaller swing reads of a non-critical maximum (`spell_damage_max` with `critical: false`), where Thundering
Strikes 16255 at -100% must be in force: a critical hit is filtered out and the reading falls to 0 (lot W
`680215 charge_stacks_0`, lane F note `phase-aura-amounts-skip-swing-flows`).

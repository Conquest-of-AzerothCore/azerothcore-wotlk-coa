# Enemy power (`metric_delta` `enemy_power`, ADR 1645, provisional)

`enemy_power` is `[power type, value]` (type 0..6, value above 0). At the start of each phase, before the trigger, the
enemy player's power of that type is set to the value with the harness `set_power` fixture, so a `power` reading of
the enemy after its `enemy_casts` is the value less what those casts spent. The entry needs an enemy player
(`enemy_player_race`), `enemy_casts` and `enemy_regeneration_off` (without it a regeneration tick between the
fixture and the cast would refill part of the spend). Absent, the scenario is unchanged.

Use it for a cost claim on enemies read as a real spend (`power`, a state read promised by "cost"), where
`spell_power_cost` only reads the cost the server would compute back. With `enemy_casts_in_before` and
`cast_in_before` false, the before phase reads the stock spend and the after phase the spend under the trigger.

Named points: `check`, `phase_steps` (the enemy's `set_power`) and `fixtures` (the contract).

Barbarian: Spirit of Conflict 707764 (row 205), an enemy mage's Arcane Explosion 10202 at 1000 mana.

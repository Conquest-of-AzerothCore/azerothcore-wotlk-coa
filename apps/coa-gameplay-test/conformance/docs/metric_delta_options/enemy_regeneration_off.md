# Enemy regeneration off (`metric_delta` `enemy_regeneration_off`, ADR 1578, provisional)

`enemy_regeneration_off` is `true`. It sets `allow_regeneration` false on the enemy player of the scenario (the harness
then refuses that player's power and health regeneration), so a power or health amount the enemy loses to a drain or
a hit stays lost until the reading. The entry needs an enemy player (`enemy_player_race`); the caster's own
regeneration is unchanged (`disable_regeneration` covers it). Absent, the scenario is unchanged.

Use it for a read of the enemy player's power or health after a drain: without it the enemy's regeneration ticks
between the drain and the reading refill part of the amount.

Named points: `check` and `fixtures` (the enemy player's `allow_regeneration` and the contract).

Tinker: no committed entry yet; the Innate Brilliance drain probe (653273) read 187 mana drained in two runs with it.

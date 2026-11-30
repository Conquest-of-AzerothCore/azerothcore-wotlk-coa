# Target reaction (`metric_delta` `target_reaction`, ADR 1417, provisional)

`target_reaction` is `1` (defensive) or `2` (aggressive): the dummy's creature fixture gets that `reaction`, which the
harness applies with `Creature::SetReactState` (CoAGameplayTest.cpp:3893-3895; `run.py` already accepts 0-2). Absent,
the dummy keeps the harness default, passive (0), and the scenario is unchanged. Refused for a scenario without the
dummy. The dummy stays stationary.

Named points: `fixtures` (the dummy's `reaction`, contract sentence), `model`.

Reaper claim 139 (mentor M-r9-4): a hostile dummy placed with `dummy_distance` beyond the stealthed caster's aggro
range, the lure inside its aggro range, so that the taunt effect finds a threat list (`EffectTaunt`,
SpellEffects.cpp:4431-4445); the reading is 561827's applications.

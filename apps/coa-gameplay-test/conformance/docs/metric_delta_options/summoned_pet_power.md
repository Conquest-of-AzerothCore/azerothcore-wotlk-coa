# Summoned pet power (`metric_delta` `summoned_pet_power`, ADR 1511, provisional)

`summoned_pet_power` is `{"power": 0 to 6, "value": n}` or absent. After the last setup cast of each phase (and its
`setup_wait_ms`) the current pet's power of that type is set to `value` with the existing harness `set_power` step and
`pet: true`, through the named point `setup_cast_steps`, before the trigger and the read. It needs `setup_casts` (the
cast that summons the pet) and is refused with `tamed_pet`, which sets its own pet's power. Without a current pet the
harness step fails the run. `fixtures` says so in the contract. Absent, the scenario is unchanged.

Knight of Xoroth: Lesser Pestilence 806962 on the Greater Imp is a permanent aura (DurationIndex 21) whose
`PERIODIC_ENERGIZE` tick the engine skips at full power (`HandlePeriodicEnergizeAuraTick`); the imp's mana set to 0
after its summon lets the ticks land (`300398 lesser_mana`, `lesser_ticks`, claim 27).

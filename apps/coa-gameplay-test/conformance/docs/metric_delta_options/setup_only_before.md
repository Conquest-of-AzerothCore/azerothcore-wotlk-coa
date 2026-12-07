# Setup only before (`metric_delta` `setup_only_before`, ADR 1403, provisional)

`setup_only_before` is `true` or absent. On an entry with `setup_in_before` (so `cast_in_before` false, `setup_casts`
and the default gate timing), the setup casts are made in the before phase only: the after phase skips them and casts
the trigger on the state the before phase left. Use it when a setup cast cannot be repeated in the after phase, such as
a cast refused in combat after the before phase put the caster in combat. Refused with `after_setup_reads`,
`after_setup_stacks`, `after_setup_auras` or `after_setup_owned_auras`, which read the after phase's setup casts.
Absent, the scenario is unchanged.

Named point: the after phase's `cast_steps` call (no setup casts with the option); `fixtures` (contract sentence).

Reaper: Deathstalker 804054 "Dealing damage will break the effect." (claim 309): Underwalk 800797 and Deathstalker in
the before phase (807775 read 1), Murder 504622 at the dummy in the after phase, 807775 read 500 ms later. Lot B
prove-13 was void because the after phase's Underwalk was refused (reason 1, in combat).

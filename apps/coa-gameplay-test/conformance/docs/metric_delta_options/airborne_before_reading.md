# Airborne before reading (`metric_delta` `airborne_before_reading`, ADR 1593, provisional)

`airborne_before_reading` is `{"airborne_ms": a, "landed_ms": l}` (each 1 to 10000). Right before the judged before
and after readings, the caster holds the native `falling` movement flag for `a` ms (harness `set_moving`), the flag is
cleared, and `l` ms pass. A server check of the player's movement flags then sees the caster airborne and, later,
landed, in both phases. The flag is a precondition fixture: the socketless harness session sends no client fall, so
a landing the server waits for never comes without it. The entry measures the caster, without attack swings or an
expiry reading. The scenario timeout is recomputed with the added waits. Absent, the scenario is unchanged.

Tinker: Mechsuit: Activate Jets 801389 `landing_blast` (claim 327, "When you hit the ground you blast nearby
enemies"): 750 ms airborne and 750 ms landed; Jet Exhaust 801390 hits a dummy 5 yd away 0 times uncast and once after
the cast, in both runs; `landing_no_fall` (no option) reads 0 after the cast.

# 0049. Pyromancer Flame Step surges the swim speed in water

- Status: accepted
- Date: 2026-12-14
- Issue: #13794

## Context

Flame Step 801911 reads "Dash `$801929a1` yds in the direction you're moving, ..." (20 yd, SpellRadius 9 of 801929
effect 0), with no exception for water. Since #6527 a moving caster is carried by a speed surge to the dash's 35 yd/s
for 20 / 35 s instead of a forced spline, which would drop the client's auto-run; #7993 keeps the surge under Dazed
(`StartDash` and `UpdateDash` in `AscensionPyromancer.cpp`). The surge set only `MOVE_RUN`. A swimming client moves
at its swim speed, so a moving cast in water gave no dash.

## Options

- Surge every movement type: changes speeds the caster is not using and their restore.
- Surge the movement type the caster is using: `MOVE_SWIM` while `MOVEMENTFLAG_SWIMMING` is set, `MOVE_RUN` otherwise;
  keep it in the class state so the re-application and the restore use the same type.
- Use the forced charge spline in water: brings back the #6527 auto-run loss for swimmers.

## Decision

The second option. `PyromancerState` keeps `surgeMove` beside `surgeMs` and `surgeRate`; the surge rate is computed
from that type's own speed, as before.

Regression: `scenarios/pyromancer-flame-step-swimming-dash-13794.json`: on dry land a moving cast raises the run speed
rate by at least 1.5 over its own and leaves the swim speed rate; in deep water, after a swimming forward movement
heartbeat, a cast raises the swim speed rate by at least 1.5 over its own, leaves the run speed rate, and the swim speed
rate is restored after the surge. The harness has no client to move the character, so the distance travelled in water is
not measured.

## Consequences

- The class entries of 801911 keep their assertions (stationary casts on dry land use the charge spline).
- A flying caster still gets a run speed surge (`MOVE_FLIGHT` is not handled); not reported, not changed.
- A stationary cast in water still uses the charge spline; not checked in water.
- No engine file, no SQL and no other class.

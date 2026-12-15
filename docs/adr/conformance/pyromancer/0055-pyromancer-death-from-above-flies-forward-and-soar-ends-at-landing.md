# 0055. Pyromancer Death From Above flies forward and Soar ends at landing

- Status: accepted
- Date: 2026-12-15
- Issue: #14407
- Source: owner ruling of 2026-12-15 (decision page, answer B)
- Revises: ADR 0011 (the ground damage no longer ends with Soar's expiry)

## Context

Death From Above 520402 reads "Root enemies in a line for `$520385d` and then soar forward in a blaze of glory, dealing
... Fire damage every `$520404T2` sec to enemies beneath you for `$520404d`." Spell.dbc (server set, equal to the last
live patch): effect 0 is LEAP_BACK with base points 149 and MiscValue 0, a vertical knockback of 15.0 that leaves the
caster where it stood; effect 1 (SPELL_EFFECT_ASCENSION_TRIGGER_SPELL_DELAYED, base 499) casts Soar 520404 500 ms
later; effect 2 roots enemies in a 40 yd cone (520385, 3.5 s). Soar lasts 10 s, carries
SPELL_ATTR5_EXTRA_INITIAL_PERIOD and drops a 15 yd, 10 s area 520403 (1000 ms ticks) every 500 ms, 2 yd behind the
caster (TARGET_DEST_CASTER_BACK). ADR 0011 judged the flight out of scope and bounded the damage by removing the areas
when Soar expires.

In the three archived live logs with the spell (21 casts, 2026-08-23/24) Soar is applied 0.44-0.52 s after the cast
and removed 1.22-2.40 s after it, 12 of 21 between 2.30 and 2.40 s; later areas reach rooted enemies the first area
missed. No data source gives the flight's distance or speed: no DBC field, log position or archived reference
(`.agents/plans/pyro-queue/impl2/14407-research.md`).

The owner ruled (#14407, answer B): the caster flies forward for about 2 s, then lands; Soar ends at landing; the areas
already dropped keep their own 10 s; no spell is cast during the flight; the distance should be "similar to the
existing charges of other classes and to the existing Pyromancer leap". The controller set 35 yd, the maximum range of
Dragon Leap 806611 (SpellRange 35), the Pyromancer's existing leap, over 2.0 s, the flight time read from the live Soar
removals. Other classes' forward dashes and targeted leaps reach 10-40 yd at 15-84 yd/s; 17.5 yd/s is slower than all
of them because the 2 s is fixed.

## Options

- A server spline (`MotionMaster::MoveJump`) to the first collision point 35 yd ahead
  (`WorldObject::MovePositionToFirstCollision`, as Flame Step and the Witch Hunter's Vault find their end point), at
  35 yd / 2.0 s, with effect 0's own vertical speed for the arc. The server moves the caster's position along the
  spline every update (`Unit::UpdateSplinePosition`), so Soar's areas follow the flight. Effect 0's knockback must
  not run, or it fights the spline.
- A forward knockback (`Unit::JumpTo`, Hellfire Advance): the client flies the arc and its length is the ballistic
  airtime (1.555 s with the vertical speed 15.0), so 2.0 s would need an invented vertical speed, and the server
  cannot see the landing.
- Keep the vertical leap: rejected by the ruling.

## Decision

The first option, in the class's own files:

- `AscensionPyromancer.h` holds the two values the owner may change in one line each: `DeathFromAboveFlightYards`
  (35.0) and `DeathFromAboveFlightMs` (2000); the speed is their quotient (17.5 yd/s).
- `ApplyContracts` turns 520402's effect 0 into a dummy effect, as for 520868. Its base points still give the arc's
  vertical speed (150 / 10 = 15.0, an apex of 5.8 yd). Its LEAP_BACK refused the cast while rooted
  (`Spell::CheckCast`, SPELL_FAILED_ROOTED); the class keeps that refusal.
- `StartDeathFromAbove` runs from the cast (`OnSpellCast`): end point, `MoveJump`, the anticheat and teleport
  allowances of `Spell::EffectJumpDest`, and a 50 ms landing poll on the caster's class scheduler that waits for the
  spline to finish, as the Sun Cleric's Val'kyr landing does (players get no movement inform). A collision or rising
  ground shortens the path and so the flight. At landing, or if the caster dies or leaves the world, the flight ends
  and the class removes the caster's Soar.
- `OnSpellCheckCast`: from the cast to the landing every untriggered spell of the caster fails with
  SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW (the Chronomancer's refusal); triggered spells (the root, Soar, the areas) run.
  A Soar that arrives after the landing is refused, so a flight shorter than Soar's 500 ms delay (an obstacle within
  8.75 yd) leaves no Soar and drops no area.
- Removing Soar at landing is not an expiry, so ADR 0011's expiry hook leaves each area its own 10 s. The hook stays
  for a Soar that reaches its 10 s without a flight: one cast by a unit that is not a Pyromancer player (no flight
  and no landing gate), or, if the server restores it, a Soar saved by an instant logout in mid-flight.

Expected on open ground, derived from the DBC and the two values: areas drop 0.5, 1.0 and 1.5 s after the cast (Soar's
0, 0.5 and 1.0 s) and at 2.0 s when Soar's tick comes before the landing poll: 3 or 4 areas, dropped while the caster
is 8.75, 17.5, 26.25 (35) yd along the flight and centred 2 yd behind it, at 6.75, 15.5, 24.25 (33) yd; the last ends
at most about 12.05 s after the cast. A target holds one application of 520403 per
caster at a time (`Aura::CanStackWith`, `Aura::UpdateTargetMap`), so an enemy 3 yd ahead is ticked by the first area
(1.5 to 10.5 s) and maybe once more by the second: 9 to 11 ticks, the same window ADR 0011 measured.

Regressions:

- `scenarios/pyromancer-death-from-above-forward-flight-14407.json` (new): 17.5 yd/s spline of at most 2001 ms
  (`MoveSpline` counts 1 ms plus the 3D length over the speed);
  Dragon's Wrath refused (173) at 0.3 s and 0.8 s and cast before and after the flight; Soar present at 0.8 s and gone
  at 2.5 s; landing 31 to 32.5 yd past a dummy 3 yd ahead; 3 or 4 areas at 2.5 s and at 6 s; a dummy 25 yd ahead,
  out of reach of areas left where the caster stood, ticked 2 to 4 times between 2.5 and 6 s; no area at 13 s; no
  tick after 13 s; 9 to 11 ticks on the near dummy, 9 to 12 on the far one.
- `scenarios/pyromancer-death-from-above-wall-ends-flight-14407.json` (new): facing the Crossroads watchtower wall
  (the spot of `bloodmage-hunter-hunted-ally-wall-9973`), the caster lands within 3 yd on the tower floor, with no
  Soar and no area at 1 s and 3 s.
- `scenarios/pyromancer-death-from-above-ground-duration.json` (ADR 0011's, rewritten): Soar ended by 3 s, no area at
  13 s instead of 12 s, ticks unchanged; it now starts at the fixed Northshire spot facing +x.
- That spot is (-8917.41, -124.0, 81.6184): the navigation mesh is open for 45 yd along +x there, and the terrain
  35 yd ahead lies 0.10 yd above the start. The usual Northshire spot (-8917.41, -115.853) is not: its mesh ends
  17.2 yd ahead on +x, which cuts the flight to a 975 ms spline.

## Consequences

- Class entries `520402 ticks`, `areas_held`, `areas_gone`, `tick_sp0` and `tick_sp1000` start at that spot.
  `areas_gone` reads at 13 s (game time 13.0 to 13.6 s) instead of 12 s; `ticks` (9 to 11) and `areas_held` (at
  least one at 3 s) keep their values with the new derivation; the clause's reason cites this ADR.
- The flight length and speed are the controller's choice on the owner's guidance, not a measured value; the
  owner may change either constant. The cluster of live Soar removals near 2.4 s and Soar's dummy effect (40, 5,
  2500) stay unexplained.
- The root cone, the damage values, the areas' period and radius, and the 520808 hit of Soar's third effect are
  unchanged. A Death From Above cast by a unit that is not a Pyromancer player gets no flight.
- How a rendered client draws the flight is not observed (socketless sessions).
- No engine file, no SQL and no other class.

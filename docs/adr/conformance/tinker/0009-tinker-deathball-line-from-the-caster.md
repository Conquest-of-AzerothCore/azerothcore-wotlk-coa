# 0009. Tinker Deathball line starts at the caster

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-9-3 (fix note F-tk-7, confirmed defect, mechanism read in the code)

## Context

Deathball 500236 (Tinker claims "Launch 3 Deathballs in a line, increasing in speed the further they travel." and
"They explode when they come into contact with an enemy, ..."). The script's own geometry puts ball n at 1 + 1.5 n yd
ahead along the caster's facing (`AscensionTinkerSummons.cpp`, `MovePositionToFirstCollision(position, 1 + n * 1.5f,
0)`), each ball rolling 40 yd along its facing.

500236 has three SUMMON effects of 226312: Effect[0] targets DEST_CASTER, Effect[1] DEST_CASTER_RIGHT (49) and Effect[2]
DEST_CASTER_LEFT (50), both with SpellRadius 195 = 8 yd (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba). Target
selection ends each effect with `m_targets.SetDst(dest)` (`Spell::SelectImplicitCasterDestTargets`), so the last one,
the LEFT 8 yd, is the spell's destination. The Tinker summon hook prevents the default summons and calls
`Summon(player, target, 500236, &position)` with `GetExplTargetDest()` (`AscensionTinkerAbilities.cpp`), and `Summon`
used that destination as the origin of the column: the three balls started 8 yd to the caster's left and rolled along
that line, so a target on the caster's facing line was never struck. Lane T5 probes k0-k5 read the same (balls 1 yd
ahead and 8 yd to the left, rolling along +x with the caster facing +x). Live logs (coa-history, log 82, 40 Deathball
casts by one Tinker): in 14 of the 15 casts where two or more balls struck, they struck a common target, including
normal-size mobs hit by all three balls within 5 ms, so the live balls roll along one line through the target.

## Options

- Keep the DBC's RIGHT and LEFT effect targets for the balls (8 yd abreast): contradicts "in a line" and the live
  logs. Not done; the DBC targets stay unused by the script, as before.
- Use the caster's position as the origin for 500236 in `Summon`: chosen.

## Decision

`Summon` takes the destination as the origin of the column for every spell except 500236, whose origin is the
caster's position. Count 3, the 1 + 1.5 n spacing, the 40 yd roll, the contact radius and the damage do not change.

Regression (class file, claim 32 and the clause "Launch 3 Deathballs in a line"): `deathball_contact` places a dummy on
the caster's facing line, 6 yd ahead: 3 hits of 806074 (one per ball), the primary dummy behind it 0.
`deathball_side_control` reads the same line dummy (3) and a dummy at (30, 8) on the line the balls rolled along
before the fix (0). `deathball_amount_min` and `deathball_amount_max` keep their expectation of 1267 +- 33 on the
line dummy (read 1283 to 1287 in both runs), with critical hits excluded (`critical` false): the creature-cast hit
rolls its own critical chance and one read 1929 (a critical, 1.5 x) in an earlier run of the reworked entry.
A control dummy at (6, 8) or (12, 8) is not usable: the explosions' 8 yd radius (SpellRadius 14) reaches it (3 and 1
hits measured).

## Consequences

- The balls start on the caster's line and strike the first enemy on it, like the live ones.
- Only Tinker's own file changes; other summons keep using the cast destination.
- The T5 entries `deathball_contact`, `deathball_amount_min`, `deathball_amount_max` and `deathball_side_control` no
  longer describe the offset line: their dummies move to the caster's line and the control to the old line.

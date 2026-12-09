# 0037. Pyromancer Flame Step hits once, at the cast, in its DBC cone

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2h-3 (expert residual of lane F26, claim 289, fix F37)
- Supersedes: the retarget paragraph of [0026](0026-pyromancer-flame-step-path-hit-uses-the-tooltip-numbers.md)
  (803459 effect 0 given `TARGET_UNIT_TARGET_ENEMY`); its copy of 801929 effect 1's points stays.

## Context

Flame Step 801911 reads "Dash `$801929a1` yds in the direction you're moving, dealing
`${$801929m2+$801929ppl2+$spfi*.4}` Fire Damage to enemies in your path".

In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) 801929 effect 1 and 803459 effect 0 target
`TARGET_UNIT_CONE_ENEMY_24`, SpellRadius 207 (20 yd). No `spell_cone` row names either spell, so the engine uses a
24 degree cone in front of the caster (`Spell::SelectImplicitConeTargets`): about 4.25 yd to each side at its far
end. It is the dash's path seen from the start point.

Live logs hold 1,018 hits of 801929 in 56 logs: every hit lands 0-14 ms after the cast, all hits of one cast within
7 ms, one hit per enemy, in 216 casts of 216. The area is resolved once, at the cast, from the start position. Live
logs hold no positions, so the shape comes from the DBC.

The class code (`UpdateDash`) cast 803459 on each enemy within 2 yd of the segment walked at each update, for
2,000 ms. Read, not measured: no hit landed at the cast; a moving caster surged for 571 ms and kept hitting what it
passed for the remaining 1.4 s, beyond the 20 yd of the text and the DBC; a caster whose movement is blocked hit
nothing ahead. ADR 0026 had also given 803459 a single-target targeting so that one enemy's cast could not hit
another through the cone.

## Options

- Keep the per-update corridor: it contradicts the live timing (hits at the cast) and the DBC area.
- Cast 801929 for the hit: its effect 0 is a charge to a destination, which the dash code already replaces.
- Cast 803459 once at the dash start with its DBC cone, with the points ADR 0026 copies.

## Decision

The third option. `StartDash` casts 803459 once from the player, before either branch (the run-speed surge of a
moving caster or the lunge of a standing one). The contract no longer retargets 803459 effect 0; it keeps the copy of
801929 effect 1's points. `UpdateDash` keeps only the surge; the per-update path hits and their state (`dashMs`,
`dashPrevious`, `dashHits`) are removed. The surge and the lunge are unchanged, and Hasty Incantation's +10 yd radius
modifier, which names 803459, lengthens the cone with the dash.

The cone faces where the caster faces, as the DBC targets it (the DBC dash target is `TARGET_DEST_CASTER_FRONT`): a
sideways or backward dash hits ahead of the caster, not what it crosses. Live logs cannot show this; the owner may
reverse it.

Regression: `scenarios/pyromancer-flame-step-cone-at-cast.json`: a caster facing +X and five dummies. Dummies 12 yd
ahead and 18 yd ahead, 3 yd aside (9.46 degrees: inside the cone, outside the old corridor) take one hit each,
already there 100 ms after the cast and still one 2.5 s later, 127 at 0 spell power and 447 at 1,000; dummies 8 yd
ahead and 6 yd aside, 26 yd ahead and 5 yd behind take none. A moving caster that the server does not displace hits
the dummy 12 yd ahead once at the cast and never again. `pyromancer-flame-step-path-damage.json`,
`pyromancer-flame-step-dash-movement.json` and `pyromancer-hasty-incantation-flame-step.json` keep every assertion;
the first one's contract now describes the cone.

## Consequences

- Lot G2 re-proves claim 289 (`path_damage`, `path_damage_sp`, `free_stun`, `free_root`) and every entry naming
  801911, 801929, 803459 or Hasty Incantation 802169.
- Observations, not changed: a sideways or backward dash hits ahead of the caster; no critical Flame Step hit in
  1,018 on live (ours not measured).
- No engine file, no shared CoA file and no other class.

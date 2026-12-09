# Far target (`metric_delta` `far_target`, ADR 1428, provisional)

`far_target` is `{"dx": yards, "moves": [yards, ...], "entry"?: id}`. It adds a second stationary creature, `far` (the
dummy's entry unless `entry` is given), spawned `dx` yards along x from the caster (nonzero, at most 100, the harness
creature offset). Right before the one trigger cast of the scenario the caster makes one `relocate` per move (each
nonzero, toward `dx`, at most 20 yd, the `run.py` relocate limit; ADR 0713 keeps `relocate_before_trigger` at one such
move), and that cast targets `far` instead of the dummy. The moves must end within 5 yd of the offset, or within
`reach` yards when given (over 5, at most 40; ADR 1568, provisional): a ranged trigger refused `TOO_CLOSE` at 5 yd
names the farther end distance it is cast from. The dummy keeps
its place, so the setup casts, the caster's attack and readings can still name it, and readings on the far creature
name it in `fields` (`{"target": "far"}`).

Refused: a trigger target other than the dummy, `attack_swings`, a trigger item, or a scenario with other than one
trigger cast (the caster moves once; use `cast_in_before: false` or `trigger_only_after`). Absent, the scenario is
unchanged.

Named points: `check`, `fixtures` (moves, retargeted cast, far creature, contract sentence), `model`.

Reaper: Spectral Scythe 500484 "Striking enemies with Soul Strike causes the Spectral Scythe to attack that enemy"
(lot C claim 45): the Scythes engage the dummy at 3 yd; the far creature stands at dx -45 (ground level on -x, and far
enough that no Scythe aggroes it on sight; at 22 yd one did, lot C diag-01), the caster moves -20, -20, -2 and Soul
Strikes it, the layout of the catalog regression `reaper-spectral-scythe-follows-soul-strike.json` (Reaper ADR 0019).

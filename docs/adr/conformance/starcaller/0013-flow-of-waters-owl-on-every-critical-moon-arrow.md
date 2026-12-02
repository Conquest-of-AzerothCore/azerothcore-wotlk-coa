# 0013. Flow of Waters sends the Owl on every critical Moon Arrow

- Status: accepted (mentor M12-1, 2026-12-02)
- Date: 2026-12-02

## Context

Flow of Waters `560539`: "critical strikes with Moon Arrow increase the maximum mana ... of a nearby ally". The
tooltip states no chance; Spell.dbc ProcChance is 35. `rev_20260909_06` inserted its `spell_proc` row with Chance
100, but the generated `rev_20260919_20_coa_proc_chance_parity.sql` (which sorts later) set it to 0, and
`SpellMgr::LoadSpellProcs` replaces 0 with the DBC ProcChance, so the server rolled 35%.

Live (combat logs 169, 170 and 171, 2026-08-23, one Starcaller): 15 critical Moon Arrows `803925`, each followed at
the same timestamp by Flow of Waters `560634` applied on an ally; 12 normal hits, none followed by it; two crits
1.16 s apart each sent an Owl. At 35%, 15 in 15 has a probability of about 1.5e-7. By the owner's order (live, then
DBC, then tooltip text) the expectation is one Owl per critical Moon Arrow.

The class-file entry `560539 owl_rate` read 2.6%, below even 35%. A lane F diagnostic on the current build
(run 20261202-070055) found the second factor in the test, not the server:
- `aura_proc_rate` of `560539` with a critical Moon Arrow event reads 35.5 and 34.9, and 0 for a normal hit: the
  core roll and the aura script's crit filter work;
- a caster with ranged crit rating 100000 landed 60 crits in 60 Moon Arrows and received 19 Owls (19 casts, 19
  applications: a re-cast while the 30 s Owl is active is not refused); without the rating, 4 crits in 60;
- the generated `owl_rate` scenarios run seven streams, and the stream builder rebuilds every player from the
  player fixture without the entry's `player_ratings`, so the casters never had the crit rating: about 7% crits
  times 35% gives the 2.6%.

## Options

- Keep the DBC 35% and leave the text without a chance.
- Set `spell_proc.Chance` to 100 for `560539` in a pending update that sorts after `rev_20260919_20`, as
  `rev_20260921_10_starcaller_highest_order_chance.sql` and `rev_20261003_10_coa_script_rolled_proc_chance.sql` do.

## Decision

`rev_20261202_60_starcaller_flow_of_waters_chance.sql` sets Chance 100 for `560539`. Its header records that
`Tools/Generate-CoAProcChances.py`, which is not in the tree, must keep `560539` at 100 on a regeneration. The
`owl_rate` entry is replaced: `flat_chance_rate` accepts only chances below 100%, and its stream builder drops the
crit fixture.

## Consequences

- Every critical Moon Arrow that the aura script accepts sends the Owl; normal hits send none.
- Regression: class-file behaviours `560539 behaviour_metric_delta owl_per_crit` (Thundering Strikes `16255` at
  +100% crit, ten Moon Arrows, 0 Owls before the learn and 10 after) and the control `owl_non_crit` (the same at -100%,
  0 and 0).
- Not changed: the Owl goes to the nearest raid player, the caster first (`AscensionStarcallerEvents.cpp`), where
  live sent it to other allies; and live also applies `560671`, which the server does not cast. Both are separate
  questions (mentor M12-1 observations).
- The multi-stream builder's loss of `player_ratings` (`stream_scenario`, `kinds/stack_chance_rate.py`) is a
  conformance tool defect reported to the controller, not changed here.

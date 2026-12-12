# 1477. A spawn placement kind counts, places and aims owned summons

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Rulings: G-21 (point 6, fixtures), G-39 (no harness change needed)

## Context

The Venomancer (class 29) batch 0 left the spawn claims of seven spells without a check shape (wave C-spawn): a
Serpent's Fang that "spawns a Mushroom below the target" (Blightfang 680763), Decay 800910 "and drop a Mushroom",
"Summon a Fungarian to attack an enemy" (Fungal Assailant 504344), "spawns 3 Mushrooms below the target" (Sporelord
804989), a kill of an enemy "that yields experience or honor" that spawns "a Mushroom beneath them" (From Life Comes
Death 504855), and Brood Trap 803525's "and then attacked by Spiderlings".

The summon kinds in place judge a lifetime (`summon_lifetime`), a fuse time (`spawn_fuse`), a chase, a summon-centred
field, a pickup or running bearings. `metric_delta` with `before_reference` (ADR 1172) judges the distance of one owned
creature (the harness returns the first one), and `after_target_health` kills the dummy only in a treatment that also
learns the talent, with no kill that yields no experience. The class code summons every one of these creatures with the
caster as summoner and owner, so the existing harness reads already see them: the cumulative summon counter, the
GUID-sorted copy positions, the victim filter of `owned_creature_count`, `view_level` and `alive`.

## Decision

- A new pure-Python kind `spawn_placement` (`kinds/spawn_placement.py`, page `docs/kinds/spawn_placement.md`) runs a
  control arm (the trigger cast before the talent is learned, or no cast when the trigger itself summons), an optional
  no-experience kill arm and a treatment arm, and judges the summon count against `copies` (a count, or a DBC range),
  every copy alive at the read, each copy within a DBC SpellRadius of the target (`radius_spell`, `radius_effect`) and,
  with `victim`, every copy attacking the target.
- `kill` holds each arm's creature at 1 health so the real cast kills it; the control and no-experience arms use their
  own creatures. The control and treatment creatures' level for the caster must lie above the caster's grey level,
  and the no-experience creature (`no_xp_entry`) must read as a critter, or the verdict is unmeasured. A grey level
  creature was tried first and dropped: creature level scaling read a level 1 creature at 56 for a level 60 caster
  (prove-1 and prove-2 of the wave), and that creature also survived the 1-health cast.
- The evidence metric is `owned_creature_summon_count` (already an event in `coverage.METRIC_EVIDENCE`); the label is
  `<spell> behaviour_metric_delta <label_suffix>`.

## Consequences

- No shared module changes; no finished class uses the kind, so classes 13, 14, 15, 19 (and 19 with `--stack`), 20,
  21, 23, 25, 27 and 31 regenerate byte-identically.
- Placement bounds come from the DBC, not from the code: "below/beneath/near the target" is the 4 yd radius of the
  Mushroom spell 680764's summon effect (TARGET_DEST_TARGET_RANDOM, radius index 26); Brood Trap's Spiderlings are the
  2 to 6 of 807611 effect 1 (BasePoints 1, DieSides 5).
- A chance roll the forcing fixtures cannot move (Spider Lord 704264's Scarab, `roll_chance_i(ProcChance)`) is not
  modelled: the kind has one treatment cast.
- Tests: `kinds/test_spawn_placement.py` (layout, arms, a spawn in a contrast arm, a wrong count, a copy away from the
  target or not attacking, broken fixtures, refusals).

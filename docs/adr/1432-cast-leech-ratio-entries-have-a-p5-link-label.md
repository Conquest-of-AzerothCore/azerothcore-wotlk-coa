# 1432. cast_leech_ratio entries have a P5 link label

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Rulings: follows ADR 0142 (a P5 pointer names the linked entry's own label) and ADR 1367 (same fix for `crit_rate`
  and `stat_gain`)

## Context

`passives.behaviour_label` raises "behaviour kind ... has no known label format for a P5 link" for a kind missing from
`BEHAVIOUR_LABELS`. `cast_leech_ratio` was missing, so `conformance.py generate --class 30` stopped with exit 1 on the
Reaper passives Soul Harvest 504012, Lamenting 705397 and Anima Ambusher 705424: each has a linked P5 effect and a
`cast_leech_ratio` entry among its candidate entries.

## Decision

- `BEHAVIOUR_LABELS` gains `cast_leech_ratio` → `<spell> <heal_spell> behaviour_ratio[ <label_suffix>]`, the label
  `cast_leech_ratio_scenario` writes.
- No scenario, read or judge changes: the format only fills the `checked by behaviours entry` pointer of the passive
  row. Other kinds without a format still stop generation when they link a P5 effect.

## Consequences

- No finished class links a `cast_leech_ratio` entry to a P5 effect (its generation would have failed), so the
  finished classes regenerate byte-identical (`snapshots.py check`).
- Reaper generation passes the three passives; the P5 rows now point at `504012 573050 behaviour_ratio harvest_heal`,
  `705397 807420 behaviour_ratio ghostly_weapon_heal` and `705424 705425 behaviour_ratio anima_ambush`.
- Tests: `test_p5_link_labels.py`: the format equals the label the generated scenario writes for every Templar fixture
  `cast_leech_ratio` entry, with and without `label_suffix`.

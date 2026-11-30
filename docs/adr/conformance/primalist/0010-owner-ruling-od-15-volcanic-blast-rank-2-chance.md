# 0010. Owner ruling OD-15: Volcanic Blast rank 2 procs at 100%

- Status: accepted (owner ruling OD-15 A, 2026-11-29; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

Volcanic Blast, "Your Physical or Nature damaging critical strikes now deal an additional $s1% of the damage dealt as
Fire damage": rank 1 680451 has `ProcChance` 100 (20%), rank 2 681480 `ProcChance` 90 (40%). The tooltip states no
chance. `rev_20260919_20_coa_proc_chance_parity.sql` (generated) sets 681480's `spell_proc.Chance` to 0, which
restores the DBC 90 (alert `681480 trigger_count`, 239 and 243 against [272, 274]).

## Options

- 100% like the tooltip and rank 1. Chosen by the owner.
- Keep the DBC 90%. Rejected by the owner.

## Decision

`rev_20261129_20_primalist_earth_procs_and_coefficients.sql` rewrites the 681480 `spell_proc` row with `Chance` 100;
it sorts after `rev_20260919_20`, as `rev_20260921_10_starcaller_highest_order_chance.sql` does.

## Consequences

The `primalist-volcanic-blast` catalog scenario and its check now require all 160 rank 2 trials to proc.

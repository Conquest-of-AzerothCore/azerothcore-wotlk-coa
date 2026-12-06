# 1557. An applied proc aura may show its own proc chance

- Status: proposed (provisional number, renumbered at merge); amends ADR 0151
- Date: 2026-12-04

## Context

A `procs` entry learns its aura and reads the chance from the aura's own tooltip. ADR 0151 added `applied_by` for an
aura granted by another spell's cast: the scenario sets the aura, and the chance is the aura's `$<aura>s1` percent
token in the tooltip of that spell. Guardian's Jagged Reinforcement 653279 enchants the shield (enchant 1015); its
equip aura 653281 holds the block proc (ProcChance 30, 5000 ms proc cooldown) and has no tooltip of its own. The
653279 tooltip shows the chance as `$653281h`, the aura's proc chance, not a percent token, so claim 155 ("giving your
blocks a $653281h% chance to guarantee your next attack to critically strike") had no proc entry.

## Considered options

1. Learn 653281. Rejected: the aura has no tooltip to read the chance from, and learning is not how the player gets it.
2. Enchant the shield in every part. Rejected: the procs table has no item-enchant setup, and the aura is what rolls.
3. Let `applied_by` accept the aura's `$<aura>h` token in the granting spell's tooltip. Chosen.

## Decision

`procs.chance_source`: with `applied_by`, a `chance_token` of `$<aura>h` reads the chance (kind `chance_pct`) from the
tooltip of the `applied_by` spell; `$<aura>s1` keeps its percent reading; any other token is refused. Nothing else
about `applied_by` changes (the aura is set, not learned).

## Consequences

- Only entries with `applied_by` and an `$<aura>h` token, refused before, take the new path: every finished class
  regenerates byte-identical.
- Guardian procs entry 653281 (taken_hit block strikes 5500 ms apart, beyond the 5000 ms cooldown) proves claim 155.
- Tests: `test_procs.AppliedChanceTokenTests`.

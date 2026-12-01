# 0034. Greater Man'ari Intuition stays out of `spell_group` 2110004

- Status: accepted
- Date: 2026-11-30
- Supersedes: the `(2110004, 523495)` part of decision 6 (`D-6`) in
  [0033](0033-extra-spells-owner-rulings-and-fixes.md)

## Context

ADR 0033 added `523495` (*Greater Man'ari Intuition*) to `spell_group` `2110004` (exclusive armor and all
attributes). `rev_20261009_50_coa_class_buff_categories.sql` had left it out, because Ascension live combat logs keep
it next to *Greater Beetle Pheromones* (`803657`) and *Greater Footpad's Adaptation* (`523513`), both members of
`2110004`.

The row did not serve the goal of `D-6`: non-stacking with *Mark of the Wild* comes from the direct membership in
`1089`, and `2110004` holds no *Mark of the Wild* rank.

It also depended on the order the migrations ran. `rev_20261122_01_coa_class_buff_cross_class_categories.sql`
rewrites `2110004` without `523495`, so a database that applied `rev_20261127_05` first lost the row while a fresh
database kept it. `tools/test_coa_class_buffs.py` reported this as a class buff migration that no longer sorted last.

## Evidence

Ascension combat logs, private archive, all auras on one target per case. *Greater Man'ari Intuition* was applied 77
times and never removed, or was removed by, a `2110004` member in the same second.

| Order observed | Cases | Example |
|---|---|---|
| `523495` applied over `803657`, `803657` refreshed later | 45 | |
| `803657` applied over `523495`, `523495` refreshed later | 38 | 8/9: `16:23:17.231`, `16:27:44.150`, `16:28:08.153` |
| `523513` applied over `523495`, `523495` refreshed later | 16 | 8/9: `18:56:50.377`, `19:17:24.379`, `19:23:05.531` |

The same logs do show the group replacing its other members: `803657` and `523513` remove each other (several hundred
cases), and *Man'ari Intuition* `523482` removes `803657` (8/11 `18:05:36.867`). The other `2110004` members were not
observed next to `523495`.

## Decision

`rev_20261127_05_felsworn_extra_spells.sql` no longer inserts `(2110004, 523495)`. It keeps the matching `DELETE`, so
a database that already holds the row drops it when the updater reapplies the changed file.

## Consequences

- *Greater Man'ari Intuition* stacks with *Greater Beetle Pheromones* (`803657`) and *Greater Footpad's Adaptation*
  (`523513`), as in the live logs.
- `2110004` no longer makes it exclusive with its other members either. The logs show nothing about those pairs; that
  follows the choice `rev_20261009_50` had made, not an observation.
- It still does not stack with *Mark of the Wild* (`1089`), and keeps the same-caster exclusivity of `1154`.
- Every database converges on the same rows, whatever order it applied the two migrations in.

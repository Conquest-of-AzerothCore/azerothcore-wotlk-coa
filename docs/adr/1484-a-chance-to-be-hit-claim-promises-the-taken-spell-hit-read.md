# 1484. A "chance to be hit" claim promises the taken spell hit read

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: G-21 (rule 4, stat claims), ADR 0120 (closed evidence tables)

## Context

Charmed Plating 300974 (Venomancer, claim 25.0): "In addition, reduces your chance to be hit by spells by $s2%." Wave
c5-B8 measured the caster's `spell_hit_bonus_taken` (the attacker spell hit modifier the unit carries) at 0 before the
learn and -2 after it, in both runs, with the learned contrast that `CONTRAST_PROOF` asks for. The audit still counted
it as data: the promise words of `spell_hit_bonus_taken` in `coverage.STATE_PROMISES` were
`hit chance|chance (?:for allies )?to hit`, which do not match the passive voice "chance to be hit".

## Decision

`STATE_PROMISES['spell_hit_bonus_taken']` gains the alternative `chance to be hit`. Nothing else changes: the read
stays a readback that counts as behaviour only with the learned contrast.

## Consequences

- No generation changes. No finished class ledger has a clause with "chance to be hit" whose labels resolve to a
  `spell_hit_bonus_taken` entry (only Primalist and Cultist entries read the metric, for "chance for allies to hit"),
  so their coverage does not move.
- Tests: `test_coverage.py` (a "chance to be hit" claim is behaviour with the learned contrast, data without it).

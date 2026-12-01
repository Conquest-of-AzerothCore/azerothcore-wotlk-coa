# 1434. A taken spell hit read promises a reduced chance for spells to hit

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, under mentor batch M-r3 (tool task T1, claims 6 and 21); shared tool change under O-12
- Extends: [ADR 1290](1290-spell-hit-bonus-taken-proves-hit-chance-under-learned-contrast.md)

## Context

Dreadknight 300560 and 301352 (Reaper, claims 6 and 21): "and reduces the chance for spells to hit you by $s2%."
Effect[1] of both is aura 186 `SPELL_AURA_MOD_ATTACKER_SPELL_HIT_CHANCE` (EffectBasePoints[1] -3 and -5, DieSides 1),
the modifier the `spell_hit_bonus_taken` read returns (`Unit::GetTotalAuraModifierByMiscMask` in
`CoAGameplayTest.cpp`). A learned `metric_delta` contrast of that read is behaviour only when the clause carries the
metric's `STATE_PROMISES` words (ADR 1290): `hit chance|chance (?:for allies )?to hit`. "chance for spells to hit"
does not match, so the claims stay data conformant even with a real learned contrast (lot C progress, gap 6/21).

## Options

- Accept any `chance for <word> to hit`: would also take "chance for melee attacks to hit", which the spell-only read
  does not measure.
- Add only the spell wording: `chance (?:for (?:allies|spells) )?to hit`.

## Decision

`coverage.STATE_PROMISES['spell_hit_bonus_taken']` reads `hit chance|chance (?:for (?:allies|spells) )?to hit`. The
contrast rule is unchanged: only a conformant learned contrast proves the claim.

## Consequences

- Test: `ContrastProofTest.test_a_taken_hit_bonus_read_proves_a_reduced_chance_for_spells_to_hit_you`
  (test_coverage.py): the Dreadknight clause with a learned contrast is behaviour, with a condition contrast data, and
  a melee wording stays data.
- No finished-class clause or fixture uses the wording (only `classes/reaper_clauses.json` does); generation is
  untouched, so the finished-class snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/clause-ledger.md`.

# 1429. A bare unit speed promises the run speed rate

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 7 (lot B claim 308 observation); shared tool change under O-12
- Extends: ADR 1434 (a wording added to a `STATE_PROMISES` row)

## Context

Deathstalker 804054 (claim 308): "Mark an enemy target and increase your speed by $807775s1% while within $807776a2 yds
of them". 807775 Effect[0] is aura 31 `SPELL_AURA_MOD_INCREASE_SPEED` (server DBC), the movement speed the
`run_speed_rate` read returns. Lot B proved the three range arms in prove-32, but the fragment evidence stayed data:
`coverage.STATE_PROMISES['run_speed_rate']` is `movement speed|run speed|slow\w*` and the clause says "your speed".
"Increases your speed while in Ghost Form by $s1%." (807084, aura 107 on the Ghost Form speed) has the same wording.

## Options

- Accept any "speed": would take "attack speed", "casting speed", "the speed of your Scythes".
- Accept a bare speed raised or lowered on a unit: `(?:increas\w*|reduc\w*) (?:your|their|its) speed`.

## Decision

`run_speed_rate` reads `movement speed|run speed|slow\w*|(?:increas\w*|reduc\w*) (?:your|their|its) speed`. The
contrast rule is unchanged; only the wording row grows. `owned_creature_run_speed_rate` is left as it was.

## Consequences

- Test: `test_coverage.py`
  `test_a_bare_speed_raised_or_lowered_on_a_unit_promises_the_run_speed_rate` (both Reaper wordings behaviour; attack
  speed, casting speed and "the speed of your Scythes" data).
- Only `classes/reaper_clauses.json` holds the wording (scan of `classes/` and `fixtures/`); generation is untouched,
  so the finished-class snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/clause-ledger.md`.

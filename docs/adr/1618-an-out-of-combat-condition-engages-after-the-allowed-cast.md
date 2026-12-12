# ADR 1618 — An out-of-combat condition engages after the allowed cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor rulings M-2-8 and M-4-10 (lane T item T-4); shared tool change under O-12
- **Extends:** ADR 1321 (`cast_condition` `out_of_combat`)

## Context

- `cast_condition` `out_of_combat` casts the spell out of combat, reads `cast_failure` 500 ms later, waits the global
  cooldown and attacks the dummy. With a long cast the attack comes while the caster is still casting.
- Homebound Runestone 560316 (claim 106, "Not usable in combat.") has a 5000 ms cast. Lot S p08: the attack came
  2100 ms into the cast, `combat` read 0, the blocked arm was void and the second attempt read 105, not 1.

## Considered options

1. Cancel the allowed cast before engaging: the allowed arm would no longer show the cast completes.
2. Wait past the end of the allowed cast before the attack. Chosen.

## Decision

- A `cast_condition` entry with condition `out_of_combat` takes `engage_after_cast: true`. The wait between the
  allowed read and the attack becomes the larger of its current value and the cast time plus 500 ms
  (`CAST_MARGIN_MS`); the contract states it.
- The key is refused unless `true` or `false`, on another condition, and on a spell without a cast time. Readings,
  expectations and the other steps are unchanged.

## Consequences

- Homebound Runestone 560316 (claim 106) is judged: p10 allowed 0 and blocked 1 (SPELL_FAILED_AFFECTING_COMBAT)
  with combat 0 then 1, in both runs.
- Entries without the key generate unchanged; finished classes regenerate byte-identical (`snapshots.py check`).
- Tests: `test_cast_condition_engage_after_cast.py` (the longer wait before the attack, the other steps and the
  expectations unchanged, the refusals).

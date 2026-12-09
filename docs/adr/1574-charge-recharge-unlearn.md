# ADR 1574 — `charge_recharge` can unlearn spells that change the cast timing

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-5-3 and designs-m5 (lane T3 item T3-a); shared tool change under O-12
- **Extends:** the `charge_recharge` kind (ADR 0733, 1399, 1481)

## Context

- Tinker claims 73 and 74, Makeshift Dynamite 572888: "2 Charges, 8 sec recharge" (SpellChargesCategory 323:
  MaxCharges 2, RecoveryTime 8000 ms; CastingTimeIndex 5, 2000 ms).
- The reference caster knows Auto Shot 75, which grants Ascension classes +33% ranged attack speed while it is known
  (`AscensionAutoShotHaste.cpp`). The ranged-slot cast of Makeshift Dynamite is shortened by it, so the charge is spent
  before the DBC cast end and `charge_at_cast_end` brackets the recharge late: lots N and N3 read the charge back
  between 8400 and 9600 ms after the first cast started, against a 9600 ms lower bound.
- A 10% tolerance would absorb the shift but breaks the owner's 5% rule.

## Considered options

1. An `effective_cast_ms` field: the expectation would carry a hasted cast time computed outside the run.
2. A larger tolerance: refused by the 5% rule.
3. An `unlearn` list that removes the passive for the whole scenario, so the DBC cast time holds. Chosen: the same
   step `taken_hit` arms and the `hit_ratio` learn arms already use, and `SyncAutoShotHaste` runs on the forget hook.

## Decision

- `unlearn` holds distinct spell ids, none of them `spell` or one of its `setup_casts`. Each is unlearned right after
  `spell` is learned, before any read; the contract names them. Model and judge are unchanged.

## Consequences

- Claims 73 and 74 get a `charge_recharge` entry with `unlearn: [75]` and `charge_at_cast_end`.
- Entries without the field generate unchanged; finished classes regenerate byte-identical.
- Tests: `test_behaviours.py` `test_a_charge_unlearn_forgets_the_spells_right_after_the_learn_and_keeps_the_timing`,
  `test_a_charge_unlearn_holds_distinct_ids_other_than_the_charged_spell`.

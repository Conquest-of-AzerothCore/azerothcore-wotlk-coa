# 1499. An outgoing avoidance elimination can judge selected outcomes in a form

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 1312 (outgoing avoidance elimination), guide 9.7

## Context

Reinforced Shell 705966: "while Spider or Beetle form is active your attacks are unable to be parried or dodged".
AscensionVenomancerContracts.cpp:498-503 zeroes the dodge and parry chances of the melee roll when the attacker holds
705966 and Spider Form 800841 or Beetle Form 803183; misses are untouched. `outgoing_avoidance_elimination` judges all
three outcomes together (it alerts on a treatment miss) and has no form (waves B2, C-state).

## Decision

Opt-in fields:

- `outcomes`: the outcomes judged (control at least 1 of each, treatment 0 of each), the others counted and allowed;
  the sizing uses their count;
- `form_spell`: cast for real before both arms and read on the caster at the start and end of each arm.

## Consequences

- An entry without them generates byte-identically; finished classes do not move.
- Venomancer `shell_parry` and `shell_dodge` (one outcome each, so each ledger part carries its own label).
- Tests: `kinds/test_outgoing_avoidance_elimination.py`.

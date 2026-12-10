# 1476. "Forcing players to move" promises the forced-forward read

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Venomancer (class 29) tool wave C-state, under the dispatch's shared tool rule (finished classes
  regenerate byte-identical, no key that closes, skips or silences a check)

## Context

Lure 807759: "Lure an enemy, attracting their attention for $d and forcing players to move." Its Effect[1] is aura 241
`SPELL_AURA_FORCE_MOVE_FORWARD`, whose handler sets `UNIT_FLAG2_FORCE_MOVEMENT` on the target
(`AuraEffect::HandleForceMoveForward`, SpellAuraEffects.cpp:3738-3753), the flag the `forced_forward` state read
returns (CoAGameplayTest.cpp:4143). The read is already a state metric, promised by roll-forward and forced-forward
wording (Primalist Boulder Dash 500692). The Lure sentence names the forced movement without the word "forward", so a
passing read of the enemy player would count as data only.

## Options

- Rewrite the ledger claim: the ledger rule forbids changing claim text except to quote the tooltip.
- Add the wording `forc(?:e[ds]?|ing)\s+players\s+to\s+move` to the `forced_forward` promise.

## Decision

`coverage.STATE_PROMISES['forced_forward']` also accepts "forcing players to move" (and its forms). No other
promise, metric or check changes. Among the clause ledgers, only Venomancer's holds that wording.

## Consequences

- Test: `test_forced_forward_is_a_state_read_promised_by_roll_or_forced_forward_text` (test_coverage.py) gains the
  Lure sentence as a positive case; its negative cases are unchanged.
- Finished classes' scenarios and coverage are unchanged.
- Venomancer: `807759 behaviour_metric_delta forced_move` (an enemy player under a real Lure cast).

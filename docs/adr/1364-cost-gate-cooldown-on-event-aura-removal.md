# 1364. cost_gate cancels a COOLDOWN_ON_EVENT spell's own aura after its priming cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-21 point 6; follows the stock cooldown read (`values.cooldown_starts_on_aura_removal`,
  `COOLDOWN_ON_EVENT_RULE`)

## Context

Excessive But Necessary 804939 "Reduces the cooldown of Elude and Knockout by 4 sec." (Ranger claim 374). Elude
801345 carries `SPELL_ATTR0_COOLDOWN_ON_EVENT` with a self aura, so its cooldown starts only when that aura ends. A
cost_gate cooldown entry cast Elude and attempted it again after the stated wait with the first aura still up: the
attempt read 67 (`SPELL_FAILED_NOT_READY`) in every arm (Ranger lot-a report, `entries-hold/elude.json`). The stock
spell scenarios already cancel such an aura before reading the cooldown.

## Decision

- In a `resource: "cooldown"` cost_gate, when `cooldown_starts_on_aura_removal` holds for `gated_spell` (the DBC
  attribute and a self-targeted aura effect), a `cancel_aura` of `gated_spell` follows each priming cast, so the
  cooldown runs from there and the arm's wait measures it. The judged attempt is not cancelled.
- The contract states it. No new field: the DBC row decides, as for the stock read.

## Consequences

- No other cost_gate entry changes: the finished classes regenerate byte-identical (`snapshots.py check` 13, 14,
  15, 19, 23, 25, 27) and Ranger's committed Knockout entry of 804939 is byte-identical to the base.
- The held Elude entry generates with the cancel in its without, with and beyond arms.
- Tests: `test_cost_gate_aura_removal.py` (the cancel right after each priming cast and not after the attempts, the
  contract sentence, no cancel for a spell without the attribute, the stated arms read ok and a with arm still
  reading 67 alerts).

# ADR 1578 — `metric_delta` `enemy_regeneration_off`: the enemy player stops regenerating

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** designs-m5 (lane T3 item T3-f, claim 156: a target mana read for the 653244 drain); shared tool
  change under O-12
- **Extends:** the `metric_delta` kind (option registry, ADR 0880)

## Context

- The Innate Brilliance drain (653244) needs a target with mana: the training dummy has none, so the enemy player
  carries it. Its mana regenerates between the drain and the reading (the first probe read 183, the second 187 with
  regeneration off), so the read was not exact.
- The harness already honours `allow_regeneration: false` on any scenario player; `metric_delta`
  `disable_regeneration` sets it on the caster only.

## Considered options

1. Extend `disable_regeneration` to the enemy player: it would change the scenarios of finished-class entries that
   set both.
2. Read the drain from a combat log event: no harness event records power drain amounts (C++ change, G-39).
3. A separate option that sets `allow_regeneration: false` on the enemy player. Chosen.

## Decision

- `enemy_regeneration_off: true` needs `enemy_player_race`; it sets the enemy player's `allow_regeneration` false
  and adds a contract sentence.

## Consequences

- Power and health reads on the enemy player after a drain or hit are exact. Claim 156 itself stays open (the drain
  read 187 against 148 from the tooltip reading; see the lane T3 gaps).
- Entries without the option generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_enemy_regeneration_off.py`.

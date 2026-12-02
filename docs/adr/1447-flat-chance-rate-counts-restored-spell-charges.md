# ADR 1447 — Flat chance rate counts restored spell charges

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Star-Guided Arrows 524642 (Starcaller): "Damage dealt by Scattered Stars now has a $h% chance to refresh a charge of
  Trueshot." The server calls `Player::RestoreSpellCharge` (`AscensionStarcallerEvents.cpp:168-169`), which sends
  `SMSG_SET_SPELL_CHARGES`, not `SMSG_MODIFY_COOLDOWN`, so `spell_cooldown_modify_count` stays 0. The harness has no
  event count of charge restores; a packet counter would be harness C++ (G-39).
- The harness already reads `spell_charges` (available charges) and has a `restore_charges` action. Trueshot 520590
  has 2 charges and an 18000 ms recovery (`SpellCharges.dbc` category 66).
- `flat_chance_rate` already drives Scattered Star 804995 damage with a Starcall and Starfire Shot cycle (Unleashed
  Wisps 706230).

## Decision

- `flat_chance_rate` takes an opt-in `charge_slots` (`spell`, `spend`, `power`) with a `charges` layout step before
  the cycle's `start` read: restore the charges, spend `spend` of them with real casts. The event read is
  `spell_charges` of that spell, so a cycle's event count is the charges restored between its reads.
- The maximum and the recovery come from `SpellCharges.dbc`/`SpellChargesCategory.dbc`. Generation refuses a window
  from the spent charge to the end read that reaches the recovery, `spend` above the maximum or below the trials of a
  cycle. The judge makes a part `unmeasured` when a start read is off the maximum minus `spend` or a cycle has more
  trials than open slots (capping), and alerts when a cycle restores more charges than it had trials.

## Consequences

- No harness change. Entries without the field generate unchanged; the source stage regenerates the finished classes
  against their digests.
- Per-cycle reads cost steps: a Trueshot cycle (spend 2400 ms, Starcall 2300 ms, Starfire Shot 4500 ms) needs streams
  and parts to reach the flip-proof size of 25%.
- Tests: `kinds/test_flat_chance_rate.FlatChanceChargeSlotTests`.

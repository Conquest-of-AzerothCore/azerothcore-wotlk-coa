# 1699. Cooldown reset rate counts several clear-cooldown packets per reset

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 fix lane LH (I-10 finding 1, item F35)
- Builds on: ADR 0603, ADR 1192, ADR 1695

## Context

Orderly Protector 806162: "Each stack gives you a $704482s2% chance when you cast Fabric of Time to reset its own
cooldown." Its reset spell 712444 is `SPELL_EFFECT_ASCENSION_RESET_COOLDOWN` of 806299 with MiscValueB 1 (also clear
the category). `ResetAscensionCooldown` (`SpellEffects.cpp`) calls `Player::RemoveSpellCooldown(806299, true)` (one
`SMSG_CLEAR_COOLDOWN`) and then `Player::RemoveCategoryCooldown(19)`, which sends one more for every spell of
category 19, 806299 included. `cooldown_reset_rate` counts one reset per packet of `reset_spell`, so the I-10 pair
read 0.4016 and 0.3962 against 0.20; every one of the 24 parts held an even packet count beyond the fixture resets
(probability 2^-24 with one packet per reset).

## Options

- Count the packets of another category-19 spell (one per reset). Rejected: it learns a second Fabric of Time record
  and measures a side effect of the category clear instead of the named spell.
- Send one packet per reset in the engine. Rejected: a shared engine file (`ResetAscensionCooldown` also serves
  Guardian's Pulverize Reset 802895, given MiscValueB 1 in `SpellInfoCorrections.cpp`) for a duplicate packet with
  no gameplay effect.
- An opt-in entry key with the packets one reset sends. Chosen.

## Decision

An opt-in `cooldown_reset_rate` key `clear_packets_per_reset` (an integer of at least 2). In every case the packets
beyond the fixture resets (treatment, and control for a two-rate entry) must be a multiple of it, else the verdict
alerts; the judge divides the pooled packets by it. The contract and the model state it. Without the key the
scenario, the contract, the model and the judge are unchanged, so every finished class regenerates byte-identically.

## Consequences

- `806162 fabric_reset_rate` sets `clear_packets_per_reset` 2 (class ADR 0035, Chronomancer).

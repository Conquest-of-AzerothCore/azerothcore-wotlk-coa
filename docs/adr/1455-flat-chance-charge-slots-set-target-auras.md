# ADR 1455 — Flat chance charge slots set fixture auras on the dummy

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Star-Guided Arrows 524642 (claim 70) gives Starfire Shot a chance to refresh a Trueshot 520590 charge. The
  `flat_chance_rate` `charge_slots` step (ADR 1447) spends a Trueshot charge at the dummy each cycle, but Trueshot is
  refused without a Scattered Star 804378 on its target (`SPELL_FAILED_TARGET_AURASTATE` 111, lot S prove p08).
- A layout holds one `setup` only, and that setup already puts the star the Starfire Shot needs. No cycle could
  both spend a charge and keep a star for the trigger.

## Decision

- `charge_slots` takes an optional `target_auras` (`[[aura, stacks], ...]`, positive whole numbers). Right before
  each spending cast, after its `set_power`, the caster sets them on the dummy with `caster` = the caster; the streams
  map them like every other step.
- This keeps the one-setup layout rule; a second setup token was not added.
- The contract states it. Labels, readings and the judge are unchanged.

## Consequences

- No harness change. Entries without the key generate unchanged; the source stage regenerates the finished classes
  against their digests.
- Tests: `kinds/test_flat_chance_rate.FlatChanceChargeSlotTests` (the star before each of the 350 spends, the plain
  steps otherwise equal, no star without the key, malformed values refused).

# ADR 1666 — Charge and dispel-count scenarios can start elsewhere and set auras before each cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-B item 5 (lot X gaps 1 and 2); shared tool change under O-12
- **Extends:** ADR 0733 (`dummy_distance`), ADR 1621 (`dispel_count` `target: "dummy"`)

## Context

- Stormbreaker 705669 ("3 Charges, 12 sec recharge", claims 189 and 190) is a charged hostile dispel. In the
  Northshire sanctuary the server refuses it with `SPELL_FAILED_NOTHING_TO_DISPEL` (86), and without a magic buff
  on the dummy a cast has nothing to remove. The `charge_recharge` kind had neither a `location` nor per-cast auras,
  so lot X proved the charges with `metric_delta` `spell_charges`, a read-back that audits as data.
- The `dispel_count` kind had no `location` either; lot X worked around it with `metric_delta` aura reads.

## Considered options

1. Keep the `metric_delta` read-back: the claims stay data.
2. Lift `location` (the `metric_delta_options/location.py` shape) into both kinds and `phase_auras` into
   `charge_recharge`. Chosen.

## Decision

- `charge_recharge` accepts `location` and `phase_auras` (`[spell, stacks, on, by]`, as in `metric_delta`); each
  phase aura is set right before every cast, the over-cast attempt included, and the contract names them.
- `dispel_count` accepts `location`.
- Both set `scenario['location']` and add the start position to the contract; the model and judge are unchanged.

## Consequences

- Opt-in: an entry without the keys generates the same scenario and verdict. Runemaster and Starcaller regenerate
  byte-identical.
- Test: `test_charge_recharge_location.py`. Doc: `docs/behaviour-scenarios.md` (charge-recharge and dispel-count
  sections).
- Stormbreaker `705669 behaviour_charge_recharge` (Elwynn, Arcane Intellect 1459 and Prayer of Fortitude 21562 on
  the dummy, spell penetration 823764 on the caster, recharge 15000 ms from SpellChargesCategory 40): ok in both runs.

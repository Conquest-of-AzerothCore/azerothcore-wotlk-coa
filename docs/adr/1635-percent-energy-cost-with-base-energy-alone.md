# ADR 1635 — Percentage Energy cost read with `base_energy` alone

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 1, lane T-2 item 3 (mentor batch M-2, gap G-1); shared tool change
  under O-12
- **Extends:** ADR 1318 (`base_mana_power_cost`), ADR 1632 (`base_energy` fill of hit scenarios)

## Context

- `values.base_energy_for_power_cost` returned None unless the class file also enabled `base_mana_power_cost`. The
  Barbarian states `base_energy` (power 3, value 100) and no `base_mana_power_cost`, so the `power_cost` reads of its
  percentage Energy costs ended `unreadable: ManaCostPercentage ... needs the base power of the caster`
  (520523, 520710, 520711 at 20%, 560543 at 50%).
- The server takes the percentage of `GetCreatePowers(POWER_ENERGY)` for an Energy cost (`SpellInfo::CalcPowerCost`,
  `SpellInfo.cpp:3214-3215`), which is the value `base_energy` records; the mana switch plays no part.

## Options

1. Gate the Energy percentage on the `base_energy` key alone.
2. Ask the Barbarian class file to enable `base_mana_power_cost`: it would also require a `base_mana` the class does
   not use.

## Decision

Option 1. Only `base_energy_for_power_cost` changes; `base_energy` keeps its validation (power 3, a positive integer
value).

## Consequences

- Class files with `base_energy`: Barbarian and Felsworn. Felsworn enables `base_mana_power_cost`, so its output cannot
  change. Measured with `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after:
  the 16 other class files are byte-identical; the Barbarian value scenarios of 520523, 520710, 520711 and 560543 now
  read `power_cost` 20, 20, 20 and 50 (`ManaCost 0 + N% of base_energy 100`) with an Energy fill before the read.
- Unit test: `test_values.py` (`test_base_energy_alone_gates_a_percentage_energy_cost`).

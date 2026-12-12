# ADR 1470 — Phase aura amounts can hold in auto-attack phases

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Starcaller tool lane T9 (T9-1); shared tool change under O-12
- **Amends:** ADR 0585 (phase aura amounts)

## Context

- `phase_aura_amounts` (ADR 0585) adds its `set_aura` amount steps through `phase_steps`, which only the
  `metric_delta` `cast_steps` call. An `attack_swings` flow builds its phases with `attack_phase`, which sets the phase
  auras and calls `option_attack_phase_steps`, so the aura is set without its amount.
- Starcaller entries set Thundering Strikes 16255 at -100% (a crit suppressor) and read `spell_damage_max` with
  `critical: false` after auto-attack swings. Without the amount a hit can crit, is filtered out, and the reading
  falls to 0: lot W `680215 charge_stacks_0` read 0 in pairs p10pre and p10pre2 (lane F note
  `phase-aura-amounts-skip-swing-flows`).
- One finished class carries the same pattern: Cultist 92131 `damage_melee` (`attack_swings` 4, 16255 at -100%, a
  ratio of non-critical totals). Applying the amounts to every swing flow would change its counted scenario.

## Options

1. Call the amounts in every `attack_swings` flow: changes Cultist 92131's scenario.
2. Refuse `phase_aura_amounts` with `attack_swings`: breaks the generation of Cultist 92131 and eight Starcaller
   entries.
3. An opt-in option that carries the amounts into the auto-attack phases.

## Decision

- Option 3: the `metric_delta` option `swing_phase_aura_amounts` (`true` or absent), at the named point
  `attack_phase_steps`, adds the `phase_aura_amounts` steps right after the phase aura steps of each auto-attack
  phase, before the settle wait and the first swing, and names them in the contract.
- It needs `attack_swings` and `phase_aura_amounts`, and every amount must name a phase aura (an auto-attack phase sets
  no after aura); anything else is refused.
- Set on the eight Starcaller swing entries that declare 16255 at -100% and read a non-critical maximum: 803888
  `strike_damage`, `strike_damage_ap`, `strike_damage_sp`, 572416 and 704389 `strike_effectiveness`, 680215
  `charge_stacks_0`, `charge_stacks_0_sp`, `charge_stacks_10_sp`.

## Consequences

- Those eight Starcaller scenarios change and need a new prove before they count again.
- Cultist 92131 keeps its scenario; its suppressor stays out of force in the swing phases (an observation, not changed
  here). Finished classes regenerate byte-identical (source stage snapshots).
- Tests: `metric_delta_options/test_swing_phase_aura_amounts.py` (steps in both phases before the attack, unchanged
  without the option, refusals, a plain hit passes and a filtered critical hit's 0 alerts).

# 1422. A taken-hit keep rate strikes untriggered on a fresh aura

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 6 (claim 192, lot C tool gap
  `.agents/plans/reaper-conformance/flow/lot-c/tool-gaps/705406-taken-hit-strike-triggered.md`); shared tool change
  under O-12
- Amends: ADR 1418 (`aura_keep_rate` `taken_hit_consumer`)

## Context

Lot C prove-48 (Harnessed Life 705406, striker 36, strike 32247, 1000 ms) alerted in both runs: every strike landed,
yet the control kept 288/300 and the treatment 282/300, the aura absent only at trials 20, 40, 60, 80 and 100.
Two causes. The harness casts a creature `cast` step with `triggered` defaulting to true (TRIGGERED_FULL_MASK,
CoAGameplayTest.cpp:8567-8568), which holds TRIGGERED_DISALLOW_PROC_EVENTS; Aura::GetProcEffectMask refuses a proc
from a triggered spell without SPELL_ATTR3_CAN_PROC_FROM_PROCS or PROC_ATTR_TRIGGERED_CAN_PROC
(SpellAuras.cpp:2250-2256), and `spell_proc` 500481 has AttributesMask 0, so Tormented Souls never consumed. The
refill `set_aura` keeps a running aura and only sets its stacks (CoAGameplayTest.cpp:9517-9526), so the 20000 ms
aura expired every 20th trial.

## Options

- A new harness C++ action: not needed, the creature `cast` step already reads `triggered`, and `set_aura` with
  `stacks: 0` removes the aura (CoAGameplayTest.cpp:9513-9514).
- Python only: an opt-in untriggered strike, and a refill that removes the aura before setting it.

## Decision

`taken_hit_consumer` takes the optional `striker_untriggered` (boolean, the name of the `taken_hit` kind's precedent
field): true casts every strike with `"triggered": false`; the model and contract name it. Every taken-hit refill is
now `set_aura` stacks 0 then `set_aura` at `aura_stacks`, so each trial starts the aura's full duration; the contract
says so. The cast-consumer path is unchanged.

## Consequences

- Tests (`kinds/test_aura_keep_rate.py`): the removal before every refill, no `triggered` key without the option,
  `triggered: false` on every strike with it, false equal to absent, non-boolean values refused.
- Only taken-hit entries move; no finished class uses `taken_hit_consumer`, so finished-class digests do not move.
- An untriggered creature cast checks range, line of sight, cost and cooldowns: strike 32247 has cast time index 1,
  no RecoveryTime/CategoryRecoveryTime/StartRecoveryTime and no mana cost (server DBC); a refused strike fails the step
  (`Creature cast failed`), not the verdict.
- Removing Tormented Souls runs its AfterEffectRemove (ends the Soulfused Constitution ward only,
  AscensionReaperTormentedSouls.cpp:109-112, 121); no heal or consume.
- Not runtime-confirmed: whether the untriggered 32247 now procs 500481 is for lot C's rerun (G-20 step 1).

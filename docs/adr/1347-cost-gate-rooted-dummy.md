# 1347. A cost_gate entry can root its dummy against a knockback

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger lot B gap S; precedent `aggro_redirect` `rooted`

## Context

Snapseed 804027 triggers knockback 807167 (Effect[2]). In a cost_gate, the cast before the beyond attempt knocks the
dummy out of range, so the attempt reads `SPELL_FAILED_OUT_OF_RANGE` (97) instead of `SPELL_FAILED_NOT_READY` (67),
which blocks the Snapseed arm of claims 35 (504008) and 68 (520834). A closer dummy (8 yd) did not help (prove-02).

## Options

- A caster relocation before the attempt (`relocate_before_attempt`): rejected, the knockback distance depends on
  the dummy's state and facing; the gate's subject is the cooldown, not the distance.
- A knockback-immune creature entry: no immune entry is known for the fixture; adding one is data, not tool.
- Root the dummy: `Spell::EffectKnockBack` returns on `UNIT_STATE_ROOT`. Chosen.

## Decision

- cost_gate option `"rooted_dummy": true` (boolean, dummy target only, else `ValueError`).
- One `set_aura` of Self Root Forever 42716 on the dummy, with the dummy as caster, after the learns and before
  the first arm (the step `aggro_redirect` uses); the contract states it.

## Consequences

- Run 20261127-164340 (temporary entries): 504008 and 520834 Snapseed without/with/beyond read 67/0/67, ok.
- Existing entries unchanged; the seven finished classes regenerate byte-identical.
- Tests: `test_behaviours.CostGateRootedDummyTests`.
- No new check or metric: no evidence row. Mutant: the unrooted beyond attempt of Ranger lot B prove-02
  (`ranger-lot-b/.agents/plans/ranger-conformance/c1/lot-b/prove-02`) read `SPELL_FAILED_OUT_OF_RANGE` 97 for the
  Snapseed arms; the gate's own arms still flip on a wrong cut.

# 1547. A hit ratio arm can set its own cast power

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Calculated Strike 705341: "Your Reprisal, Broad Sweep, and Spear Throw now deal an additional 2% Weapon Damage for each
Energy point you have upon casting it." The handler reads the caster's Energy in `BeforeCast`
(`AscensionGuardianAbilities.cpp`, before `Spell::TakePower`) and casts 705342 (`SPELL_EFFECT_WEAPON_PERCENT_DAMAGE`)
with 2 x Energy percent. A `hit_ratio` entry sets one `cast_power` for both arms, so no tool varied the Energy between
the arms (Guardian lot G3, gap G3-2), and the unlearned arm has no 705342 hit to compare.

## Options

- Two entries joined by `mean_ratio`: each entry's own control arm would hold no 705342 hit.
- A per-arm `cast_power` in `hit_ratio`: both arms learn 705341 and differ only by the Energy. Chosen.

## Decision

- A `hit_ratio` arm accepts `cast_power` (a whole number from 0). It replaces the entry `cast_power` for that arm's
  observed casts (and second casts), in the observed cast's power type. Both arms must set it; it is refused beside the
  entry `cast_power` and with swings. The contract states both values.

## Consequences

- Without the arm key the steps, contract and model are unchanged, so every finished class regenerates byte-identical.
- Guardian 705341 with 805150 (Energy cost 50; Reprisal 800316 costs no Energy, so its power type is not Energy and
  the first try, p09, was refused by the power fixture): non-critical 705342 per-hit mean 163.96 / 82.32 (ratio 1.992)
  and 164.00 / 82.29 (1.993) at 100 over 50 Energy, ok in a counted pair against 2; the mutant expecting 1.5 alerts in
  both runs.
- Test: `test_hit_ratio_arm_cast_power.py`.

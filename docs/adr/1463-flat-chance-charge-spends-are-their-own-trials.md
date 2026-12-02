# ADR 1463 — Flat chance charge spends are their own trials

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Star-Guided Arrows 524642 (Starcaller, claim 70): Scattered Star hits have a 25% chance to refresh a charge of
  Trueshot 520590. The `flat_chance_rate` entry (ADR 1447, with `charge_slots.target_auras`, ADR 1455) restores the
  charges, spends one Trueshot at a dummy carrying a star, reads the charges, then puts a star back with Starcall and
  casts Starfire Shot, whose star hit is the trial.
- The spending Trueshot deals its own star hit 804995. That hit is a trial of the same chance and may refresh the spent
  charge before the `start` read, which then reads 2 charges instead of 1. Both lot S runs were `unmeasured` for that
  reason (Starcaller tool gap 6). The unlearned arm never shows it.

## Options

- A: keep the trigger and add the spends' hits to the trials, expecting `maximum - spend + events of those trials`
  at the start read. The trigger's trial then meets a full bar whenever the spend's hit refilled it (capping).
- B: a spend that deals no star hit. Trueshot is refused without a star on its target.
- C: make the spends the trials: restore before the `start` read, spend inside the window, no trigger.

## Decision

- Option C, opt-in through `charge_slots.own_trials: true`: the layout has no `trigger` and its `charges` step follows
  the `start` read; each cycle's `restore_charges` is emitted right before the `start` read, so the window opens at the
  maximum and holds the `spend` casts. The restored charges are `end - start + spend`; a start read other than the
  maximum is `unmeasured`; the capping and leak checks are unchanged. `trigger_spell` names the charge spell, which is
  learned and not cast.
- Each spend opens the slot its own hit may refill, so every trial meets an open slot whatever the order of the hits.

## Consequences

- Entries without the key keep their scenarios, models and verdict texts (no finished class uses `charge_slots`).
- The charge spell's own hit must be the only trial a spend causes; `trials_per_cycle` above `spend` is refused, and a
  cycle with more trials than spends stays `unmeasured` (capping risk).
- Tests: `kinds/test_flat_chance_rate.FlatChanceOwnTrialsTests`: the restore before the start read and both spends in
  the window, seeded counts summing to 150 restores over 600 trials, a restore without a trial alerting, a start below
  the maximum `unmeasured`, and the refused layouts and key.

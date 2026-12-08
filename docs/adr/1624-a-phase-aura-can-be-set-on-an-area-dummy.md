# ADR 1624 — A phase aura can be set on an area dummy

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor ruling M-7-3 (lane T item T-14a); shared tool change under O-12
- **Extends:** ADR 0170 (`metric_delta` `phase_auras` and `after_auras`), ADR 0995 (`area_dummies`)

## Context

- Surging Slash 803736 (Runemaster claim 199, "Damage dealt by this ability will not chain to crowd controlled
  enemies.") carries SPELL_ATTR6_DO_NOT_CHAIN_TO_CROWD_CONTROLLED_TARGETS. `SpellInfo::CheckTarget` refuses an
  implicit target with UNIT_STATE_CONTROLLED. The behaviour needs a controlled enemy beside the struck one.
- `area_dummies` adds the extra enemies `area1`, `area2`, ... But `phase_auras` and `after_auras` accept only the
  caster, the dummy and the striker (`PHASE_AURA_UNITS`), so no aura could be set on an area dummy (lot R gap 7).
- The harness `set_aura` step already takes any scenario unit as its `target`.

## Decision

- `phase_auras` and `after_auras` of a `metric_delta` entry may name `area1` ... `area<n>` as `on` or `by`, where
  `n` is the number of area dummies the entry's `area_dummies` creates. The step is the existing `set_aura` with
  that unit as its `target` (or `caster`).
- An area unit is refused when the entry has no `area_dummies` or fewer area dummies than its index.
- `before_auras` and the other kinds keep the caster, dummy and striker units.

## Consequences

- Claim 199 is judged by `705579 behaviour_metric_delta stunned_area`. 705579 and 803736 are known throughout.
  Each phase casts three Runeblades 573447 at the dummy, then 803736 at the dummy, with `area1` 1 yd behind it.
  The treatment phase first sets Stun 2880 on `area1`. In prove p15, the cumulative `spell_damage_count` of 803736
  on `area1` read 1 after the control phase and stayed 1 after the treatment phase, in both runs.
- Entries without an area unit generate unchanged. Finished classes regenerate byte-identical
  (`snapshots.py check`).
- Tests: `test_phase_aura_area_dummy.py` (loaded by `test_behaviours.py`) covers the after-phase and both-phase
  steps on `area1`, and refuses an area unit without `area_dummies` or beyond their number.

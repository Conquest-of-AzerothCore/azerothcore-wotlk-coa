# 1546. A threat contrast can learn a passive over the same hit

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Footman's Calling 92105: "In addition, your threat generated from Physical Damage dealt is increased significantly
while Tower Formation or Line Formation is active." The text gives no figure, so the claim is judged as a direction
(Guardian mentor M-1-D, M-5-3 T4-5). With a formation active, 92105 makes the server cast 807728
(`AscensionClassMechanics.cpp`, the formation and 92105 aura-apply hooks; the 92105 aura-remove hook removes it).
`threat_above_control` (ADR 1280) compares two different spells and refuses a control equal to the hit spell, so it
cannot contrast the same Physical hit with and without the passive.

## Options

- A new kind: duplicates the dummy line, the samples and the strict-above judge.
- A `threat_above_control` option `learned_contrast` that keeps the hit spell in both arms and switches the passive
  between them. Chosen.

## Decision

- `learned_contrast` (non-empty list of distinct spell ids): the treatment arm learns them before each of its casts,
  the control arm unlearns them; both arms cast `hit_spell` (a different `control_spell` is refused). The model's
  contrast is `learned`.
- `contrast_aura`: the caster's aura read before each cast, present in every treatment sample and absent in every
  control sample, or the verdict alerts. `opening_auras`: `[[spell, stacks], ...]` set on the caster after the base
  steps. Both need `learned_contrast`.

## Consequences

- Without the key the scenario, contract and model are unchanged (the learn steps of two distinct spells are written
  in the same order), so every finished class regenerates byte-identical.
- Guardian 92105 under Tower Formation 800317 with Pulverize 573292 (`settle_ms` 1100 for its 1500 ms global
  cooldown): threat per health lost 9.22 with 92105 learned (807728 present) against 1.12 without it (807728 absent) in
  every sample, ok in a counted pair; the mutant whose arms only switch an unrelated passive (802299) reads 1.12 in both
  arms and alerts in both runs. The figures are observations, not expectations.
- Test: `kinds/test_threat_above_control.py`
  (`test_a_learned_contrast_casts_the_same_spell_and_learns_or_unlearns_before_each_arm`,
  `test_without_a_learned_contrast_the_scenario_is_unchanged_and_bad_options_are_refused`).

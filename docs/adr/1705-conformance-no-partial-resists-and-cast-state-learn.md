# 1705. Honour no-partial-resists in the conformance mitigation model and add opt-in learn to cast_state

- Status: accepted
- Date: 2026-12-10
- Decided by: post-rerun conformance P2 fix pass (`full-20261210`)
- Related: ADR 1704 (engine honours `SPELL_ATTR5_NO_PARTIAL_RESISTS`)

## Context

Two conformance tool gaps surfaced during the 21-class rerun (`full-20261210`):

1. After ADR 1704 (`#15366`), `Unit::CalcAbsorbResist` skips the partial-resist roll for spells carrying
   `SPELL_ATTR5_NO_PARTIAL_RESISTS` (`AttributesEx5 & 0x00800000`). The conformance mitigation model (`mitigation.py`,
   `hits.py`, and `triggers.py`) did not inspect `AttributesEx5` for magic spells, so Dawn Blade `574343` (`hit_mean`
   measured `253.85`, matching tooltip `253.14`) alerted against a partially resisted expectation (`222.55`).
2. After `#15358` began sending `SMSG_CAST_FAILED` for unlearned casts instead of silently dropping them,
   Mycelial Ring `681056` (`cast_state` entry in `venomancer.json`) failed with `SPELL_FAILED_NOT_KNOWN (63)` because
   `AscensionVenomancer` removes `681056` whenever the parent talent `805238` is absent, and `CastStateSpec` had no way
   to learn a precondition talent before casting `spec.spell`.

## Decision

1. `ArmorFacts` in `apps/coa-gameplay-test/conformance/mitigation.py` gains `attributes_ex5: int = 0` and
   `SPELL_ATTR5_NO_PARTIAL_RESISTS = 0x00800000`. On magic schools (after the physical/armor branch), `expected_mitigation`
   returns `MitigationModel(mean=1.0, variance=0.0, resist_shares=(1.0,) + (0.0,) * 10)` when `spell.attributes_ex5`
   carries `SPELL_ATTR5_NO_PARTIAL_RESISTS`.
   - `hits.py` (`spell_mitigation` and the mixed-school branch of `script_normalized_value_model`) passes
     `ArmorFacts(attributes_ex5=int(records.field('Spell', ..., 'AttributesEx5') or 0))` for magic spells without calling
     `custom_attributes()`.
   - `triggers.py` (`magnitude_resisted_school`) returns `0` when `observe_spell` carries
     `SPELL_ATTR5_NO_PARTIAL_RESISTS`.
2. `CastStateSpec` in `apps/coa-gameplay-test/conformance/behaviours.py` gains an optional opt-in
   `learn: tuple[int, ...] = ()` (validated in `cast_state_spec` as a non-empty list of distinct positive spell IDs).
   Both `cast_state_scenario` and `cast_state_kept_scenario` prepend those `learn` steps before learning `spec.spell` and
   append a precondition note to the contract only when `spec.learn` is non-empty.

## Consequences

- Witch Hunter (`15`) Dawn Blade `574343` (`hit_mean`) models `mean = 1.0, variance = 0.0` (unresisted) automatically
  from `Spell.dbc` `AttributesEx5`. All other `0x00800000` hit checks in finished classes (Chronomancer `582760`,
  `802597`, `567544`, `572835`, `561064`, and Witch Hunter Desecrate `681211`) were already marked `unresisted` and stay
  unchanged.
- Venomancer (`29`) `681056` (`cast_state`) learns parent talent `805238` before casting `681056`.
- Existing `cast_state` entries without `learn` and all 12 untouched finished classes produce byte-identical scenarios and
  manifests against `origin/main`.

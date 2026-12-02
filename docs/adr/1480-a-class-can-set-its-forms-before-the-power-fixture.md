# 1480. A class can set its forms before the power fixture

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01

## Context

A spell whose `CasterAuraSpell` is a form gets its form as a precondition fixture: `values.required_aura_steps`,
`cast_aura_steps` and `cost_gate_aura_steps` append a caster `set_aura` after the power step (metric_delta: set_power,
reset_cooldown, then set_aura; cost_gate: power, then the aura steps). About 84 calls in 29 generator files build
these steps, so a per-kind change does not scale.

On the server the `set_aura` step reapplies the aura (`SetStackAmount`, `CoAGameplayTest.cpp`), and a shapeshift
handler clamps Rage to its retained value (`SpellAuraEffects.cpp`), 0 here. The Venomancer's Beetle, Spider and Weaver
forms (aura 36 SHAPESHIFT, forms 53, 52, 54) therefore start every Rage spell at 0 Rage: cycle 1 and c5-B8/B9 read
`SPELL_FAILED_NO_POWER` (85). Authors worked around it with a real setup form cast and
`refill_power_after_setup_casts`; `hit_ratio` and `taken_hit` cannot refill.

## Options

- Change every generator to emit the aura before the power. Rejected: 29 files, and every finished class's scenario
  bytes move.
- Hoist for every class. Rejected: moves finished classes (mentor decision D-13 requires byte-identical regeneration).
- An opt-in class-file key read once where every scenario is written. Chosen.

## Decision

- A class file may hold `form_before_power`: a non-empty list of distinct positive spell ids (the forms).
  `class_file_among` refuses another value (`profile.check_form_before_power`).
- `ManifestWriter.add` passes each scenario through `profile.hoisted_forms` after `pinned_fixture_armor`. A fixture run
  is a maximal sequence of caster steps whose actions are only `set_power`, `reset_cooldown`, `add_item` and
  `set_aura`. Inside a run, every caster `set_aura` without a `target` whose spell is listed and that stands after the
  run's first `set_power` moves to just before that `set_power`, in its order. Any other step (cast, wait, assert,
  learn, strike, another actor's step) ends the run, so no step crosses a cast or a read.
- Without the key, or when nothing moves, the scenario object is returned untouched.
- The Venomancer (29) lists Spider Form 800841, Beetle Form 803183 and Weaver Form 804980; no finished class does.

## Consequences

- Classes 13, 14, 15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27 and 31 regenerate byte-identically.
- Venomancer: every generated scenario with a form fixture after its power step moves (listed in the fix notes); a
  real setup form cast stays outside the run, so `refill_power_after_setup_casts` remains needed where an entry casts
  the form for real.
- Tests: `test_profile.FormBeforePowerTest` (a listed form moves before the power; other auras and the order stay; a
  cast, read, wait or another actor's step is never crossed; no key, no power step or a targeted aura leaves the
  scenario untouched; key validation; the writer writes the hoisted scenario).

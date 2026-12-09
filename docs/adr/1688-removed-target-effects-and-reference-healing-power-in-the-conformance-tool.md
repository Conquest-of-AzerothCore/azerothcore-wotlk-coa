# 1688. Removed target effects and reference healing power in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 1 tool lane T2 (I-0 open point 1, T1 observation on `$BH` heals)
- Builds on: ADR 0364, ADR 1443, ADR 1503, ADR 1654

Two generator changes for the Chronomancer (class 22). Every finished class regenerates byte-identically (guide 14.5):
none of them has a passive modifier aimed at a removed effect, and none holds a `healing_power` label in its
`reference_stats`.

## A. A passive does not read a removed effect of the spell it modifies

### Context

Chronicler 706134 effect 0 is a flat spell modifier on Fortify Timeline 807458. Its passive scenario read
`spell_effect_value` of 807458 effect 1, which the class contract sets to 0 (`AscensionChronomancerTime.cpp:428-429`,
listed in `removed_own_effects` by I-0). The scenario stopped at that step ("Spell effect does not exist").
`passives.classify` applied `removed_own_effects` to the passive's own effect only; ADR 1654 did the same fix for value
tokens of another spell.

### Decision

`plan_probes` marks a `spell_effect_value` probe on a target effect listed in `removed_own_effects`
`unmodelled: effect <n> of target <id> is an effect a class contract removes (removed_own_effects)`, checked after
`disabled_foreign_effects` and before the DBC. No step is generated for it; the other probes of the passive stay.

## B. A `$BH` heal is modelled from a measured reference healing power

### Context

`tooltip_readers` `BH` (ADR 1443) resolves `$BH`/`$bh` from the `healing_power <school>` label. Value scenarios read
it; hit and periodic-total scenarios size their model from `reference_caster(class_file)`, built from
`reference_stats`, which had no such label, so every `$BH` heal hit was `unmodelled: effect <n> has no readable tooltip
value` (Chronomancer Reverse Wound 572628, Fabric of Time 572361, Accelerated Recovery 501772-501778 and 800857).
Compare rebuilds a hit model from the run's own reads, which had no `healing_power` read either.

### Options

1. Read `healing_power` in every scenario's base steps: changes every scenario of every class.
2. Read it in hit scenarios of every class with a `BH` reader: Pyromancer, Starcaller and Tinker would gain new
   scenarios without a rerun.
3. Opt-in through `reference_stats`: the naked run measures the label for a listed `BH` reader, and a hit or
   periodic-total scenario whose displayed tooltip uses `$BH` reads it only when `reference_stats` holds it.

### Decision

Option 3. `scaffold.naked_scenario` adds the `healing_power <school>` read for a listed `BH` reader and
`reference_stats_from_result` keeps it. `hits.hit_parts` adds `profile.reference_bonus_healing_steps` after the learn.
The Chronomancer naked run (`.cache/verify-all/20261208-115003`) read `healing_power 2` 0.0, with every other
reference stat unchanged.

## Consequences

- Chronomancer generation: 519 to 530 scenarios, 142 to 131 entries without a scenario (11 new heal scenarios);
  the passive scenario of Chronicler changes; no other scenario changes.
- Focused runs (lane T2 plans folder): the Chronicler passive completes, its two 807458 modifier reads `ok`; the 11 new
  scenarios are `ok` (Reverse Wound `hit_mean` 733.30 against 732.81, Fabric of Time 652.25 against 655.20,
  Accelerated Recovery `hit_mean` 75 and eight `periodic_total` exact).
- Pyromancer, Starcaller and Tinker adopt the read only with a naked run and their own rerun.

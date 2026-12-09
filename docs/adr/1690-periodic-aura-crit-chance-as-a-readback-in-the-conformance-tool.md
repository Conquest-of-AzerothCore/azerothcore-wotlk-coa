# 1690. Periodic aura crit chance as a readback in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 1 tool lane T4 (mentor batch M-1d, item M-1d-8)
- Builds on: ADR 0616, ADR 0691, ADR 0800

## Context

The harness metric `aura_crit_chance` reads the crit chance a periodic aura effect snapshots when it is created
(`AuraEffect::GetCritChance`, set by `AuraEffect::CalcPeriodicCritChance`, `SpellAuraEffects.cpp:1180-1210`). That
function returns 0 unless the caster holds a `SPELL_AURA_ABILITY_PERIODIC_CRIT` (286) effect covering the spell, and
otherwise the caster's `Unit::SpellDoneCritChance` with `skipEffectCheck`, so it carries the spell modifiers of op 7.
`spell_done_crit_chance` cannot read a spell whose only damage or heal is periodic: `SpellInfo::IsCritCapable` is
false and the function returns 0 for every caster (lot N2's diagnosis of Unmake). Three Chronomancer (class 22) claims
need the periodic read: Deconstruction 805851 and 807894 ("Increases the critical strike chance of Unmake by $s1%")
and Impeccable Timing 560949 ("Your periodic damage and healing effects can now critically strike."). `coverage.py` had
no evidence class for the metric, so a verdict on it raised `EvidenceError`.

## Options

1. A state class (`STATE`): the snapshot is not a property of the unit read; it exists only on an aura a cast made.
2. An event class (`EVENT`): no combat log event is counted.
3. A readback, as its neighbours: `aura_amount` (the computed amount of the same aura effect) and
   `spell_done_crit_chance` (the direct crit chance the same function returns) are readbacks; the latter is behaviour
   only in a learned contrast and with the crit words (ADR 0691).

## Decision

Option 3. `aura_crit_chance` joins the readback group of `coverage.METRIC_EVIDENCE`, takes the learned contrast in
`coverage.CONTRAST_PROOF` and the spell crit words (`coverage.SPELL_CRIT_WORDS`) in `coverage.STATE_PROMISES`, the three
rows of `spell_done_crit_chance`. A learned `behaviour_metric_delta` verdict on it is behaviour for a clause naming a
critical strike chance or "critically strike"; any other contrast, or a clause without those words, stays data. No
evidence class is added for `script_periodic_damage_taken` or `script_periodic_damage_dealt`: no claim needs them.

## Consequences

- Opt-in by construction: the rows apply only to verdicts that read `aura_crit_chance`. No finished class file reads
  it, and the 18 finished classes regenerate byte-identically.
- Chronomancer entries: `805851` and `807894 decon_crit` (Impeccable Timing learned up front, the rank learned between
  the phases, the gain of Unmake 574345's snapshot judged at 5 and 10), and `560949 it_periodic_damage` /
  `it_periodic_heal` (each reading divided by the caster's `spell_crit_chance` of the spell's first school with
  `ratio_to_metric`: 0 without the talent, 1 with it, on Unmake and on Accelerated Recovery 501777).
- Proves (lane T4 plans folder, `t4a1`, two runs, ok in both): `decon_crit` 2.6914 -> 7.6914 (805851) and 2.6914 ->
  12.6914 (807894); `it_periodic_damage` and `it_periodic_heal` 0 -> 1. The computed claim evidence of the three
  claims is behaviour on both runs.
- Limit: a reading of an absent aura is also 0, so the 0 of an Impeccable Timing before arm rests on the cast landing
  (`void_on_cast_failure`, spell hit rating, spell penetration 823764 on Unmake); the after arm reads the aura present.

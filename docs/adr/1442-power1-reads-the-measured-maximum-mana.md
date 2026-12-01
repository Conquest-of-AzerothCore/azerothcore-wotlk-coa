# ADR 1442 — `$POWER1` reads the caster's measured maximum mana

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-01

## Context

Starcaller tooltips scale with maximum mana through `$POWER1` (Trueshot 520590-520739
`${$POWER1*0.03+$spa*0.185+$562319m2}`, Huntress Shot 680220-680589 `${$m2+$POWER1*0.0385+$spa*0.25}`, Astral Blade
805563 `${($m1+$POWER1*0.1)+$SP*1+$AP*1}`, Arrow of the Goddess 563725 `${$POWER1*.45}`; 31 tokens in the cycle 0
run). The reader had no value for it, so every such token was `unreadable`. The server adds the term in
`ModifySpellEffectBaseValue` (`AscensionStarcallerContracts.cpp:318-336`, `row.mana * GetMaxPower(POWER_MANA)` at
:334), which `SpellEffectInfo::CalcValue` calls (`SpellInfo.cpp:527`), so the harness's `spell_effect_value` read
already contains it. The harness metric `max_power` (power 0, `GetMaxPower`) exists. No finished class has a `$POWER`
token.

## Decision

- `CasterStats.max_mana` (default `None`); `Tooltip.caster_value` resolves `$POWER1` (uppercase only, the one form the
  tooltips use) to it when set, else the token stays unreadable.
- `values.structure_stats` sets the level placeholder for it, as for the other stats, so a value scenario plans the
  read; `sizing_stats` keeps it only when the caster has it.
- `profile.max_mana_steps` adds one `max_power` (power 0) read labelled `max_power 0` after the base steps of a value
  scenario whose readable tokens contain `$POWER1`; `profile.caster_stats_from` sets `max_mana` from that label.
  Base steps are unchanged, so scenarios without the token are byte-identical.
- No new metric and no new check: the tokens become ordinary `effect_value` reads, judged by the existing rules.

## Consequences

- Generation changes in 31 Starcaller value scenarios only; finished classes regenerate byte-identical.
- Readable tokens are numbered before unreadable ones, so 97 expectation labels of those scenarios move (23 of them
  in `starcaller_clauses.json`); the plan folder holds the old-to-new map for the integrator.
- First run (31 scenarios, one run, not a pair): 12 `ok`, 17 `alert`, 2 `unmeasurable` (a token without an effect).
  The alerts are measurements for the owning lots: Trueshot reads 1.08 above the formula, Huntress Shot effect 1
  reads 1 against 99.7, and Starfire Shot's `801977e0` reads 128 against 358.76 (the server sets the value through
  the Starfire Shot hook, `AscensionStarcallerContracts.cpp:323-324`).
- `$BH` (bonus healing) and `$fN` (`EffectDamageMultiplier`) are not part of this change: four finished classes carry
  `$BH` and the Cultist carries `$f1`, so a reader for them changes finished-class generation (owner question).
- Tests: `test_tooltip.FixtureTooltipTest.test_power1_reads_the_caster_maximum_mana_only_when_supplied` (the value
  follows the supplied maximum mana: 1000 gives 200 and 450, 2000 gives 300 and 900) and `test_profile.MaxManaTest`.

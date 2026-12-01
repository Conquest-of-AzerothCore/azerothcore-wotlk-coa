# ADR 1443 — Opt-in `$BH` and `$fN` tooltip readers per class file

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-01

## Context

The Starcaller tooltips carry 27 `$BH`/`$bh` tokens (Silverstream 575039 `${$m1+$BH*.87}`, 805508
`${$m1*$<scalingbp>+$BH*0.08}`, 801987 `${($m1+0+$bh*0.275697)*(...)}`, 802203, 575030) and 10 `$f1` tokens
(Silverstream 575039 and Umbral Blade 680704 `${($f1-1)*100* -1}`). `tooltip.py` resolved `$BH` from
`CasterStats.bonus_healing`, which no generator set, and had no `$f` reader, so all 37 were `unreadable` in the cycle 0
run (`.cache/verify-all/20261201-220107`).

- `$fN` is `EffectDamageMultiplier[N-1]` (`m_effectChainAmplitude`, `DBCStructure.h:1775`). Umbral Blade 680704 holds
  0.8 and the community snapshots render its sentence as "takes 20% less damage"; Silverstream holds 0.9.
- The Starcaller server adds `row.healing * HealingPower(SPELL_SCHOOL_MASK_ARCANE)` in `ModifySpellEffectBaseValue`
  (`AscensionStarcallerContracts.cpp:329`), inside `CalcValue`, so a `spell_effect_value` read holds it. The harness
  metric `healing_power` (`SpellBaseHealingBonusDone` for one school) exists. No client source was found for the
  school the client uses for `$BH`.
- Finished classes carry these tokens too (Witch Doctor, Cultist, Sun Cleric and Primalist `$BH`, Cultist `$f1`). A
  generic reader would change their generation and digests and judge new rows against their counts of record.

Options (owner question Q-T-1): generic readers with four rewritten digests and advisory reruns; an opt-in class-file
key; deferring both. The controller chose the opt-in key (C-7).

## Decision

- New top-level class-file key `tooltip_readers`, a list of `{"token", "reason"}` entries, `token` one of `BH` or
  `f`; a `BH` entry also names its `school` (1 to 6). `profile.tooltip_readers` refuses an unknown or repeated token and
  a `BH` entry without a valid school. `profile.character_of` puts the listed tokens in `CasterStats.readers`.
- `f`: `Tooltip.math_variable` resolves `$fN`/`$<id>fN` inside `${...}` to `Records.damage_multiplier`
  (`EffectDamageMultiplier[N-1]`) only when `f` is in `caster.readers`; the value carries no `effect_index`.
- `BH`: `values.structure_stats` sets the level placeholder for `bonus_healing` only for an opted-in class;
  `profile.bonus_healing_steps` adds one `healing_power` read of the listed school, labelled `healing_power <school>`,
  after the base steps of a value scenario whose readable tokens contain `$BH`/`$bh`; `profile.caster_stats_from`
  sets `bonus_healing` from that label only for an opted-in class. `sizing_stats` keeps it only when present.
- Only `starcaller.json` lists the key: `BH` with school 6 (Arcane, the school of its server contract; the missing
  client source is noted in the entry) and `f`.

## Consequences

- Finished classes regenerate byte-identical (source stage snapshot check); each can opt in at its own next pass,
  with the digest rewrite and advisory rerun that change brings.
- 23 Starcaller value scenarios change. 18 `$BH` tokens become ordinary `effect_value` reads judged by the existing
  rules. The 9 tokens of 575030 `${$m1+0+$BH*0.696)*((100+$887014ppl3)/100)}` stay unreadable: their stray `)` is not
  the last character (ADR 0994). The 10 `$f1` tokens become readable but `unmeasurable` (a percent token without a
  no-combat metric): no harness metric reads `EffectDamageMultiplier`; the lots prove them by the per-target damage of
  a chained cast, or a harness read metric follows a G-39 note.
- Readable tokens are numbered before unreadable ones, so 30 expectation labels move (6 in `starcaller_clauses.json`);
  the plan folder holds the old-to-new map for the integrator.
- Tests: `test_tooltip.FixtureTooltipTest.test_damage_multiplier_*` (unreadable without the opt-in; 0.75 gives 25, 0.5
  gives 50) and `test_profile.TooltipReadersTest`.

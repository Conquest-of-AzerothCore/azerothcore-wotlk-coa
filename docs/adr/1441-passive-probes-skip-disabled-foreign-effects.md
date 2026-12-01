# ADR 1441 — Passive probes skip a target effect listed in `disabled_foreign_effects`

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-01

## Context

ADR 0028 added the class file's `disabled_foreign_effects` list for effects a class contract removes at load time
while `Spell.dbc` still holds them, and scoped it to the value checks (`foreign_radius`, later `foreign_effect`). It
named the remaining risk: any other check that decides existence from the raw DBC still generates a read the harness
refuses (`CoAGameplayTest.cpp`, `spell_effect_value`: `Require(... IsEffect(), "Spell effect does not exist")`), and
the refusal stops the whole scenario.

The Starcaller baseline hit it in the passive probes. `passives.plan_probes` checks a `spell_effect_value` target with
`records.field('Spell', target, 'Effect[n]')` only:

- Moon Runner 301236 effect 0 reads Aspect of the Warden 801129 effect 1 (DBC `Effect[1]` 64);
  `AscensionStarcallerContracts.cpp:114-115` sets it to 0. The passive scenario stopped at its first read, so its 26
  passive alerts were stops, not measurements.
- 805524 effect 2 reads Scattered Star 804995 effect 1 (DBC 64); `AscensionStarcallerContracts.cpp:112-113` sets
  effects 1 and 2 to 0. Same stop.

## Considered options

1. Make the harness metric return a sentinel for a removed effect. Rejected for the reason ADR 0028 gives: a
   sentinel is an invented number and the true state is "no such effect".
2. Use `removed_own_effects` (ADR 0364/1140). Rejected: those entries describe the rank's own effects; 801129 and
   804995 are foreign targets of the passives.
3. Let `plan_probes` consult the same `disabled_foreign_effects` list for a `spell_effect_value` target, before the
   DBC check. Chosen: the smallest extension, class-agnostic, no new class-file key.

## Decision

- `passives.plan_probes` reads `values.disabled_foreign_effects(class_file)`; a `spell_effect_value` target whose
  `(spell, effect)` pair is listed gets the reason `unmodelled: effect <n> of target <id> is disabled by a server
  correction (class file disabled_foreign_effects)` and no step.
- Other probe metrics are unchanged: they do not read the target's effect and the harness does not refuse them.
- `classes/starcaller.json` lists (520422, 2), (801129, 1), (804736, 1), (804995, 1) and (804995, 2), each citing its
  contract line. The other effects the Starcaller contracts zero (Rapid Fire 993772 effects 1-2, already 0 in the
  DBC; Starfire Barrage 572318 e0, Avatar of Vengeance 680822 e2, Pulverizing Blade 704171 e1, Cosmic Crown
  804385/807936 e1) are not read by any generated scenario step, so they get no entry.

## Consequences

- The Starcaller generation changes in three scenarios only: passive 301236 and passive 805524 lose their
  `spell_effect_value` reads of the removed effects, and value 300252 loses its `spell_effect_radius` read of
  520422 effect 2 (the class-file entry, ADR 0028 path). The rest of each scenario is unchanged.
- Finished classes regenerate byte-identical: none of their `disabled_foreign_effects` pairs is a passive
  `spell_effect_value` target (snapshot check, guide 14.5).
- `test_passives.DisabledForeignEffectProbeTest` pins the listed case and its mutant (without the entry, or with
  another effect or spell listed, the read is generated).

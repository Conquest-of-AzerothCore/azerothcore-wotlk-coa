# 1395. A cost gate can set auras on the dummy before each gated cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, under mentor batch M-r3 (tool task T3, claim 376); shared tool change under O-12
- Extends: ADR 1347 (`rooted_dummy`, the other dummy fixture of `cost_gate`)

## Context

Reaver 807419 (Reaper claim 376): "Reduces the cooldown of Deathstalker, Soul Shear, and Soulstone Lure by $s2%."
Effect[1] is aura 108 `SPELLMOD_COOLDOWN` (EffectMiscValue 11), base points -51 (-50%). Soul Shear 520862 has a
16000 ms RecoveryTime and Effect[0] 38 `SPELL_EFFECT_DISPEL` (EffectMiscValue 1, magic) at an enemy (target 6).
`Spell::CheckCast` refuses a dispel with nothing to remove (`SPELL_FAILED_NOTHING_TO_DISPEL` 86), so the Soul Shear arm
of the Reaver `cost_gate` read 86 in every arm (lot B prove-01, gap G-1): the kind had no way to put a beneficial magic
aura on the dummy.

## Options

- `cast_auras` on the dummy: it sets caster auras per cast spell; giving it a target would mix two units in one field.
- Opt-in `target_auras`: `[aura, stacks]` pairs the dummy sets on itself right before every cast of the gated spell.

## Decision

`cost_gate` takes `target_auras` (`[[aura, stacks], ...]`, positive whole numbers, dummy target only). Right before
every cast of `gated_spell` (each priming cast and each attempt, including chained `charges` attempts) the scenario
adds one `set_aura` per pair with the dummy as the target and no `caster`, so the dummy casts it on itself (the
`absorb_pierce_ratio` `target_auras` shape). A dispel removes them, so they are set again before the next cast. The
arms, their readings, their expected results and the judge are unchanged; the contract names the auras.

## Consequences

- Tests (test_behaviours.py, `CostGateTargetAurasTests`): the auras right before every gated cast, the unchanged steps
  and expectations without the field, and malformed pairs or a non-dummy target refused.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/behaviour-scenarios.md` (cost-gate scenarios).

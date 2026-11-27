# 0016. Neurotoxin Arrow's silence keeps the Advantage the arrow spent

- Status: accepted (fix note N29, mentor decision M-r13-1)
- Date: 2026-11-27

## Context

Neurotoxin Arrow `500071` (server Spell.dbc): "silencing them for $500616d. Duration increased by
$/1000;704337S1 sec per stack of Advantage." The silence `500616` (DurationIndex 36, 1000 ms, aura 27) is
Effect[1] TRIGGER_SPELL of the arrow. Advantage's companion `704337` (aura 107 `SPELLMOD_DURATION`, 1000 per stack)
reaches `500616`. Both spells have Speed 80.

`500071` needs Advantage (CasterAuraSpell `804329`) and spends it in `HandleAscensionClassMechanicsCast`
(`AscensionClassMechanics.cpp`), reached from `sScriptMgr->OnSpellCast` after the arrow's launch phase.
`aura_ascension_ranger_advantage::Sync` then lowers `704337` with it. The silence aura is only created when it
arrives, and `Aura::CalcMaxDuration` applies `SPELLMOD_DURATION` then, after the stacks are gone. The silence lasted
1000 ms at every stack count (run `20261127-214031`: 990 ms at landing with 1 and 3 stacks). Cutthroat `800359`
takes the same path into its stun `805958` (Speed 0), which lands during the launch and keeps the bonus (1988 ms).

Live logs (`coa-history`, player Subr) read 1.92-2.47 s with 1 stack, 2.92-3.35 s with 2, 4.29 s with 3 and about
6 s with 5. They also keep the DBC order: in `2026-08-03-21.06.41` the arrow's damage lands 243-309 ms after the
cast and the silence 0-128 ms after the damage, never before the arrow.

## Options

- Speed 0 on `500616` in a Ranger contract: the silence and its interrupt would land at the cast, about 0.25-0.3 s
  before the arrow. That inverts the live order. Rejected (M-r13-1).
- Recast `500616` with `SPELLVALUE_AURA_DURATION` (the `801935` flare pattern): `Spell.cpp` replaces the duration
  that diminishing returns reduced, so a PvP silence would skip its diminishing returns. Rejected for a silence.
- Capture the bonus at the silence's cast and add it when the aura is created, through the shared
  `AllSpellScript::OnCalcMaxDuration` hook that other CoA classes already use.

## Decision

`ranger_secondary_hits` (`AscensionRangerSecondary.cpp`) records `704337`'s Effect[0] amount for the pair
(caster, target) in `OnSpellBeforeEffects` of the triggered `500616`, which is cast inside the arrow's launch while
Advantage is still up. `OnCalcMaxDuration` takes the record for the aura's caster and owner and adds the part
of it that the caster no longer carries, before the engine applies the remaining duration modifiers and diminishing
returns. `OnSpellHitResult` of `500616` drops any unused record (immune, evaded or missed silence), and every new
silence cast replaces the pair's record. `500616` keeps Speed 80. No shared file changes.

## Consequences

- The silence lasts 1 s + 1 s per Advantage stack spent and still lands with the arrow; diminishing returns apply to
  the whole duration.
- If the consume chance keeps the stacks, the engine's own modifier already counts them and nothing is added twice.
- Regression `apps/coa-gameplay-test/scenarios/ranger-neurotoxin-silence-keeps-spent-advantage.json`: on fresh
  dummies 20 yd away, 1 stack reads 1800-2000 ms at landing and 3 stacks 3800-4000 ms; the silence is absent at the
  cast step and present after the travel. The control removes `704337` (the `spell_modifier` probe reads the bare
  1000 on `500616`) and reads 800-1000 ms. Run `20261127-220726` read 1990, 3990 and 990 ms.
- Conformance claim 20 reads the 3-stack silence. Claim 19 (`$500616d`) reads the 1-stack silence, 1000 ms base
  plus the one stack the cast requires.

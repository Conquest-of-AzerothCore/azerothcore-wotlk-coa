# 0010. Pyromancer Draconic Tempest extends Blaze once per hit

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2b-2 (lot D2 fix note 03, claim 310)

## Context

Draconic Tempest 802170 reads "Your Firefall and Lava Shard now extend the duration of your Blaze on enemies by
`$/1000;301212s2` sec". Spell.dbc 301212 effect 1 is SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION (177), BasePoints
2999 + DieSides 1 = 3000 ms, MiscValue 805500 (Blaze); effect 0 is the 3% attacker spell hit chance debuff (10 s).

On a Lava Shard or Firefall hit the class code (`AscensionPyromancerAbilities.cpp`) called
`ExtendOwned(player, target, 805500, 3000, INT32_MAX)` and then cast 301212, whose effect 1 is handled by
`Spell::EffectAscensionModifyAuraDuration` (`SpellEffects.cpp`): it adds the effect value to the duration of the
caster's Blaze on the target. Each hit extended Blaze twice. Lot D2 measured +6006 / +5991 ms (Lava Shard) and
+5991 / +5991 ms (Firefall). Live does not contradict 3 s (mentor's parse: Blaze at or under +3 s per hit).

## Options

- Drop the `ExtendOwned` call and keep the DBC effect: one line, but the engine handler only sets the remaining
  duration. Blaze's maximum duration stays at its default and the Blaze healing reduction 806958 is not kept in step
  (`SyncBlazeHealingReduction`), so the reduction would end before the extended Blaze. The handler is shared by every
  class and must not change.
- Keep `ExtendOwned` with its amount read from 301212 effect 1, and drop that effect in the class contract.

## Decision

The second option: it keeps both the maximum duration and the healing reduction in step, at two lines. The hit code
passes `Amount(301212, EFFECT_1)` (3000, no literal) to `ExtendOwned`; `ApplyContracts` sets effect 1 of 301212 to no
effect when it is still SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION. Effect 0 (the hit chance debuff, claim 311) is
unchanged. No other server code reads 301212 effect 1; the client tooltip reads its own DBC.

Regression: `scenarios/pyromancer-draconic-tempest-blaze-extension.json`, level 60. With 802170, one Lava Shard
503237 hit leaves Blaze 572160 3000 ms above a Pyromancer without the talent, a second hit 6000 ms; one Firefall 572890
hit 3000 ms. The Blaze healing reduction follows the extended Blaze, 301212 stays on the target for its 10 s with its
3%, and a Pyromancer without the talent keeps the natural decay.

`scenarios/pyromancer-blaze-spread-healing-reduction-14324.json` relied on the doubled extension to give the
neighbour's copied Blaze more than 15 s after two Lava Shards; it now casts four (each hit 1.6 s apart nets about
+1.3 s on the source), which keeps its check meaningful.

## Consequences

- Claim 310 is judged against 3000 ms per hit.
- No text change; no engine file and no other class.

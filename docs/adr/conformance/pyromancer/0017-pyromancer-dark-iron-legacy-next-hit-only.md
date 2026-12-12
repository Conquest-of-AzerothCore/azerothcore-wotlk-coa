# 0017. Pyromancer Dark Iron Legacy boosts only the next Explode or Lava Shard

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-py-6 answer B (O-j); mentor record M-2c-2 (lot N2 fix note 680970, claim 142)

## Context

Dark Iron Legacy 680970 reads "Targets affected by the disorient from Meteor take an additional `$s1`% increased
damage from the next Explode or Lava Shard." (40). In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) its
effect 0 adds 40 to effect 1 of Meteor Slam 300985 (`SPELL_AURA_ADD_FLAT_MODIFIER`, `SPELLMOD_EFFECT2`); 300985
effect 1 is `SPELL_AURA_MOD_DAMAGE_FROM_CASTER` on the Explode and Lava Shard mask for the disorient's 4 s, with no
charges. The class casts 300985 when the Meteor impact 804076 hits. Nothing consumed the bonus: lot N2 measured a
second Lava Shard during the same disorient at +39.2% and +38.8%. Live has no case either way (4 Lava Shard hits on a
target under the same caster's disorient in 186 logs, none a second hit). The owner chose B: the server follows the
text, only the next Explode or Lava Shard gains.

## Options

- Give 300985 charges: the disorient (effect 0) would end with the last charge, and the text keeps it.
- Remove effect 1 or the aura after the hit: the same loss of the disorient, or a lost state for the next Meteor.
- After the caster's first Explode or Lava Shard hit on the target, set 300985's effect 1 amount to 0.

## Decision

The third option, in class code. `pyromancer_spells::OnSpellHitResult` (`AscensionPyromancerAbilities.cpp`), which
runs after the hit's damage is dealt: when a landed hit of the caster is affected by the caster's own 300985 effect 1
on that target (`AuraEffect::IsAffectedOnSpell`, the same mask that gave the bonus) and the amount is not 0, the
amount becomes 0 and stops being recalculated. The disorient and its damage allowance are untouched. A new Meteor
refreshes or recreates 300985, and `Aura::SetStackAmount` recalculates the amount (40 again with the talent).

Regression: `scenarios/pyromancer-dark-iron-legacy-next-hit-only.json`, level 60 with 680970, 0 spell power, crits
off. Meteor, then Lava Shard +40% and the amount falls to 0 with 300985 present, a second Lava Shard +0% with 300985
present, a new Meteor gives 40 again and the next Lava Shard +40%. Meteor, Explode +40% (940..987), then Lava Shard
+0%. Meteor, Flare Bolt unchanged (452..502) and the amount stays 40, then Lava Shard +40%.

## Consequences

- Claim 142 is judged against the next hit only; lot N2's `lava_next` arm is proved again at +0%.
- A hit that lands fully absorbed still uses the bonus; a miss does not.
- No engine file and no other class.

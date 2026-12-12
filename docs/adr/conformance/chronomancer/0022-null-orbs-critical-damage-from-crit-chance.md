# 0022. Null Orbs multiplies critical Chromatic Shard and Anomaly Spike damage by 1 + spell critical chance

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-ch-9 = B, answered 2026-12-08, with the owner's rule (translated from French): "with 25 % critical
  strike chance, critical damage is increased by 25 % (x1.25)"
- Mentor rulings: M-1g-4 (card Q-ch-9 put to the owner), lot N1 fix note fn-n1-2
- Claim: 118
- Number: renumbered from 0019 at integration; the commit message and the scenario text cite "class ADR 0019".
- Nature: a balancing choice made by the owner, not a value derived from live or from the data

## Context

Null Orbs `572722` (talent) grants Null Orbs `572723` (buff, 8 s), whose tooltip reads: "Increases the critical damage
of Chromatic Shard and Anomaly Spikes based on your spell critical strike rating." No number appears in the tooltip,
in the data or in any source read for card Q-ch-9. Live has no event of the buff in the 279 recorded logs.

In the server `Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) both effects of
`572723` are aura 107 (`SPELL_AURA_ADD_FLAT_MODIFIER`), MiscValue 15 (`SPELLMOD_CRIT_DAMAGE_BONUS`), BasePoints -1 +
DieSides 1 = 0. Effect[0] carries class mask word 0 `0x8000000`, Effect[1] word 2 `0x2000000`. A raw read of the
family 28 rows gives exactly one spell for the first bit (Anomaly Spike `503826`) and exactly the nine Chromatic Shard
ranks for the second (`801292`, `501836`-`501840`, `574346`, `567543`, `567544`). `Unit::SpellCriticalDamageBonus`
(`Unit.cpp`) adds the flat 0 to the critical bonus, and no code read the caster's critical strike for this buff, so
the buff did nothing. Lot N1 measured the effect amount at 0 with and without QA Test +100 all crit rating `10036`.

## Options

- A: keep 0 and classify claim 118 as undecidable. Not chosen.
- B: apply a rule given by the owner. Chosen, with the rule quoted above.
- Shapes considered for B:
  - Write the flat amount of the two effects: a flat bonus cannot make the critical hit a multiple of itself, since
    the amount it would need depends on the hit. Rejected.
  - Scale the critical hit where its crit flag is known. Chosen.

## Decision

`chronomancer_null_orbs_critical_damage` (`AscensionChronomancerTalents.cpp`), an `AllSpellScript` on
`OnSpellCalculatedTarget`, runs in `Spell::DoAllEffectOnLaunchTarget` right after the critical roll. When the roll
gave a critical hit, the caster (the original caster) has `572723`, and one of the buff's own effects affects the
spell (`AuraEffect::IsAffectedOnSpell`, so the DBC class masks above decide which spells count), it multiplies the
hit's damage by `1 + chance / 100`, where `chance` is `Unit::SpellDoneCritChance` of the caster for that spell and
its school at that moment, held between 0 and 100. The multiplier applies before
`Unit::SpellCriticalDamageBonus`, which is linear in the damage, so the whole critical hit (the base and its critical
bonus, including Infinity Crash `706040`) is multiplied by `1 + chance / 100`. Non-critical hits, other spells and
casters without the buff are unchanged. The two DBC effects stay as they are (a flat 0).

Choices this lane made inside the owner's rule, for the mentor to confirm:

- The chance is the caster's done chance for the spell (`SpellDoneCritChance`, the value the gameplay metric
  `spell_done_crit_chance` reads), not the target-side chance (`SpellTakenCritChance`): the rule names "your" critical
  chance.
- The chance is held at 100 %: a chance above 100 % (only test fixtures reach it) gives x2, not more.
- The chance is read at the critical roll, which happens at launch; Chromatic Shard's flight to the target is not
  waited for.
- A hit flagged critical only for display (`ForcedCritResult`) gets no multiplier, as it gets no critical bonus.

## Consequences

- Regression: scenario `chronomancer-null-orbs-critical-damage` (forced critical hits through Vulnerable `213` on the
  dummy, caster chance set by Increased Critical Spell `23434` at +20 and +50, read as 22.6914 % and 52.6914 %):
  Chromatic Shard rank 9 critical hits x(1 + chance) at both chances (16 hits per arm, +/-3 %), an Anomaly Spike
  critical hit x1.2269 (fixed damage), a critical Time Bomb Damage `583253` hit (family 28, outside both masks)
  unchanged, non-critical Chromatic Shard and Anomaly Spike hits unchanged.
- Class file: the lot N1 alert entry `572723 rating_amount` (effect amount grows with rating) is replaced by
  `572723 crit_shard_capped`, a `hit_ratio` of forced critical Chromatic Shard hits with and without the buff at the
  `force_crit` rating (chance held at 100 %): expected ratio 2.0.
- The client tooltip keeps its text; it gives no number to contradict.
- Reversible by removing the script.

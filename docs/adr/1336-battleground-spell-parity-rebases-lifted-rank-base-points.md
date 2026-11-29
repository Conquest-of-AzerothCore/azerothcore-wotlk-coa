# 1336. Battleground spell parity rebases a lifted player's rank base points to the bracket top

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29

## Context

Inside a non-arena battleground, a player below the wide bracket top is lifted to the top level, and their damage and
healing are multiplied once, on the final amount, by a single output ratio `R` (the health ratio between the top level
and their own level, `AscensionBattlegroundCatchUp.cpp`, `AscensionBattlegroundCombat::ScaledOutput`). `R` does not
follow a spell's rank and its per-level growth. Measured on base-points spells, lifted casts land between 0.50 and 1.11
of what a player of the same class deals at the bracket top with the default configuration; under the production
configuration (single `10-59` bracket, `CoA.ClassLevelSixtyStats.Enable = 1`) most lifted spells land above the top.

## Options

- C0, keep `R` only: leaves the 0.50-1.11 spread and the low-level shortfall.
- C1, a per-spell factor on the final amount: multiplies the Attack Power, weapon and stat parts by the base growth;
  measured overshoot (Chastise 1.92, Burrow Bolt 1.85).
- C2, rebase the base points before the script hooks: one term changes, every other term keeps `R`; base-points
  spells land at 0.966-1.020. Chosen.
- C3, a generated per-spell table: drifts whenever the DBC, `spell_dbc` or the rank rows change.
- C4, one factor per class and level: cannot fix two spells of one class that differ (Horusath Blast 0.52 against
  Dawnsear 0.83).
- C5, one curve per level: moves the median, not the spread.

## Decision

C2, in both directions, behind two reloadable keys that default to 0 (today's behaviour):

- `CoA.Battleground.WideBrackets.SpellParity.RaiseSpellsBelowTop`
- `CoA.Battleground.WideBrackets.SpellParity.LowerSpellsAboveTop`

`SpellEffectInfo::CalcValue` calls `AscensionBattlegroundCombat::RankCatchUpBasePoints` after the per-level points and
the die roll, before `ModifySpellEffectBaseValue`, only when the base points come from the spell data (`bp` null or
equal to `BasePoints`). The base points are multiplied by

`K = mean(top rank at T) / (mean(D at L) x R)`

where `L` is the caster's level, `T` the stored lift level, `top` the highest chain rank learned by `T`, `D` the higher
of the caster's best rank at `L` and the cast rank, and `mean` the rank's base points plus its per-level points at that
level plus the mean die roll. There is no clamp: `K > 1` applies only with `RaiseSpellsBelowTop`, `K < 1` only with
`LowerSpellsAboveTop`, otherwise the value is unchanged. The final `R` then brings the base part to the top rank's mean.

It applies only when all of these hold: the caster is a player whose lift level is above its level and whose `R` is
above 1; the effect is `SPELL_EFFECT_SCHOOL_DAMAGE` or `SPELL_EFFECT_HEAL`; the spell is not skipped by the existing
output-ratio exclusions (the helper `SpellSkipsCatchUp`, shared with `ShouldScale`); the spell belongs to a rank chain;
the effect is not excluded; the base points are positive; and the cast, `D` and `top` ranks have the same effect type
at that index.

The rank chains are built at startup from `AscensionProgression::Ranks` and the first-rank levels of
`AscensionCompatData::ClassSpells` (456 chains; a first rank without a level falls back to its `SpellLevel` at cast
time). No list of spells is written by hand. Exclusions are derived from existing tables whose base-value hook depends
on the caster's level, so the factor would be computed on the wrong base:

- the Templar effects whose stock per-level points are cancelled (`AscensionTemplar::CancelsStockPointsPerLevel`, the
  two lists of `AscensionTemplarContracts.cpp`): 14 chain members today (Vindication and Reckoning ranks);
- the `ascension_scaling_base` effects (`AscensionCompatData::ScalingBaseSpells`, effect mask): no chain member today.

The other base-value hooks were reviewed: their level-dependent multipliers (Cultist, Knight of Xoroth, Tinker,
Venomancer, Venomancer payloads) touch no chain member or run for creature casters, which the player gate already
excludes; the remaining hooks add coefficient terms, multiply by level-independent factors or replace the value.

## Consequences

- With both keys off, nothing changes: outside a lift the call returns after one level comparison.
- Any target that today's ratio does not reach receives the rebased base part without a following `R` (accepted):
  battleground NPCs, a non-hostile target of a chain damage effect (self-damage) and a friendly NPC target of a chain
  heal.
- Chains whose amount also carries Attack Power, weapon or stat terms have only their base part moved; the sweep showed
  factors above 2 on some of them (up to 5.07, Reaper Doomrend at L=19/T=59).
- Heals are covered by the same rule but were not measured in the default configuration; the measured Sun Cleric
  Illumination ratio (0.99-1.45 with gear) is not yet explained.
- A cast rank above the top rank yields `K < 1` and is lowered when `LowerSpellsAboveTop` is on.
- Absorb and periodic aura effects, pets, summons, mana and costs, `UnscaledFactor`, `UnitUnscaledFactor` and the
  `scaled_output` read are not rebased. Warcraft Reborn twins of chain spells are not in the rank data and are not
  covered.
- Amounts that a script derives from a rebased hit or heal follow it: damage copies, procs and inherited shields (the
  Life For Power shield stores a share of each heal taken). This is intended: they land as the top player's would. The
  two Necromancer sites that read a chain member's value, Corpse Explosion 533236 effect 0 and Blight 500217 effect 1,
  read a `SPELL_EFFECT_DUMMY` and a `SPELL_EFFECT_APPLY_AURA` effect in the DBC set `/srv/coa/server-data/dbc`, so the
  effect-type gate leaves them unchanged and the copies 533240 and 500267 are not moved by the rebase itself.
- Known limit: a script that casts a chain spell with an explicit base value equal to the spell's own data (its base
  points, or the base points plus one for a spell with a die) is taken for spell data and rebased. No such case was
  found.
- Switching either key on in production waits for the production-configuration and geared measurements.

# 0017. Spirit Beast Communion passive cleaned and Beastmaster's Recall consumed

- Status: accepted (provisional number, numbered at merge; owner decision OD-09 option A, 2026-11-29)
- Date: 2026-11-29

## Context

Spirit Beast Communion 573365 (level-40 passive): "You learn Beastmaster's Recall and Spirit Stable." Beastmaster's
Recall 573364: "Your next Recall Animal Spirit within `$d` is instant cast and costs `$s2%` less mana."

In `Spell.dbc`, 573365 and 573364 carry the same two effects: `SPELL_AURA_ADD_PCT_MODIFIER` `SPELLMOD_CASTING_TIME`
-100% and `SPELLMOD_COST` -50% on Recall Animal Spirit 500860. The passive (`DurationIndex` 21, permanent) made 500860
always instant and, with 573364 active, free. 573364 has `ProcCharges` 0, so `Player::RemoveSpellMods` never consumed
it on cast. Conformance measured `beastmasters_recall_instant_control` 0 instead of 1 and the remaining mana of
`beastmasters_recall_mana_cost` / `_control` at 1848 / 1493 instead of 1341 / 986. Live log 20 shows an 8.12 s Recall Animal Spirit without the buff; live log 140 shows 573364
removed 1 ms after 500860.

The teaching itself does not use these effects: `SynchronizeTaughtAbilities` teaches 573364 and 573310 when 573365 is
learned (`AscensionTaughtAbilityData.h`).

## Options

- A: clear the passive's two modifiers and give 573364 one charge. Chosen by the owner.
- B: keep the DBC behaviour and rewrite the tooltips. Rejected by the owner.

## Decision

`primalist_spirit_beast_metadata` (`AscensionPrimalistSpiritBeast.cpp`), for both spells only while their effects are
the two 500860 modifiers above: on 573365, `Effect[0]` and `Effect[1]` become no effect; on 573364, `ProcCharges`
becomes 1, so its aura uses charges and `Player::RemoveSpellMods` removes it after the Recall Animal Spirit it
modified. No shared file, DBC or SQL change.

## Consequences

- Recall Animal Spirit keeps its 8 s cast and full cost without the buff; with 573364 it is instant at half cost, once.
- Regressions: the `573365` `beastmasters_recall_*` entries, with `teaches_beastmasters_recall` and
  `teaches_spirit_stable` unchanged (prove archive `fix-wave/P3/prove-final`).

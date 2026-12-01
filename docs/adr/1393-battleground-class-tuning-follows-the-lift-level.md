# 1393. Battleground class tuning follows the lift level

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29

## Context

Each CoA class carries passive tuning auras: a class aura (887000-887020), one aura per specialization
(887021-887090) and a PvP twin of each 100 ids above (`AscensionClassTuning::Entries`). Many of their effects carry a
per-level term, so the amount depends on the character's own level.

Inside a non-arena battleground a player below the wide bracket top is lifted to the top level (health, armor, output
ratio, and with the spell parity lever the rank base points), but these aura amounts kept the own-level value. A
read-only inventory of the server DBC found 45 auras with a per-level term on an effect that matters between
players. The Templar's three (887007, 887107, 887144) already followed the lift through a hand-written list; the other
42, over 19 classes, did not. At level 10 lifted to 59 this gave, for example, damage done to players up to 1.509 of
the top's (`Felsworn - Tyrant` PvP twin 887129), 1.750 combined for Knight of Xoroth Defiance and Primalist Mountain
King, healing 1.235 for the Chronomancer, Sun Cleric and Tinker class auras and `Cultist - Heretic`, and penalties for
`Reaper - Harvest` PvP twin 887181 (0.795), `Starcaller - Moon Priest` 887068 (healing 0.893) and
`Knight of Xoroth - Hellfire` PvP twin 887138 (0.962).

The owner decided that a lifted player should behave like the same class and specialization at the lifted level, in
both directions, for the effects that matter between players only, behind one reloadable key that is off by default,
derived from the existing tables rather than a list of aura ids.

## Options

- A, generalise the Templar recalculation: the existing `ModifySpellEffectBaseValue` hook adds the lifted-level
  delta to qualifying tuning effects, and the auras are recalculated at the lift's refresh points. The native
  multipliers, pets (through the owner's PvP twins), tooltips and the harness reads all see the lifted amount. Chosen.
- B, compensate in the output hooks with a ratio of the two levels' multipliers: no aura state, but it re-implements
  each multiplier's selection outside the core, adds one rounding, misses every path that is not one of these hooks,
  and the displayed aura amount would contradict the effect.
- C, a per-class list of (aura, effect) pairs like the Templar's: 53 effects in 42 auras written by hand that drift
  with any DBC change; contradicts the owner's "no hand-written list".

## Decision

A, behind `CoA.Battleground.WideBrackets.ClassTuning.FollowLiftLevel` (default 0), read on startup and on
`.reload config`.

An effect follows the lift when the spell is a row of `AscensionClassTuning::Entries` or its PvP twin, the row's class
is the player's class, that class is not the Templar (which keeps its own handling), and the effect is an aura with a
nonzero per-level term of type `SPELL_AURA_ASCENSION_MOD_PVP_DAMAGE_DONE_PCT` (322, damage done to players),
`SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN` (87) with `MiscValueB` other than 2 (2 is damage from creatures), or
`SPELL_AURA_MOD_HEALING_DONE_PERCENT` (136). The PvP twins' aura 136 effects are rewritten to a dummy at load, so they
drop out by themselves. On the server DBC the rule selects 53 effects; the worldserver logs the count at startup.

While the player is lifted and carries a per-player follow marker, the hook adds
`LevelScaledPointsDelta(own level, lift level, BaseLevel, SpellLevel, MaxLevel, RealPointsPerLevel)`, the function the
Templar path uses, so the amount is what `SpellEffectInfo::CalcValue` gives a character of the lift level. The marker
is set or cleared, and the qualifying effects recalculated, at the lift's refresh points: battleground entry, map
change, leaving, logout and level change. The key is read only there, never inside the hook.

## Consequences

- With the key off since startup nothing changes: the marker is never set and the hook adds nothing. Turning the key
  off by a reload does not remove amounts already applied; they stay until the player's next refresh point.
- The Templar code and its three auras are unchanged in both key states.
- Effects against creatures (aura 341, and aura 87 with `MiscValueB` 2) keep the own-level amount, also against
  battleground NPCs. The spell parity lever (ADR 1392) also changes amounts against battleground NPCs, so the two
  levers treat NPC targets differently.
- Aura 136 in the class auras applies to all healing, so every heal of a lifted player follows the lift; inside a
  battleground that is essentially player healing.
- A pet's damage to players reads its owner's PvP twins, so it follows the owner's lifted amounts; no scenario
  covers pets.
- After `.reload config`, a player already inside a battleground keeps the previous setting until their next
  refresh point; players who enter afterwards get the new setting at once. Applying it immediately would need a
  per-player update hook or iterating players from the reload, which was not chosen.
- Production deltas (single `10-59` bracket, level 10 lifted to 59): `Felsworn - Tyrant` PvP twin 887129 effect 0
  from -20 to -47, `Primalist - Mountain King` PvP twin 887185 effect 1 from +10 to +34, `Reaper - Harvest` PvP twin
  887181 from +5 to +32; pinned by the battleground brackets harness.
- Covered by `battleground-class-tuning-lift-{damage,healing}-{off,on}`; the `battleground-rank-catch-up-illumination-*`
  scenarios set the key off explicitly because they assert the own-level Sun Cleric tuning inside the battleground.

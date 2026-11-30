# 1344. Battleground spell parity matches lifted stat terms

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30

## Context

Inside a non-arena battleground a player below the wide bracket top is lifted: health and armor follow the top level,
and the output ratio R (lifted bare health over own bare health, `AscensionBattlegroundCombat::ScaledOutput`) multiplies
the player's damage and heals against players. Lever 1 (ADR 1336) rebases the base points of ranked spells and lever 2
(ADR 1337) the class tuning auras. The other parts of a spell, `coefficient x stat`, still read the player's own-level
attack power, spell power, healing power and primary stats, and R multiplies them. A term grows like its stat while R
grows like health, so a lifted term lands at `R / G` of the top's, with `G` the growth of the stat from the own level to
the lift level.

Measured on production geared read-backs (lift level 59, own level 10 / 15 / 20 / 29 / 45): Templar Crusader attack
power 1.16 / 1.33 / 1.32 / 1.31 / 0.92 of the top's term, Witch Hunter Black Knight attack power - / 2.12 / 2.22 /
1.66 / 1.23, Necromancer Death spell power 0.43 / 0.81 / 1.02 / 0.83 / 1.11, Sun Cleric Piety spell power 0.37 / 0.78 /
0.87 / 0.92 / 1.15. Over 21 measured spell rows (Argent Blade, Noctis Blade, Burrow Bolt, Chastise, Benediction, Hexfire,
Lichfrost, Horusath Blast, Dawnsear, Malevolence) the lifted value lies at 0.78 to 1.81 of the top's with levers 1 and 2
on.

The owner asked for one reloadable key, off by default, that makes these terms count as the class has them at the lift
level, in both directions, without ever writing a scaled value into a unit's stored state.

## Options

First round:

- A, stat lift: change the lifted player's live stats. Rejected: every reader sees them (auto-attacks, periodic
  effects, absorbs, pet stats, tooltips), Stamina and Intellect would change health and mana, which R already owns.
- B, a spell-scoped stat view: the stat getters return scaled values while `Spell::HandleEffects` runs. Rejected: an
  aura applied inside the handler recomputes and stores stats, health, attack power and weapon damage from the scaled
  getters, and nested casts read the view.
- C, one ratio per player on the final amount. Rejected: one factor cannot be right for terms that grow differently.

Second round, keeping scaled values out of stored state:

- (i) the view of B narrowed to the amount calculation. Rejected: the window still runs the class hooks and spell
  modifiers, so the exclusion rests on an audit of today's code, not on construction.
- (ii) the view of B with suspensions around every known writer. Rejected: one missed writer stores a scaled value.
- (iii) explicit stat terms: the getters stay unchanged; an amount context is opened per handled effect, and only new
  accessors, called where an amount is built, read it. Chosen.

## Decision

(iii), behind `CoA.Battleground.WideBrackets.SpellParity.MatchStatTermsToTop` (default 0), read on startup and on
`.reload config`.

- `Spell::HandleEffects` opens an `AscensionBattlegroundCombat::StatTermScope` before `CalculateSpellDamage` for every
  handled effect and closes it at the end of the handler. It pushes one entry on a `thread_local` stack: the caster, the
  spell, an effect mask and the factors. The entry is active only when the key is on, the caster is a player, it is
  lifted (battleground lift level above its level, R above 1), the effect is `SCHOOL_DAMAGE`, `HEAL` or one of the four
  weapon damage types, and R applies to that effect against that target (`ShouldScale`: same non-arena battleground,
  hostility matching the channel, not skipped by `SpellSkipsCatchUp`, not `AscensionInheritsResolvedAmount`). The mask
  holds the effect's bit, and for a weapon effect the bits of every weapon effect of the spell.
- An accessor applies the factors only when the top entry is active and its caster, spell and (where known) effect bit
  match; otherwise it returns its input unchanged. Accessors: `StatTermReader` for the class hooks (attack power, spell
  power, healing power, primary stats), and `StatTermSpellPower`, `StatTermHealingPower`, `StatTermAttackPower`,
  `StatTermSpellPowerForSpell` for the native bonus sites of `Unit.cpp`.
- Factor `F = G / R`. For a primary stat `G` is the ratio of the class and race level tables at the lift and own levels
  (the tables R itself uses). For attack power, ranged attack power, spell power, healing power and weapon damage `G` is
  the ratio of the shared tables of `StatTermBudget` (`AscensionBattlegroundBracketsPolicy.h`), anchors 10 / 15 / 20 /
  29 / 45 / 59, linear between anchors. An int32 spell or healing power read is rounded and saturated.
- Spells that R does not scale keep their own-level terms (this revision applies the rule only where R applies).

Inherited lines added: `Spell.cpp` (the include and the scope line in `HandleEffects`), `Unit.cpp`
`SpellDamageBonusDone` (the spell power part saved before the school selection and replaced by the accessor's value
after the 84867 case; the attack power read wrapped), `SpellHealingBonusDone` (the healing power read and the attack
power read wrapped), `MeleeDamageBonusDone` (the flat spell power read wrapped). No getter body changes.

### Table provenance

Generated by `build_budgets.py` (plan folder of the lever) from the geared read-backs of run `2026-11-29-prod-geared`
(`readback-geared.tsv`, rows whose level equals the fixture level and is an anchor) and from `gear-fixture.json`
(the Squidbots-rule gear estimate, rare variant). Every stat table uses one provenance, the read-back ("actual")
column, because attack power has no other.

| Table | 10 / 15 / 20 / 29 / 45 / 59 | Source |
|---|---|---|
| Spell power, healing power | 19 / 45.5 / 67.5 / 102.5 / 255 / 388 | `spell_power` read-back, median of Necromancer Death, Sun Cleric Piety and Blessings, Cultist Heretic, Witch Doctor Voodoo and Brewing (four specs at 10) |
| Attack power, ranged attack power | 75 / 122.5 / 168.5 / 250 / 383.5 / 700.5 | `attack_power` read-back, median of Templar Crusader and Witch Hunter Boltslinger |
| Weapon damage per second | 9.79 / 14 / 23.12 / 28.86 / 41.9 / 47.6 | main hand `dps` of the rare fixture, median of Templar Crusader, Templar Zealot, Witch Hunter Black Knight |

Ranged attack power shares the melee table. The measured ranged read-backs grow faster: Boltslinger 58 / 103 / 148 /
207 / 339 / 665 and Crusader 48 / 80 / 102 / 167 / 276 / 542 (median 53 / 91.5 / 125 / 187 / 307.5 / 603.5, growth
10 to 59 of 11.4 against 9.3 for the melee table). The tables are in-sample: they come from the specs they were
checked on, and their accuracy for other classes and specializations is unknown.

## Consequences

- With the key off every entry is inactive and every accessor returns its input, so the arithmetic is today's.
- Nothing a unit stores reads a scaled value, by construction: the getters are unchanged, so stat updates, maximum
  health and mana, stored attack power and weapon damage, aura amounts, pet stats and script snapshots read live
  values whatever runs inside a handler. A factor reaches a number only through an accessor, and accessors are called
  only where an amount is built. Aura effects never match (an aura effect index is never one of the qualifying effect
  types), a nested cast pushes its own entry and a different spell never matches, so nested and triggered casts,
  periodic ticks, auto-attacks and pets read live terms.
- Reach at this revision: the native spell power and attack power bonuses (`SpellDamageBonusDone`,
  `SpellHealingBonusDone`, the flat spell power of `MeleeDamageBonusDone`) and the class coefficient hooks of the
  Necromancer and the Witch Hunter. The other class hooks, the weapon damage of weapon strikes and the flat points of
  ranked weapon effects keep the own-level terms until they are converted. Spell scripts that compute their own hit
  inside a handler and stock handler terms are not reached.
- The Witch Hunter hook's Stamina reads for Noctis Protection 681099 and Gaze of the Black Knight 802138 effect 2 feed
  absorb auras and stay live; Noctis Blade's parry rating term stays live (combat ratings are out of scope).
- The int32 rounding of a scaled spell power read moves a term by at most half a point of spell power.
- Later levers: single-rank spells with per-level points (Burrow Bolt's base) and the flat per-level points of skipped
  spells; auto-attacks; spells that R skips (owner decision pending).
- Covered by `battleground-stat-term-parity-{spell-power,attack-power}-{off,on}` (Necromancer Lichfrost spell power,
  raised; Witch Hunter Burrow Bolt attack power, raised at level 10 and lowered at level 20; the top player and a cast
  outside the battleground unchanged; stored stats equal before and after the casts) and by the
  `battleground_brackets` harness checks of the tables, factors and context stack.

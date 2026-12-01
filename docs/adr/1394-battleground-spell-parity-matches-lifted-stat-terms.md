# 1394. Battleground spell parity matches lifted stat terms

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30

## Context

Inside a non-arena battleground a player below the wide bracket top is lifted: health and armor follow the top level,
and the output ratio R (lifted bare health over own bare health, `AscensionBattlegroundCombat::ScaledOutput`) multiplies
the player's damage and heals against players. Lever 1 (ADR 1392) rebases the base points of ranked spells and lever 2
(ADR 1393) the class tuning auras. The other parts of a spell, `coefficient x stat`, still read the player's own-level
attack power, spell power, healing power and primary stats, and R multiplies them. A term grows like its stat while R
grows like health, so a lifted term lands at `R / G` of the top's, with `G` the growth of the stat from the own level to
the lift level.

Measured on production geared read-backs (lift level 59, own level 10 / 15 / 20 / 29 / 45): Templar Crusader attack
power 1.16 / 1.33 / 1.32 / 1.31 / 0.92 of the top's term, Witch Hunter Black Knight attack power - / 2.12 / 2.22 / 1.66
/ 1.23, Necromancer Death spell power 0.43 / 0.81 / 1.02 / 0.83 / 1.11, Sun Cleric Piety spell power 0.37 / 0.78 / 0.87
/ 0.92 / 1.15. Over 21 measured spell rows (Argent Blade, Noctis Blade, Burrow Bolt, Chastise, Benediction, Hexfire,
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
  spell, an effect mask and the factors. Only the stack's RAII `Scope` (non-copyable, non-movable, not allocatable with
  `new`) pushes and pops, so every pop removes the entry its own push added. The entry is active only when the key is
  on, the caster is a player and the spell's original caster (a spell cast on behalf of another unit stays inactive),
  the spell is not a ranged auto-attack (`SPELL_ATTR2_AUTO_REPEAT`, `SpellInfo::IsAutoRepeatRangedSpell`: Auto Shot,
  Wand), it is lifted (battleground lift level above its level, R above 1), the effect is `SCHOOL_DAMAGE`, `HEAL` or one
  of the four weapon damage types, the target is a player or a unit a player controls of the same non-arena battleground
  with hostility matching the channel (`PairScales`, the pair part of `ShouldScale`), and the reason the output ratio
  skips the effect, if any, is one the skipped-spell rule below covers. The mask holds the effect's bit, and for a
  weapon effect the bits of every weapon effect of the spell.
- An accessor applies the factors only when the top entry is active and its caster, spell and (where known) effect bit
  match; otherwise it returns its input unchanged. `MeleeDamageBonusDone` has no effect index, so its accessor uses
  `MatchWithoutEffectIndex`, which matches any effect of the frame's spell. Accessors: `StatTermReader` for the class
  hooks (attack power, spell power, healing power, primary stats), and `StatTermSpellPower`, `StatTermHealingPower`,
  `StatTermAttackPower`, `StatTermSpellPowerForSpell` for the native bonus sites of `Unit.cpp`.
- Factor `F = G / R_applied`, where `R_applied` is the ratio the output path applies to the effect afterwards: R where R
  scales the effect, 1 for a skipped effect the skipped-spell rule covers. For a primary stat `G` is the ratio of the
  class and race level tables at the lift and own levels (the tables R itself uses). For attack power, ranged attack
  power, spell power, healing power and weapon damage `G` is the ratio of the shared tables of `StatTermBudget`
  (`AscensionBattlegroundBracketsPolicy.h`), anchors 10 / 15 / 20 / 29 / 45 / 59, linear between anchors. An int32 spell
  or healing power read is rounded and saturated. An applied ratio below 1 is invalid and gives a factor of 1 (R is
  above 1 by the gate, and the skipped-spell rule applies exactly 1). Outside the measured levels (own level below 10 or
  lift level above 59) every factor is 1; neither occurs today, as every `PvpDifficulty.dbc` row of the server set
  starts at level 10 or above and a widened range ends at 59 at most (`HighestWidenableLevel`).
- Weapon strikes: `Spell::EffectWeaponDmg` passes the frame's factors (`ActiveStatTerms`, matched with the effect index
  of the last weapon effect, null when nothing matches) to `Unit::CalculateDamage`. With factors, `CalculateDamage`
  takes its live branch (the one normalized strikes already take) and, for a player, calls the non-virtual
  `Player::CalculateMinMaxDamageWithStatTerms`, which holds the former body of `Player::CalculateMinMaxDamage` with
  three multiplications: the weapon damage range of both item damage indices times `F_w`, the attack power (melee) or
  ranged attack power (ranged) times `F_ap` or `F_rap`, and the Starcaller arcane spell power term times `F_sp`. The
  virtual `Player::CalculateMinMaxDamage` forwards with default-constructed (all 1) factors. Not multiplied: weapon
  damage that a form overriding the attack speed replaces with `level x 0.85 / 1.25 x speed`
  (`IsAttackSpeedOverridenShapeShift`, `SpellShapeshiftForm.dbc` attack speed above 0; in the server set Cat, Bear,
  Dire Bear, Aspect of Hethiss, Aspect of Shadra, Mechsuit: Shredder (melee only), Rotweaver Form, Vizier Form, Gift
  of the Unrepentant, BG Transform and Baby Murloc Form, not the Venomancer Stalker and Scorpid forms), the base
  damage of a disarmed main hand, and the ammunition damage per second that
  `UsesProjectileAmmo` classes (stock classes only) add to a ranged weapon; the attack power part of these hits is
  still multiplied.
  The flat spell power read of `MeleeDamageBonusDone` (an `ASCENSION_SPELL_POWER_COEFFICIENT_FLAT` aura, such as Cinder
  and Ashes on Purifier's Edge) carries `F_sp` through the frame of the weapon effect.
- Auto-attacks stay out (decision of the lever, a later lever): melee swings call `CalculateDamage` without factors,
  and ranged auto-attacks are spells with weapon effects that the `SPELL_ATTR2_AUTO_REPEAT` gate keeps inactive. The
  attribute marks the spells the engine repeats on the ranged attack timer (`Spell::m_autoRepeat`); of the 32 Spell.dbc
  rows carrying it, the ones CoA classes are granted are Auto Shot 75 (4 classes) and Wand 5019 (13 classes). Shoot
  3018 and Throw 2764 (13 classes each, `AscensionCustomClassData.h`) do not carry it: the player casts each one, so
  they are weapon strikes and in scope. On-next-swing spells (`SPELL_ATTR0_ON_NEXT_SWING*`) replace a swing with an
  ability the player chose, and are in scope too.
- Flat points of ranked weapon effects (`WEAPON_DAMAGE`, `WEAPON_DAMAGE_NOSCHOOL`, `NORMALIZED_WEAPON_DMG`) of a spell
  that is not a ranged auto-attack: with the key on, `RankCatchUpBasePoints` rebases them like lever 1 rebases
  `SCHOOL_DAMAGE` and `HEAL` (same chains, `K`, gates and exclusions), in both directions whatever the lever-1 keys say
  (`RankCatchUpEffectDirections`). As for lever 1 the rebase does not depend on the target. A flat value another spell
  passes as custom base points (Purifier's Edge's trigger effects) is never rebased, as for lever 1;
  `WEAPON_PERCENT_DAMAGE` is a percentage and is not rebased.
- Skipped-spell rule (owner decisions of 2026-11-30): the gate classifies why the output ratio skips the effect
  (`CatchUpSkipReasonOf`, `AscensionBattlegroundCombat.cpp`; `SpellSkipsCatchUp` is now `reason != None`, with the same
  checks, the former percent-or-full-heal check split in two, so the output ratio and the lever-1 rank rebase skip
  exactly the spells they skipped before) and `AscensionBattlegroundBracketsPolicy::StatTermAppliedRatio` maps the
  reason to `R_applied`:
  - `None` (not skipped): R.
  - `PercentHealthHeal`, the heal channel of a spell with a `HEAL_PCT` effect and none of the reasons below: 1, so a
    stat term of its `HEAL` effect gets `F = G` and lands at the lift-level value; the percent part (`HEAL_PCT` is not
    a qualifying effect) and the flat points (lever 1 skips the spell, and the flat per-level points of skipped spells
    are a later lever) are unchanged. The skip keeps R off the percent part, and with it off the whole spell, so
    without this rule nothing brings the stat term of such a heal to the top.
  - Neutral (inactive entry, own-level terms), each for its reason: `ExplicitChannel`, the explicit
    `BattlegroundCatchUpSkipForSpell` list, which holds spells left out of R on purpose (the seven Templar spells of
    #13884, Divine Fury, Templar Rituals, Norgannon's Wrath, Eternal Blessing, Chakra of Light, Libram of Grace and
    Mending Ward, stay neutral by owner decision); `InheritedAmount` (`AscensionInheritsResolvedAmount`), whose amount
    is a parent's resolved amount whose own terms were already factored; `Leech`, `PeriodicDamagePercent` and
    `MaxHealthHeal` (`HEAL_MAX_HEALTH` or an `OBS_MOD_HEALTH` aura), which the owner decision (percent heals next to a
    stat-scaled heal) does not name. A spell with several reasons takes the first one in that check order, so the rule
    applies only when `HEAL_PCT` is the sole reason.
  Spells the rule reaches, from the runtime effects: the server's Spell.dbc (sha256 `4e4ed9ba...cfa7`) has eight rows
  with a `HEAL` effect whose only skip reason is a percent or full heal (no `spell_dbc` row of the world database has a
  `HEAL` effect, and no load-time hook adds a `HEAL_PCT` effect next to a `HEAL` one); two are `HEAL_MAX_HEALTH` (Full
  Heal 43978, 43979, creature spells). Of the six `HEAL_PCT` rows, Solar Prayer 806479 (Sun Cleric) and the Transfer
  Life heal 801545 (Necromancer, cast by the Necromancer on each tick of the 801530 channel, its amount built in its own
  frame) move with the key on. Desecrate 680519 (Witch Hunter) loses its `HEAL_PCT` effect at load
  (`AscensionWitchHunterCompletion.cpp` clears effect 0), so it is not skipped at all: R scales it and its terms already
  get `G / R`. Overcharge: Restorative Beacon 560710 (Tinker) is cast by the beacon device (`Cast(device, ally,
  560710)`), a creature, so its frame is never active, before or after the Tinker hook is converted. Blood Feast 706608
  (Bloodmage, "Restores $s1% health.") and Soul Gorge 1161373 (family 5, "Instantly restores ${$m1*$<scalingbp>} life.")
  open an active entry with no stat read: their `HEAL` effect has no coefficient row, a DBC bonus multiplier of 0 and no
  `spell_bonus_data` row; Blood Feast has no family flags and no `SpellAffect.dbc` row, so no spell modifier reaches its
  coefficient, and Soul Gorge has damage class none, so the native heal bonus returns before any coefficient. Their
  amounts are unchanged, so they are accepted as they are, without a list of excluded ids.

Inherited lines added: `Spell.cpp` (the include and the scope line in `HandleEffects`, above the inherited comment of
`CalculateSpellDamage`), `Unit.cpp`
`SpellDamageBonusDone` (the spell power part saved before the school selection and replaced by the accessor's value
after the 84867 case; the attack power read wrapped), `SpellHealingBonusDone` (the healing power read and the attack
power read wrapped), `MeleeDamageBonusDone` (the flat spell power read wrapped), `Unit::CalculateDamage` (the trailing
parameter, the branch condition and the player call of the explicit overload), `Unit.h` (a forward declaration of
`StatTermFactors` and the parameter), `Player.h` (the overload's declaration), `StatSystem.cpp` (the policy include, the
forwarding body of `Player::CalculateMinMaxDamage`, the overload's signature on the former body, the attack power
factor selection and the three multiplications), `SpellEffects.cpp` (the factors passed in `EffectWeaponDmg`). No
getter body changes.

### Table provenance

Generated by `build_budgets.py` (plan folder of the lever) from the geared read-backs of run `2026-11-29-prod-geared`
(`readback-geared.tsv`, rows whose level equals the fixture level and is an anchor) and from `gear-fixture.json`
(the Squidbots-rule gear estimate, rare variant). The generator and its inputs live in the lever's gitignored plan
folder, not in the repository: the values below are what the tables hold, and the table names the specs each median
comes from. Every stat table uses one provenance, the read-back ("actual") column, because attack power has no other.

| Table | 10 / 15 / 20 / 29 / 45 / 59 | Source |
|---|---|---|
| Spell power, healing power | 19 / 45.5 / 67.5 / 102.5 / 255 / 388 | `spell_power` read-back, median of Necromancer Death, Sun Cleric Piety and Blessings, Cultist Heretic, Witch Doctor Voodoo and Brewing (four specs at 10) |
| Attack power, ranged attack power | 75 / 122.5 / 168.5 / 250 / 383.5 / 700.5 | `attack_power` read-back, median of Templar Crusader and Witch Hunter Boltslinger |
| Weapon damage per second | 9.79 / 14 / 23.12 / 28.86 / 41.9 / 47.6 | main hand `dps` of the rare fixture, median of Templar Crusader, Templar Zealot, Witch Hunter Black Knight |

The weapon damage table comes from main hands and is applied to ranged weapons as well (Darkslayer, Shoot).
Ranged attack power shares the melee table. The measured ranged read-backs grow faster: Boltslinger 58 / 103 / 148 /
207 / 339 / 665 and Crusader 48 / 80 / 102 / 167 / 276 / 542 (median 53 / 91.5 / 125 / 187 / 307.5 / 603.5, growth
10 to 59 of 11.4 against 9.3 for the melee table). The tables are in-sample: they come from the specs they were
checked on, and their accuracy for other classes and specializations is unknown.

## Consequences

- With the key off every entry is inactive and every accessor returns its input, so the arithmetic is today's.
  `EffectWeaponDmg` then passes no factors, so `CalculateDamage` takes the same branch as before, and every weapon
  damage computation multiplies by factors of exactly 1, which leaves each value bit for bit unchanged (each factor
  multiplies a getter result before any other operation, so a fused multiply-add sees the same exact product).
- Nothing a unit stores reads a scaled value, by construction: the getters are unchanged, so stat updates, maximum
  health and mana, stored attack power and weapon damage, aura amounts, pet stats and script snapshots read live values
  whatever runs inside a handler. A factor reaches a number only through an accessor, and accessors are called only
  where an amount is built. Weapon damage: `UpdateDamagePhysical` and every other storer call the virtual
  `CalculateMinMaxDamage`, whose player override passes constant neutral factors and never reads the context; only
  `CalculateDamage` with explicit factors reaches the overload, and `CalculateDamage` returns a rolled amount without
  storing anything; only `EffectWeaponDmg` passes factors. Melee auto-attacks call `CalculateDamage` without factors,
  and ranged auto-attacks never open an active frame. Aura effects never match given the aura's own effect index (an
  aura effect index is never one of the qualifying effect types), a nested cast pushes its own entry and a different
  spell never matches, so nested and triggered casts, periodic ticks, auto-attacks and pets read live terms.
- Known exception: stock `SpellAuraEffects.cpp` computes a `SPELL_AURA_DAMAGE_SHIELD` amount with effect index 0
  instead of the aura's own. That amount would carry the factors only if it were computed while the same caster's
  frame for the same spell, with effect 0 qualifying, is on top (a nested cast of the same spell, or a recalculation
  inside its handler). No such spell was found; the call stays as it is because its index also selects the
  coefficient with the key off. The same holds for any same-spell recursion that computes a qualifying effect outside
  its own frame while the outer frame is open.
- An amount a script derives inside the frame from the factored amount carries F: it lands at the top's term where R
  also scales its channel, and at `G / R` of it where R does not (a resource, an absorb). The converted hooks read
  another coefficient-row spell's value (`Amount`) inside a frame for Divine Trample 527269, the damage of the Templar's
  Divine Charge (527270 effect 2), and for Chakra of Light 803160 (803159 or 803844 effect 0). For Divine Trample the
  Templar hook keys the reader of the 527270 row on the 527269 frame while that amount is computed (a `thread_local`
  in `AscensionTemplarContracts.cpp`), so its terms get the factors of the tick. Chakra of Light keeps own-level terms,
  as a different spell never matches; it is on the explicit skip list, so its frame is inactive anyway. The Starcaller's
  Starfire Shot reads Starfire Shot 801977 effect 0, which has no coefficient row.
- Reach at this revision: the spell power, healing power and attack power bonuses of the server's damage and heal bonus
  calculation (`SpellDamageBonusDone`, `SpellHealingBonusDone`, the flat spell power of `MeleeDamageBonusDone`), and the
  stat reads of those `ModifySpellEffectBaseValue` hooks that feed a direct damage, direct heal or weapon effect the
  player casts (the reads left live are listed below). Finished classes: the coefficient tables of the Necromancer,
  Witch Hunter, Templar (with Divine Trample), Witch Doctor, Sun Cleric, Cultist and Felsworn (with the Felsworn
  `Shadowflame` helper), the Sun Cleric Horusath Blast attack power talent term, Justice fire spell power difference and
  Devotion bonus (`AscensionSunClericDevotion.cpp`), the Felsworn Ruin spell power and Agility talent terms, and the
  Primalist Seismic Smash and Mountain Fury terms. Other classes: the coefficient tables of the Pyromancer, Starcaller,
  Tinker, Venomancer (with an ally's Envenomed Jet, read through `StatTermSpellPower` and `StatTermAttackPower` on the
  ally) and Knight of Xoroth, the Barbarian Throw Weapon Agility, Ancestral Strike and Crush Strength and Shattered
  Spear ranged attack power terms, the Bloodmage Spirit, Stamina and Agility terms of its `HEAL` and Shadow Strength
  effects, the Chronomancer Singularity Core spell power and ranged attack power terms, the Guardian Spiked
  Reinforcement Stamina term and the Ranger Quick-Witted attack power term. The weapon damage of weapon strikes with its
  attack power part, and the flat points of ranked weapon effects.
  Spells cast by a summoned unit or device never open an active frame (the caster is not a player, or the original
  caster differs), so their terms keep own-level values even where the read is converted: the Primalist's Lesser
  Spirit Charge 572830 (cast only by the spirit, `AscensionPrimalistLifeSpirit.cpp`; its two reads are converted but
  inert), the Runemaster's Rift Explosion 707466 (triggered on the rift clone by the 707465 aura, left unconverted), the
  Tinker's Overcharge: Restorative Beacon 560710 (cast by the beacon) and the Tinker, Venomancer and Knight of Xoroth
  table rows cast by a summon. Also kept at own-level terms: the Witch Hunter bonuses computed outside its table
  (Heartseeking bounty, Shadow Rage, the tonic heal), stat terms computed by individual spell handlers or scripts
  (`spell_bonus` terms of stock family handlers in `EffectWeaponDmg`, the weapon-based amount of the Ascension health
  percent damage effect with misc value 1), a flat value passed as custom base points and spells cast on behalf of
  another unit.
  The target may be a player or a unit a player controls (pet, guardian, totem) of the same battleground, as for R.
- Intended configuration (owner decision of 2026-11-30): the key is meant to be enabled with
  `CoA.Battleground.WideBrackets.ClassTuning.FollowLiftLevel` on. Measured on the production geared protocol (lift to
  59, own levels 10 / 15 / 20 / 29 / 45, lever 1 on), a lifted Sun Cleric's Solar Prayer heals 0.995 / 1.003 / 1.002 /
  1.005 / 0.998 of the top player's heal with both keys on, and 1.229 / 1.208 / 1.186 / 1.153 / 1.059 with this key on
  and `FollowLiftLevel` off.
- The Witch Hunter hook's Stamina reads for Noctis Protection 681099 and Gaze of the Black Knight 802138 effect 2 feed
  absorb auras and stay live; Noctis Blade's parry rating term stays live (combat ratings are out of scope).
- Reads left unconverted in the class hooks, each with its reason: values that are not one of the four stat terms
  (Sun Cleric Dawnbreak, Guardian Ram and Knight of Xoroth Shieldgore block value, Felsworn Hateforged Barrier maximum
  health, Starcaller maximum mana, Templar Mending Ward parry rating, Guardian and Knight of Xoroth defense and block
  ratings, Bloodmage Bloodmoon Strength dodge rating); reads that only feed effects that never open an active frame
  (Felsworn Manaburn 805248 power burn, Spellbreak 804809 power drain, Fel Scales 500531 resistance aura; Primalist Rock
  Barrier 503630 armor aura, Neptulon's Wrath 807467 and Stormbringer Surge of Might 520083 trigger values; Barbarian
  Born in Blood 560521 periodic heal, Puncture Wound 804143 periodic damage, Mak'gora 801753 / 803908 heal absorb;
  Bloodmage Heartbreak, Darkfallen Lament 630874 and Enraging Wound 560589 health leech; Guardian Resilient
  Constitution 707140 maximum health aura and Reverberations 520651 proc aura; Starcaller Pulverizing 805436 spell
  modifier; Knight of Xoroth Black Shield 805680 absorb; Reaper Spectral Warden absorb and Soul Splinter periodic
  damage; Runemaster Riftblade mana and Fracture power burn); the owner's attack power read for a pet's bleed
  (Primalist Rexxar's Might, Primal Shred) and for a summon's cast (Runemaster Rift Explosion). A coefficient-table
  read whose row is an aura effect (periodic damage, absorb) is converted with its table but never matches, as an aura
  effect index never opens an active frame.
- The int32 rounding of a scaled spell power read moves a term by at most half a point of spell power.
- With factors, a physical strike that is neither normalized nor item-masked computes its weapon damage live instead of
  reading the stored fields; both are the same computation with current stats.
- Later levers: single-rank spells with per-level points (Burrow Bolt's base) and the flat per-level points of skipped
  spells (Solar Prayer's 100 + 1 per level above 10); auto-attacks, melee and ranged; weapon damage replaced by a form,
  the disarmed base damage and ammunition damage.
- Covered by `battleground-stat-term-parity-{spell-power,attack-power}-{off,on}` (class coefficient hooks: Necromancer
  Lichfrost spell power, raised, with a hit on a creature outside the battleground unchanged; Witch Hunter Burrow Bolt
  attack power, raised at level 10 and lowered at level 20, with the effect value read outside the battleground
  unchanged), by `battleground-stat-term-parity-native-{damage,heal,ranged-attack-power}-{off,on}` (native sites:
  Runemaster Primordial Blast spell power and melee attack power in `SpellDamageBonusDone`, Bloodmage Sanguine Mend
  healing power and attack power in `SpellHealingBonusDone` on a teammate, with the Spirit term of the converted
  Bloodmage hook, Barbarian Guts Spilled ranged attack power),
  each with the top player unchanged, stored stats equal before and after the casts and windows that exclude a missing,
  inverted or doubled factor, and by the `battleground_brackets` harness checks of the tables, factors, neutral edges
  and context stack, by `battleground-stat-term-parity-weapon-{melee,spell-power,ranged}-{off,on}` (Witch Hunter weapon
  strikes: Smite Evil with a fixed-damage weapon for the weapon factor, the flat rebase and the attack power of the
  normalized weapon damage, with the auto-attacks of the same lifted player equal in both states; Purifier's Edge with
  Cinder and Ashes for the flat spell power of `MeleeDamageBonusDone`; Darkslayer, a ranged normalized weapon percent
  strike, for the ranged attack power), each with the top player unchanged, the stored weapon damage, attack power and
  stats equal before and after the casts and equal to the unscaled character-sheet value, and windows that exclude a
  missing, inverted or doubled factor, and by the harness checks of the per-effect rebase directions and the neutral
  factors, and by `battleground-stat-term-parity-ranged-attacks-{off,on}` (lifted Witch Hunter Auto Shot and Witch
  Doctor Wand hits within the same per-hit window in both states, outside the window the factors would give; Witch
  Doctor Shoot, a non-normalized physical `WEAPON_DAMAGE` strike, factored through the live branch of
  `CalculateDamage` with the key on), by `battleground-stat-term-parity-classes-{off,on}` (one converted hook per
  finished class whose body this revision converts, lifted at level 20 against a level-29 player: Templar Vindication
  attack power and spell power, Witch Doctor Hexfire spell power and Spirit, Cultist Horrorbolt Shadow spell power,
  Felsworn Fel Fireball through `Shadowflame`, Sun Cleric Horusath Blast Holy spell power, Primalist Seismic Smash
  attack power and Stamina; windows that exclude a missing, inverted or doubled factor and stored stats equal before
  and after the casts) by `battleground-stat-term-parity-skipped-neutral-{off,on}` (Templar Divine Fury, on the
  explicit damage skip list: each hit lands in the same window with the key off and on, outside the windows of
  `F = G / R` and `F = G`), and by `battleground-stat-term-parity-skipped-{off,on}` (Sun Cleric Solar Prayer on itself
  and the Transfer Life heal of two Necromancers on their minions, the difference of their totals isolating the stat
  term from the minion's percent part, both with `F = G`; Witch Hunter Desecrate, scaled by R at runtime, with
  `G / R`; windows that exclude a missing, inverted or doubled factor, `G / R` where `G` is due and `G` where `G / R`
  is due; reads equal before and after the casts).
  `battleground-stat-term-parity-terms-{off,on}` adds Divine Trample (its window excludes a missing attack power or
  spell power factor) and, with item stat auras raising Spirit, Stamina and Fire spell power, separate windows for the
  Witch Doctor Spirit factor, the Primalist Stamina factor and the school choice of Hexfire (Fire over Nature) and of
  the Felsworn `Shadowflame` helper (Fire over Shadow), each excluding the window of a missing factor or the other
  school. `battleground-stat-term-parity-unfinished-classes-{a,b}-{off,on}` cover one converted read per other class
  that a player-cast spell reaches (Barbarian Shattered Spear ranged attack power, Bloodmage Vitality for Later Spirit,
  Ranger Quick-Witted attack power, Pyromancer Flare Bolt, Tinker Bomb Toss spell power and ranged attack power,
  Starcaller Starcall, Knight of Xoroth Chainwhip spell power and attack power, Venomancer Venom Bolt), and a hook
  `HealingPower` read (Sun Cleric Illumination on itself), with the same window rules.
  Purifier's Edge 803357 has Spell.dbc school mask Physical + Fire, which the
  stock load rule of `SpellMgr::LoadSpellInfoCustomAttributes` reduces to Fire (a Physical bit mixed with a magic
  school is removed): its hits take no armor and read Fire spell power, both asserted. Not driven by a scenario: a
  form-replaced or disarmed weapon damage, the Starcaller arcane term of weapon damage, the weapon factor `F_w` apart
  from the fixed-damage sword of Smite Evil (the other windows cover the weapon roll), the Chronomancer Singularity Core
  terms (a proc-triggered normalized weapon strike whose window would need a ranged weapon model), and the Guardian
  Spiked Reinforcement Stamina term (off 555 against 549 derived, while the on/off ratio 0.846 matches the factor's
  0.848; the probable cause, not fully recomputed, is the native attack power coefficient 0.06 of its
  `spell_bonus_data` row 803131, which the derivation omits: 549 x (762 + 0.06 x 140) / 762 = 555 with the probe's
  effect value 762 and attack power 140).
  Barbarian Ancestral Strike and Bloodmage Shadow Strength were replaced by Shattered Spear and Vitality for Later in
  the other-class scenarios because their hits exceed the plain derivation, by x2.71 and x1.19. Neither is a doubled
  factor: Ancestral Strike also carries the native attack power coefficient 0.4 of its rank head's `spell_bonus_data`
  row 801576 and the Barbarian "Slower Weapons" multiplier (weapon delay / 2700, `AscensionBarbarianCompletion.cpp`);
  Shadow Strength carries an extra term of about 0.1 x attack power, most likely an attack power coefficient spell
  modifier whose source aura was not identified.

## Measured result

Production-like measurement at the head that added the persistence scenarios, three states, one run per state, on the
estimated levelling-gear fixture (a replay of the Squidbots gearing rule on this server's item data, not validated
against real levelling gear); lift to 59, own levels 10 to 45, 82 rows (class, spell, own level), ratio of the lifted
player's output to the top player's. Counts are below 0.90 / within 0.90-1.10 / above 1.10; the 72-row subset leaves
out Void Shield and Solar Prayer.

| State | 82 rows | 72-row subset |
|---|---|---|
| all keys off | 7 / 34 / 41 | 7 / 29 / 36 |
| levers 1 and 2 | 9 / 51 / 22 | 5 / 50 / 17 |
| levers 1, 2 and 3 | 3 / 71 / 8 | 3 / 66 / 3 |

Solar Prayer at own levels 10 / 15 / 20 / 29 / 45 moves from 0.736 / 0.757 / 0.775 / 0.804 / 0.910 (levers 1 and 2)
to 0.995 / 0.998 / 1.002 / 1.005 / 0.998 (levers 1, 2 and 3). Rows still outside 0.90-1.10 with all three levers:

- Void Shield (Cultist) 10 / 15 / 20 / 29 / 45, 1.599 / 1.480 / 1.382 / 1.265 / 1.135: an absorb, which this lever
  does not cover.
- Burrow Bolt (Witch Hunter) 10 (0.783) and 20 (1.157): a single-rank spell with per-level points whose base points
  keep the own-level value (a later lever).
- Noctis Blade (Witch Hunter) 20 (1.111) and 29 (1.151): the shared attack power and weapon tables grow faster than
  this tank kit's own stats (it scales with parry rating, which is not modelled).
- Dawnsear (Sun Cleric) 11 (0.851) and Argent Blade (Templar) 13 (0.838): the level-11 and level-13 arms wear the
  level-10 gear fixture while the tables interpolate for their own level, a measurement artefact.

Within the band but not explained: Witch Doctor Hexfire 29 moves from 1.062 to 0.912, 0.051 below the arithmetic
prediction 0.963 and beyond its statistical bound 0.036. A change of the tooltip's spell power branch (Fire over Nature)
under scaled reads is a hypothesis, not checked.

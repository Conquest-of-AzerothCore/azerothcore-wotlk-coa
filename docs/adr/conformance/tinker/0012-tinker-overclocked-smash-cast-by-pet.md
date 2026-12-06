# 0012. Tinker Overclocked Smash is cast by the pet, like Hardwired Haymaker

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-10-1 (fix note F-tk-10); owner ruling Q-tk-6 B (2026-12-06)

## Context

Overclocked Machine 806757 (Tinker claim 417): "Additionally, your pet will trigger Overclocked Smash every
$806778t1 sec." 806757 Effect[2] (TRIGGER_SPELL, TARGET_UNIT_PET) puts 806778 on the pet with the player as caster;
806778 Effect[0] is aura 23 PERIODIC_TRIGGER_SPELL, amplitude 5000, trigger 806782. 806782 Effect[0] is school damage,
BasePoints 473 + 1..26 + RealPointsPerLevel 1.0 x (level - 58), target SRC_CASTER plus SRC_AREA_ENEMY
(Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba).

The stock periodic trigger cast 806782 from the pet with the aura as `triggeredByAura`, and `Unit::CastSpell` then
sets the original caster to the aura's caster, the player (`Unit.cpp:1631-1634`). Lot N3 measured the result: 4 hits
credited to the player, none to the pet, 381..400 damage (0.8 of the tooltip: the player's class aura 887016).
Hardwired Haymaker 806781, the other half of the talent, is cast by the pet itself (`AscensionTinkerEvents.cpp:77-79`)
and measured 1.2 x its tooltip (the pet's 806757 Effect[0] +20%). The owner ruled (Q-tk-6 B) that Smash is cast by the
pet as Haymaker is.

Step 0 on the unchanged build (two runs): 4 hits of 806782 credited to the player, 0 to the pet, player-credited
non-critical hits 381..399. The harness cannot read the pet's level or spell power; both are read through the amounts
after the change (below).

## Options

- Make the pet the caster of 806778: edits the contract on 806757 Effect[2] and 806778's target, and the duration
  sync and removal keyed on the player's GUID (`AscensionTinkerAuras.cpp`); same result, more edits.
- Bind 806778 to `aura_ascension_tinker_lifecycle`, whose periodic hook casts 806782 from the pet without an original
  caster.

## Decision

`spell_script_names` binds 806778 to `aura_ascension_tinker_lifecycle`
(`rev_20261206_11_tinker_overclocked_smash_pet_caster.sql`), and the hook's `Tick` replaces the default tick of
806778 Effect[0] with `Cast(pet, pet, 806782)`. The binding changes nothing else: the lifecycle apply and remove hooks
are gated on spell ids. No `spell_bonus_data` row: the amounts below show the pet adds no spell power.

Regression (class file, claim 417), ok in both runs after the change:
- `smash_count`: casts of 806782 by the pet, 0 -> 4 (`spell_go_count`, 4 in each of 11 scenarios). Hits are not
  counted: the damage-credited count read 3 instead of 4 in 5 of 21 scenarios on the same tree, so a count of 4
  hits would be a coin flip. The cause of the missing hit is not proven (the pet rolling its own spell hit is the
  candidate; the harness has no spell-miss read).
- `smash_hits`: hits credited to the pet on the dummy, 0 -> 1..4 (4 in both final runs).
- `smash_count_player`: hits credited to the player, 0 -> 0 (control).
- `smash_min` / `smash_max`: non-critical hits credited to the pet inside 571..601 (read 574..598). The arithmetic:
  1.2 x (473 + 1..26 + 2 x 1.0) = 571.2..601.2 truncated, no 887016. Value link `806757 effect_value 806782e0 #4`
  to both labels.

## Consequences

- Overclocked Smash at level 60 rises from 381..400 to 571..601 and counts for the pet, as Hardwired Haymaker does.
- The player's class aura 887016 no longer scales Smash.
- The binding row is part of the ruled server change; the PR needs the maintainer's `sql-change-authorized` label.

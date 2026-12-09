# 0020. Pyromancer Spirit of the Phoenix casts its rebirth once the form's immunity is gone

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2f-1 (lot W3 fix note 92126 / 573220, claim 3)

## Context

Spirit of the Phoenix 92126 and its form 573220 read "At the end of the duration, you will be reborn." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) 573220 lasts 15 s and has three effects: 0 aura 137 (Spirit +100%),
1 aura 56 (transform) and 2 aura 39 (school immunity, MiscValue 127). Its AttributesEx holds
`SPELL_ATTR1_IMMUNITY_TO_HOSTILE_AND_FRIENDLY_EFFECTS`, so the immunity also refuses friendly spells. The rebirth
573231 heals 50% of maximum health (effect 136, BasePoints 49) and energizes 50% of maximum power (effect 137,
BasePoints 49); its school mask is 1.

The lifecycle script cast 573231 from the after-remove hook of the form's first effect. The engine removes the
effects in index order and runs each effect's after-remove hook right after that effect's own handler, so effect 2's
immunity was still applied: `Unit::SpellHitResult` found the caster immune to 573231 and the rebirth restored
nothing. Lot W3 measured it twice: the cast happens, health stays at 1 after a lethal hit and at 1000 when a fixture
form expires. Live (46 ends of 573220 by 3 players, 2026-07-12 to 2026-08-31) shows the SPELL_ENERGIZE and SPELL_HEAL
of 573231 after every end.

## Options

- Cast 573231 from the after-remove hook of the form's last effect (index 2), which runs after the immunity handler.
- Add `SPELL_ATTR2_NO_SCHOOL_IMMUNITIES` to 573231 or remove the friendly-immunity attribute from 573220 in the class
  contract. Both change DBC data that live shows working as it is.

## Decision

The rebirth is cast from the removal of the form's last effect, with the conditions it had: the form expired and the
Pyromancer is alive. No attribute changes.

Regression: `scenarios/pyromancer-spirit-of-the-phoenix-rebirth.json`, level 60, regeneration off. A lethal hit at
10 of 100000 health and 100 mana leaves the caster transformed at 1 health; after the 15 s the caster is alive,
573231 is cast once and health and mana each rise by half their maximum. A form set by fixture at 1000 health ends
with the same rebirth.

## Consequences

- Claim 3 is judged against a rebirth that restores health and mana; lot W3b re-proves `reborn_health` and
  `reborn_from_aura` and adds `reborn_mana`.
- An early removal of 573220 (dispel) still gives no rebirth: live restores health and mana in 4 such windows, an
  observation that W3b measures before any change.
- No engine file and no other class.

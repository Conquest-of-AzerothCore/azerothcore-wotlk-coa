# 0009. Fabric of Time's buff is spent by the first Aeon

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-1e-3 H2-2 (confirmed defect, lane F14, no owner card)

## Context

Fabric of Time (`572361` Rank 5, `572378` Timeblender; server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) reads "Your next Aeon used within $706774d will
trigger with no cooldown (or cost)", and its buff `706774` reads "Your next Aeon incurs no cooldown and is free of
cost." `706774` is two aura 108 modifiers (EffectMiscValue 11 cooldown and 14 cost, BasePoints -101, class mask word1
64 = the four Aeons `806290`-`806293`) with DurationIndex 31 (8000 ms), ProcFlags 0 and ProcCharges 0, and no
`spell_proc` row. Nothing removed it, so every Aeon inside the 8 s was free: lot H2 read a second Aeon 1600 ms after
the first with cooldown 0 (control 4494 of 5000 ms).

Live (mentor's read of `706774` in logs 94, 98, 99, 109, 149, 183, 192, 193, 224 and 260; 119 windows on its owner):
35 windows contain an Aeon applied by the same player and all 35 end within 0.05 s of that Aeon; none contains two
Aeons; 79 windows without an Aeon run to expiry (5 end early without one, not explained). Example: log 98 line 97528,
buff applied, Aeon and buff removal 2.49 s later.

## Options

- An explicit removal of `706774` in the class cast hook after an Aeon. Not needed: the charge route below spends
  it for the same Aeon.
- One charge on `706774` in the class contract, as the class already does for Ideal Time `807210` and Converge the
  Infinite `520840` (`AscensionChronomancerTalents.cpp`) and Endless Sands `806728`. Chosen. With charges, the cost
  modifier (read in `Spell::prepare`) and the cooldown modifier (read in `Spell::SendSpellCooldown`) register the
  aura in the Aeon's `Spell::m_appliedMods`, and `Player::RemoveSpellMods` in `Spell::finish` drops one charge per
  aura, after both were applied; `Aura::DropCharge` removes the buff at 0. The buff has no `spell_proc` row, so the
  proc path never spends the charge.

## Decision

`ApplyTimeContracts` sets `ProcCharges = 1` on `706774`. Nothing else of Fabric of Time changes (its heal, its 8 s,
Timeblender's two spell charges).

## Consequences

- Regression `chronomancer-fabric-of-time-first-aeon-spends-buff`: the buff holds one charge; the first Aeon has no
  cooldown and costs nothing, the buff is gone after it, and a second Aeon 1600 ms later has its 5000 ms cooldown
  (4494 ms read 500 ms after) and costs 165 mana (12 % of base mana 1376); the same with Timeblender, whose own
  second charge stays; an unused buff lasts its 8 s.
- Lot H2's `572378 one_aeon` turns ok; `572361 aeon_free` is unchanged. Claims 75 and 348.

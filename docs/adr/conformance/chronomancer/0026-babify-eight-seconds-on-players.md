# 0026. Babify and Mass Babify last 8 sec on players

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-9 (confirmed by text, lane F22, measure first, class files first)

## Context

Babify `804461` says "Transform the enemy into a baby, preventing it from acting for $520499d (8 sec vs players)"
and Mass Babify `520855` "preventing them from acting for $d (8 sec vs players)" (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`). Babify casts `520499` 300 ms after its
1500 ms cast; `520499` and `520855` both have DurationIndex 64 = 40000 ms and Mechanic 17 (polymorph).

The engine limits a player's crowd-control duration per diminishing group before diminishing returns
(`GetDiminishingReturnsLimitDuration`, `SpellMgr.cpp`): polymorph falls in `DIMINISHING_DISORIENT`, which is limited,
and neither spell has an 8 s line, so both reach the default 10000 ms. Lane LC step 1 measured it on the build before
this change (PvP-flagged enemy player, two runs each): both auras held 9500 ms into the aura and gone at 10500 ms;
held at 7500 ms and still held at 8500 ms, against the text. Lot C1's "40 sec" was not measured.

## Options

- One id-guarded line per spell in the engine list. Not chosen: M-2-9 asks for the class files first.
- The class `AllSpellScript::OnCalcMaxDuration` hook (precedents: Ripple in this class, Felsworn's 8 s player
  limits). `Aura::CalcMaxDuration` runs it before `Spell` applies the diminishing limit and level, so the cap is the
  duration before diminishing returns. Chosen.

## Decision

- `chronomancer_control_effects::OnCalcMaxDuration` caps `520855` and `520499` at 8000 ms when the aura's owner is a
  player. Creatures keep the DBC 40000 ms.
- Diminishing returns then apply to the 8000 ms as for any other control effect.

## Consequences

- `520855 player_held` and the new `804461 player_held` read the aura held 7500 ms into the aura and gone at
  8500 ms. Lot C1's `520855 player_held` read 7000 ms and 8800 ms after the cast command, which with the 1000 ms
  cast is 6000 and 7800 ms into the aura: its expiry read sat inside 8 s, an incorrect test. It now uses the same
  timing as the Babify entry, with game-time windows.
- `520855 dummy_held` (creature, 8800 ms) and the other Babify entries are unchanged.
- Recorded, not changed: a player-controlled pet is not a player owner and keeps the engine limit; a duration spell
  modifier would apply after the cap (none is known for Babify in the class file).
- Claims 53 and 285 (audit index).

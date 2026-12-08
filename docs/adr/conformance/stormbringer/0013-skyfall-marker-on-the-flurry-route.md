# 0013. Skyfall's marker strikes on the Air Elemental's next damage

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-13 (F-29), confirmed defect, no owner card

## Context

Skyfall 804830 says "Command your Air Elemental, causing its next instance of damage within $807134d to strike an
enemy, dealing ${$807133m1+$807133ppl1+$spa*1} Nature damage and increasing the movement speed of all nearby allies by
$807131s1% for $807131d." In Spell.dbc, 804830 Effect[0] is FORCE_CAST 807134 at the pet; 807134 is aura 42
PROC_TRIGGER_SPELL -> 807133 with ProcFlags 0 and an 8 s duration; 807133 is SCHOOL_DAMAGE plus TRIGGER_SPELL 807131,
an area raid aura of +30% run speed. With ProcFlags 0 and no `spell_proc` row the marker can never proc, and nothing in
`src/` named 807134 or 807133. Lot P (fix note 01) and a reproduction on this branch read the marker still on the pet
after 6 s of pet hits, no strike and an ally speed of 1.0. Flurry 707543 has the same shape (FORCE_CAST of the
marker 807465, aura 42, ProcFlags 0), and the Air Elemental's Invigoration proc 806020 already consumes that marker.

## Options

- A `spell_proc` row for 807134 with a damage-dealt proc mask: SQL outside the authorized Q-sb-3 A file, so it would
  need an owner card (M-13).
- Consume 807134 in the Invigoration proc handler, the route of the Flurry marker.

## Decision

`aura_ascension_air_invigoration::Invigorate` (`AscensionStormbringerPet.cpp`), which runs on each damaging hit of
the owner's Air Elemental, removes the pet's 807134 and has the pet cast 807133 at the victim, after the Flurry
branch. 807133's Effect[1] then casts 807131 from the pet, whose area raid aura reaches the owner's group.

## Consequences

- The next damaging hit of the Air Elemental within 8 s strikes once and speeds the grouped allies by 30%.
- The strike is cast by the pet with its DBC amount; it carries no spell-power term (807133 has no
  EffectBonusMultiplier and no `spell_bonus_data` row). The text's `$spa*1` is a separate item for the Q-sb-3 A
  family. 807133's school is Arcane in the DBC, where 804830's text says Nature: observation only.
- Scenario `stormbringer-skyfall-strike` reads the marker armed and consumed, exactly one strike over 6 s of pet hits,
  the ally at 1.30 run speed and no second strike without a marker; the class file holds lot P's held arms
  `strike_once`, `speed_ally`, `marker_armed` and `marker_consumed`.

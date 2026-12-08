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

## Amendment 2026-12-08: the strike's spell-power term (M-14, F-31)

Measured on this route before the amendment: the strike read 2815 at 0 and no gain at +1000 Arcane spell power on the
owner, so the text's `${$807133m1+$807133ppl1+$spa*1}` lost its `$spa*1` term. The Flurry branch of the same handler
already puts the owner's spell power into its cast value. The Skyfall branch now does the same: the pet casts 807133
with `SPELLVALUE_BASE_POINT0` = 807133 Effect[0] `CalcValue(owner)` (2668 + 15 per level above 59, so 2683 at level
60) + the owner's Arcane spell power x 1 (corrected by ADR 0016: the engine adds the caster's level term to a custom
base point again, so this route counted it twice). A `spell_bonus_data` row would not reach the owner's spell power,
since the pet casts the strike. Measured after it, with Invigoration 680918 held at 10 stacks on the pet and crits
excluded: 3573 at 0 and 30067 at 20000 spell power (slope 1.3247 per point: coefficient 1.0 times the strike's done
multiplier). Correction (M-15, F-33): the base did not move from the pet's level to the owner's. Before this amendment
the strike already started from 2683, the DBC amount at level 60 (2815 / 3143 / 3471 = floor(floor(2683 x (1 + 0.03
n)) x 1.019) for n = 1, 5, 9 Invigoration stacks); after it the level term was counted twice, 2698 (3573 =
floor(floor(2698 x 1.30) x 1.019)). ADR 0016 removes the second term: 3553 at 0 and 30047 at 20000 spell power. Class
file `strike_sp0` / `strike_sp20000` (claim 368) and the spell-power arm of scenario `stormbringer-skyfall-strike`
hold it.

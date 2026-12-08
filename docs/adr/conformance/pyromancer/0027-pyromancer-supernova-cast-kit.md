# 0027. Pyromancer Supernova pulls enemies and wards the channelling caster

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-6 (lot C1 fix note 803546, claims 321 and 326)

## Context

Supernova 803546 reads "Scorch the ground around you, marking the area for `$d`, and pulling all enemies near you.
... While channeling, you are immune to crowd control but cannot move or cancel the effect once begun." The class had
no code for Supernova beyond the coefficient row of 803547; lot C1 measured no pull, a Hammer of Justice stunning the
channelling caster and a caster free to move, twice.

Live, mentor's parse (13 of 13 casts by 2 players, 2026-08-01 to 2026-08-23): the caster gains 803549, 803725 and
807636 0.03 to 0.09 s after the cast and loses the three together when the channel ends (at 4.98 to 5.05 s in 9
casts, earlier in 4); 803726 is cast at the same instant. In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba)
803726 "Grip" triggers 803550 on every enemy within 15 yd, and 803550 is effect 145 (pull towards the caster);
803549 roots the caster and gives grip and fear immunity, 803725 disorient, stun and polymorph immunity, 807636
charm, knockout and sap immunity; the three last 5 s. All four helpers and 803550 carry
`SPELL_ATTR1_IS_SELF_CHANNELED`: a triggered cast of a self-channelled spell with a duration becomes the caster's
current channel (`Spell::prepare`) and would replace the Supernova channel.

## Options

- Cast the helpers from a `spell_script_names` row on 803546: needs SQL, which the lane does not have.
- Cast them from the class `AllSpellScript` when a Pyromancer casts 803546, clear the self-channel attribute of the
  helpers in the class contract, and remove the three auras from the class `UnitScript` when the caster's 803546
  aura is removed.

## Decision

The second option. `ApplyContracts` clears `SPELL_ATTR1_IS_SELF_CHANNELED` on 803726, 803550, 803549, 803725 and
807636 (ids in `AscensionPyromancerData.h`). `OnSpellCast` in `AscensionPyromancerAbilities.cpp` casts 803726 and
the three auras on the caster when the player casts 803546. `OnAuraRemove` in `AscensionPyromancerContracts.cpp`
removes the three auras when the caster's own 803546 aura goes, whatever ends the channel. The channel itself, its
mark and its explosion at 5 s are unchanged.

Regression: `scenarios/pyromancer-supernova-cast-kit.json`, level 60. A dummy 12 yd ahead is within 8 yd of the
caster 1 s after the cast; the three auras are on the caster during the channel and gone after it; the caster is
rooted during the channel only; Hammer of Justice 853 from a creature does not stun the channelling caster, the
channel goes on and the explosion lands at 5 s; a second Hammer of Justice after the channel stuns.

## Consequences

- Claims 321 and 326 are judged against the pull and the wards; lot G1 re-proves `pull`, `cc_immune` and
  `cannot_move` and adds `cannot_cancel` (803546 carries `SPELL_ATTR0_NO_AURA_CANCEL`).
- Observations, not changed: 4 of 13 live channels end before 5 s (cause not read); the 803553 text says the pull
  comes "after 1 sec", live casts 803726 at once.
- No SQL, no engine file and no other class.

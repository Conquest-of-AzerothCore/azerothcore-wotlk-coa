# 0028. Pyromancer Supernova's explosion ignores absorbs, resistances and immunities

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-6 (lot C1 fix note 803546, claim 325)

## Context

Supernova 803546 reads "After `$t3` sec, you deal `${$803547m1+$803547ppl1+$spfi*3}` Fire damage to nearby enemies,
ignoring absorption effects, resistances, and immunities." In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba)
the explosion 803547 carries `SPELL_ATTR0_NO_IMMUNITIES` and `SPELL_ATTR2_NO_SCHOOL_IMMUNITIES` and nothing for
absorbs or resistances. Lot C1 measured the explosion reduced by an absorb and by resistances, twice.

Live, mentor's parse: 29 explosion hits, 0 partly resisted and 0 partly absorbed; on the same targets the same
casters' Cleansing Flames are partly resisted 947 times of 1,945. The class contract already gives the
`AscensionIgnoreAbsorbAndResistance` flag (read by `Unit::CalcAbsorbResist`) to Dragon's Wrath 802173, Pyroclasm's
damage 520826 and Ignis 680370 / 680371.

## Options

- Add 803547 to the `AscensionIgnoreAbsorbAndResistance` line of the class contract.
- Give 803547 `SPELL_ATTR4_NO_CAST_LOG`: skips resistances but keeps absorbs.

## Decision

The first option, one id on an existing line. The immunity part is already in the DBC attributes.

Regression: `scenarios/pyromancer-supernova-ignores-defences.json`, level 60, no spell penetration, crits off. One
Supernova hits three dummies for 1771 at 0 spell power ((2213 + 1) x 0.8, band 1770 to 1772): one under Power Word:
Shield 48066 (nothing absorbed), one under Divine Shield 642, one with 20000 Fire resistance (nothing resisted).
Control: a Flare Bolt on each dummy is absorbed, refused and partly resisted.

## Consequences

- Claim 325 is judged against an explosion that no absorb, resistance or immunity reduces; lot G1 re-proves
  `no_resist`, `through_absorb` and `through_immunity`.
- Observation, not examined: 803547 effects 1 and 2 (aura 232 on fear and root, +35, no duration).
- No text change; no engine file and no other class.

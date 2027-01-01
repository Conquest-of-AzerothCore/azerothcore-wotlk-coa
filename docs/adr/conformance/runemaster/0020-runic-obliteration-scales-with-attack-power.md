# 0020. Runic Obliteration missiles scale with attack power like Primordial Blast

- Status: proposed (contributor ruling of 2027-01-01, for owner review)
- Date: 2027-01-01
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Runic Obliteration `805794` replaces a Primordial Blast and "scales with modifiers to Primordial Blast". Primordial
Blast scales with 66% spell power and 22% attack power. The three Runic Obliteration missiles `807014` have 44% spell
power each and no attack power, as the tooltip says.

## Options

- A: 0.0733 per missile, 22% for the whole cast: the attack power of one Primordial Blast against twice its spell
  power; not chosen.
- B: 0.1467 per missile, 44% for the whole cast: keeps Primordial Blast's one to three proportion; chosen.
- C: 0.22 per missile, 66% for the whole cast; not chosen.

## Decision

- `spell_bonus_data` `807014` keeps 0.44 spell power and gets 0.1467 attack power. This is a balance value, not a DBC
  value.
- The server departs from the tooltip. Client texts are not changed here.

## Consequences

- Runic Obliteration is a Glyphic passive. At 239 attack power a missile deals about 7% more at 500 spell power and 5%
  more at 900.
- The conformance behaviours `805794` `missiles`, `missiles_sp` and `scales` were recorded without attack power and
  need new expected values at the next Runemaster record.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-runic-obliteration-attack-power.json`.

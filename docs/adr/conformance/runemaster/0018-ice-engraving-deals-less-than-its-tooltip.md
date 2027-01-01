# 0018. Ice Engraving uses 34% spell power and 22% attack power

- Status: proposed (contributor ruling of 2027-01-01, for owner review)
- Date: 2027-01-01
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Ice Engraving `653217` is about 40% of Engravement's simulated single-target damage. The contributor asked for
about 5% less Ice damage at item level 64, after the weapon DPS factor of
[0017](0017-engravement-engravings-scale-with-weapon-dps.md), and settled on coefficients that give about 4%.
The tooltip states 36% spell power and 24% attack power, which `spell_bonus_data` followed (ADR 0004, F-14b).

## Options

- A: a flat 0.95 factor in Engravement only: the same cut at every item level; not chosen.
- B: lower both coefficients and keep the base damage: chosen.

## Decision

- `spell_bonus_data` `653217` is 0.34 spell power and 0.22 attack power. These are balance values, not DBC values.
- The base damage (271 at level 60) and the proc chance stay unchanged.
- The server departs from the tooltip. Client texts are not changed here.

## Consequences

Estimated single-target change from the simulated gear's spell power and attack power:

| Specialization | Ice damage, item level 61-64 | 75-78 | 88-95 | Total damage |
|---|---|---|---|---|
| Engravement | -3.9% | -4.2% | -4.5% | -1.5% to -1.9% |
| Glyphic | -2.9% | -3.2% | -3.5% | -0.6% to -0.7% |
| Riftblade | -3.7% | -4.1% | -4.4% | -0.7% to -0.8% |

- All three specializations share the row.
- The conformance behaviour `653266` `payload_hit` was recorded with the tooltip coefficients (8356.5 at 20000 spell
  power) and needs a new expected value (about 7906) at the next Runemaster record.
- Regression: `runemaster-ice-arcane-engraving-scaling` and `runemaster-engraving-weapon-dps`.

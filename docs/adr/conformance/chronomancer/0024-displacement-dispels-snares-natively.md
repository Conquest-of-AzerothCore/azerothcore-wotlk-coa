# 0024. Displacement dispels snares through its own DBC effect

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-10 (confirmed defect, regression of #3930, lane F23, no SQL, no owner card)

## Context

Displacement `806727` says "Displaces a party or raid member and pulls them to you, dispelling root and snare effects
from them." (server `Spell.dbc`, sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`). Its
three effects target `TARGET_UNIT_TARGET_RAID` (57): effect 0 `SPELL_EFFECT_PULL_TOWARDS` (124), effect 1
`SPELL_EFFECT_DISPEL_MECHANIC` (108) mechanic 7 (root), effect 2 `SPELL_EFFECT_DISPEL_MECHANIC` mechanic 11 (snare).
`Spell::EffectDispelMechanic` removes every aura whose `GetAllEffectsMechanicMask` holds the mechanic, so an
effect-level snare (Frostbolt `116`, Hamstring `1715`) is in reach.

#3930 (`4cb2cde773`) read effect 2 as a placeholder, rewrote it to `SPELL_EFFECT_DUMMY` in
`chronomancer_movement_contracts` and added `spell_ascension_displacement` to handle the dummy. No
`spell_script_names` row binds that script in any SQL file of `data/` or `modules/`, nor in the test world database,
so the script never ran and the rewrite only removed the snare dispel. Lot C1 measured it: the pull and the root
dispel work (`pull_root` ok), the snare stays (`pull_snare`, `pull_snare2` alert in both runs).

## Options

- Bind the script with a `spell_script_names` row. Rejected: SQL is not authorised, and the script duplicates what
  the DBC effects already do.
- Remove the rewrite and the unbound script, so the DBC effects run natively. Chosen.

## Decision

- `chronomancer_movement_contracts` no longer touches `806727`.
- `spell_ascension_displacement` and its registration are deleted.

## Consequences

- Lot C1's entries `806727 pull_snare` and `pull_snare2` read the snare gone; `pull_root` and the pull distance are
  unchanged.
- Claim 372 (audit index).

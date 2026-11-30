# 0039. Barbed Quills procs on Wild Strike, Flank and Quills: its spell_proc row follows the later file

- Status: accepted (mentor decision M-r36, section 3; owner goal "SQL allowed for mentor-approved Ranger fixes")
- Date: 2026-11-29

## Context

Barbed Quills `800077` (server Spell.dbc 4e4ed9ba): "Damage dealt by Wild Strike, Flank and Quills will now tear into
enemies, causing them to bleed for $801472o1 Physical damage over $801472d, stacking $801472u times." Its Effect[0] is a
`SPELL_AURA_PROC_TRIGGER_SPELL`; `aura_ascension_ranger_barbed_quills` (`AscensionRangerTalents.cpp`) accepts a damaging
family 27 spell whose `SpellFamilyFlags[1]` holds 256 (Wild Strike), 131072 (Flank) or 4 (Quills).

Two pending files write the `spell_proc` row of `800077`. `rev_1790862132324374664.sql` inserts
`SpellFamilyMask1` 131332 (256 + 131072 + 4), `ProcFlags` 272, `AttributesMask` 2, `DisableEffectsMask` 6.
`rev_20260921_40_ranger_dead_procs.sql` deletes the spell again and inserts a Quills-only row (`SpellFamilyMask1` 4,
`ProcFlags` 256). `UpdateFetcher::PathCompare` orders pending files by file name, and `rev_1790...` sorts before
`rev_20260921...`, so on a database built from scratch the Quills-only row wins. Measured on the effective rows and in
tool18 prove-01 and prove-02: Wild Strike and Flank read no bleed, Quills read one.

## Options

- A. A new pending file, sorting after `rev_20260921_40_ranger_dead_procs.sql`, that deletes `800077` from `spell_proc`
  and inserts the row of `rev_1790862132324374664.sql` byte for byte.
- B. Edit `rev_20260921_40_ranger_dead_procs.sql`. Rejected: the mentor spec (M-r36 section 3.3) asks for a new file.
- C. Change the script to accept the families without the row. Rejected: the proc never reaches the script without the
  row, and the intended row already exists.

## Decision

Option A: `rev_20261129_01_ranger_barbed_quills_proc_row.sql`, copied from lines 4 to 6 of
`rev_1790862132324374664.sql`. No C++ change.

## Consequences

- Wild Strike, Flank and Quills each apply the caster's `801472` bleed (9000 ms, up to 4 stacks).
- `AttributesMask` 2 lets triggered damage proc; the stack cap, the spread and the extension of the existing entries
  must stay as measured.
- Regression: scenario `ranger-barbed-quills-wild-strike-and-flank-apply-the-bleed` and the class file entries
  `bleed_wild_strike`, `bleed_flank` and `bleed_duration` (claim 262).
- The change needs the maintainer's `sql-change-authorized` label.
- Observation, no change: Reaper `301193` has the same file-order override (`rev_1790304941011984869.sql` against
  `rev_20260920_17_*` and `rev_20260926_16_*`).

## References searched

- Combat logs (coa-history spell 801472, mentor read in M-r36): 1964 applications, 3427 doses and 11164 refreshes in
  16 logs. Supporting only; logs do not attribute each application to its trigger.

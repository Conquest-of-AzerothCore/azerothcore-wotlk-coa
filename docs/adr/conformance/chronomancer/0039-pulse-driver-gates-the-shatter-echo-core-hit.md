# 0039. Pulse Driver gates the Singularity Core hit of Shatter Echo

- Status: accepted
- Date: 2026-12-09
- Mentor ruling: M-5-1 (confirmed defect, lane F43, class code)
- Claim: row 192, behaviour entries `706121 pd_trigger` (regression) and `706121 pd_se`

## Context

Pulse Driver `706121`: "Singularity Core now increases the damage of Shatter Echo while its active by $s2% and allows
Shatter Echo to trigger its damage." Singularity Core `804438`: "Empower your Wand attacks ..." (server `Spell.dbc`,
sha256 `4e4ed9ba...`). Without the talent, a Shatter Echo hit must not cast `804437`.

- `804438` effect 0 is aura 42 -> `804437` with an empty class mask. Its `spell_proc` row
  (`rev_20261031_95_chronomancer_singularity_core_proc.sql`, #10390) is a wildcard on ProcFlags `0x4001C0` with
  SpellTypeMask 1 and SpellPhaseMask 2. Shatter Echo (chain `804503` ... `572417`) is DmgClass 3, so its hit raises
  `0x100` and passes `SpellMgr::CanSpellTriggerProcOnEvent`: the Core cast `804437` with or without the talent.
- `706121` effect 0 is aura 42 -> `707559` (effect 64 -> `804437`), but `706121` has ProcFlags 0 and no `spell_proc`
  row: it never procs. No class code named `706121`.
- Lot V1d read `pd_trigger` before 1 (expected 0), after 2 (expected 1, a running count) in two runs.
- Live (M-5-1, 9 logs, 2026-05-24 to 2026-08-29): 0 of 220 Shatter Echo hits under the Core need Shatter Echo to
  explain a Core hit.

## Options

- Narrow the `804438` `spell_proc` row with a family mask. Rejected (M-5-1 point 3): no mask names "wand attacks"
  (auto attacks carry no spell, Wand of Time and Artificer's Wand share no bit, Crystal Cannon and Discovery are live
  triggers), and #10390 widened the row because a mask let only Shatter Echo through.
- Give `706121` a `spell_proc` row. Rejected: it would cast `804437` without the Core up, and twice with it.
- A proc check on `804438` in the class script. Chosen. `804438` had no `spell_script_names` row, so the script needs
  one, registration only.

## Decision

- `aura_ascension_singularity_core` (`AscensionChronomancerTime.cpp`) on `804438`: `DoCheckProc` refuses an event
  whose spell is a rank of Shatter Echo `804503` unless the aura's holder has the passive `706121` aura. Every other
  event (auto attacks, Wand of Time, Artificer's Wand, Crystal Cannon, Discovery) passes as before.
- `rev_20261209_01_chronomancer_singularity_core_pulse_driver.sql` binds the script to `804438`. The `804438`
  `spell_proc` row is not restated; `706121`'s own proc stays dead.

## Consequences

- Prove `f43-core` runs 1 and 2: `pd_trigger` 0 before, 1 after (running count), ok (was 1 / 2); `pd_se`,
  `core_wand_hit`, `core_lasts_1`, `core_lasts_3`, `slope_core_sp`, `slope_core_rap`, `singularity_consumes`,
  `singularity_duration_1` ok in both runs.
- Prove `f43-thread` runs 1 and 2: `th_core_hits` (1 / 5) and `th_consume_core` ok; the Wand of Time path of
  `chronomancer_threads_of_eternity` casts `804437` directly and is not a proc of `804438`.
- Observation, not changed: the row's `0x80` (taken ranged auto attack) and `0x400000` (main-hand attack) bits are the
  DBC ProcFlags.

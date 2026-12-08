# 0016. The Infinite Keeper vortex affects at most eight enemies

- Status: accepted
- Date: 2026-12-08
- Renumbered: 0006 -> 0016 at integration (lane FD wrote it as 0006; commit d44d7178dd cites it as ADR 0006)
- Mentor rulings: M-1d-4 (confirmed defect, owner card Q-ch-6, lane F11)
- Owner answer: Q-ch-6 A (2026-12-08, one `pending_db_world` file with one `spell_script_names` row)
- Claim: 359

## Context

Infinite Keeper `806312` says: "... every `$806313t1` sec to up to `$806313i` enemies for `$806313d` in an
`$806313a1` yd radius". In the server `Spell.dbc` (sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) the vortex `806313` has MaxAffectedTargets 8,
effect 0 `SPELL_EFFECT_PERSISTENT_AREA_AURA` (27) with aura 3, amplitude 1000 ms, DurationIndex 32 (6000 ms), radius
index 14 (8 yd), targets 6 / 16. Text and data agree on 8.

Lot N2 (`806312 keeper_cap`, two runs) read 60 damage events with ten enemies inside the vortex, 48 expected.
`DynObjAura::FillTargetMap` (`SpellAuras.cpp`) takes every unit in the radius and reads no cap; in
`src/server/game` `MaxAffectedTargets` is read only for a cast's own target list (`Spell.cpp`) and two effect
handlers (`SpellEffects.cpp`), never for an aura. Live has 0 event of `806313` in 279 logs, so text and DBC are the
basis.

## Options

- Engine cap for every persistent area aura: rejected, a shared engine change outside the class files.
- Class tick hook that zeroes damage beyond eight enemies (Q-ch-6 B): rejected by the owner's answer; the aura would
  still show on the extra enemies.
- An AuraScript area-target check on `806313`, bound by one `spell_script_names` row (Q-ch-6 A): chosen. Sacred Grove
  (`AscensionPrimalistSacredGrove.cpp`) and Power Engraving (`AscensionRunemasterSecondary.cpp`) cap their persistent
  area auras the same way.

## Decision

`aura_ascension_infinite_keeper_vortex` (`AscensionChronomancerSecondary.cpp`) registers `DoCheckAreaTarget`: a unit
that already holds the vortex aura stays; a new unit enters only while the aura has fewer applications than the
spell's `MaxAffectedTargets`. `Aura::UpdateTargetMap` creates each application before it checks the next candidate,
so in one update the ninth and tenth candidates see eight applications and are refused. The cap is read from the
spell, not written in code. `rev_20261208_01_chronomancer_infinite_keeper_target_cap.sql` binds the script to
`806313`.

Which eight enemies enter first follows the engine's target-map order; when one of the eight leaves the radius or
dies, a ninth enemy can take the free place at the next target update (recorded, not judged).

## Consequences

- Regression: class-file entries `806312 keeper_cap` (ten enemies, 60 -> 48 events), `keeper_cap_eight` (48) and
  `keeper_cap_three` (18); lot N2's other Infinite Keeper entries unchanged (`keeper_erupts`, `keeper_no_timerend`,
  `keeper_other_caster`, `keeper_tick`, `keeper_tick_sp`, `keeper_interval`). The conformance tool has no metric for
  the number of distinct targets per tick; 48 events with ten enemies and six ticks per affected enemy bound it.
- The PR carries the `sql-change-authorized` label for the new binding row.
- Reversible by deleting the binding row.

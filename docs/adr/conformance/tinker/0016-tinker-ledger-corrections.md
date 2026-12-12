# 0016. Tinker ledger corrections and splits before the class-end count

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-3-1, M-4-4, M-7-2, M-8-1, M-8-4, M-9-1, M-11; owner ruling Q-tk-12 (2026-12-06)

## Context

The first Tinker pass (C0) read many labels statically, before any behaviour entry existed. Some of those labels were
wrong reads of a right value, some named an effect the class contract removes, and a few claim rows promised more
than any route can measure. Left in the ledger, they held rows at `data`, `alert` or `unproven` although the
behaviour labels of the same rows were `ok` in two runs. Each correction below was ruled by the mentor or the owner
and applied to `tinker_clauses.json`, `tinker.json` or the class-file `value_links` by spell and exact clause quote,
never by index. The count of record (444 claim parts, 444 final: status 1 = 441, status 2 = 2, status 3 = 1) rests on
them; this ADR lists them so a reader can tell a corrected label from a missing proof.

## Options

- Keep every C0 label and leave the affected rows `data`, `alert` or `unproven`: the count would then measure the
  C0 reads' errors, not the server.
- Drop labels without a record: no trace of what was removed or why.
- Correct each label by a written ruling, keep the evidence of the value it stated (a value link to the behaviour
  label that measures it, or the replacement read), and list the corrections here.

## Decision

The third option. The rules, in the order they were ruled:

- **M-3-1, a C0 label that measures nothing the displayed claim states is dropped; one that measures a stated value
  gets a `value_links` row to the passing behaviour labels.** Drops: row 53 (`502537 effect_value #3`) and row 54
  (`#4`), the `$?s705804` branch of Maxi-Cleanser X-420, which has no grant path and shows the empty else branch to
  every Tinker; row 351 (`801801 effect_value #3`) and the ext notes of lot H rows 135 and 345, which are client
  extension notes, never a number; row 14 (`92141 effect_value #6`), a colour code of the embedded Gatling Gun text.
  A value link closes only when its label and its `checked_by` labels are judged in one comparison (ADR 0610), so the
  links close at the class-end pair.
- **M-4-4, C0 alert labels contradicted by the lot reads.** The C0 reads of rows 26, 261, 337 and 422
  (`aura_duration_ms`) and 262 (`aura_amount e0`) found no aura on the unit they read because the aura lives on the
  enemy (502564, 807197) or on a persistent area (707104, 801744). The rows' behaviour labels measure the same stated
  values exactly (`sticky_lasts` and `sticky_remaining` 5000 ms, `zone_lasts` 8000, `strike_not_early` and
  `strike_lands` 7000, `disco_lasts` 4000, `zone_slow` 1.142857 to 0.571429 = -50%). The C0 labels are taken off the
  rows; the behaviour label replaces the read of the same value on the real unit. A value link cannot carry an
  `alert`, and restoring the label would re-add a wrong-unit read.
- **M-7-2, C0 alert labels a value link cannot close.** Row 27 (`502564 aura_amount e1 #1`) is dropped: the read
  was the rewritten PERIODIC_DUMMY carrier, not the bomb's damage, which `502564 script_hit 801009 explosion`
  measures (the drop was applied at I-21). Rows 283 (`707257 aura_duration_ms #0`) and 284
  (`707257 aura_amount e0 #2`) are dropped: no aura 707257 sits on the caster, and `pylon_life` and `zone_slow` read
  the same values in play. Rows 256 and 417 take `effect_overrides` instead of a drop (500612 base points 36; 806781
  51 and 806782 475 at level 60: BasePoints plus the per-level points the token omits, G-44).
- **I-16.** `653273 hit_ratio scrap_shot` takes 40 trials instead of 32, the count every prove ran. 887116 is not
  added to `known_auras`: it would model nothing the generator leaves unmodelled.
- **M-8-1, the 0.70 factor of claim 156 against a player is 887116 at level 60.** 887116 Effect[0] aura 322
  (BasePoints -11, RealPointsPerLevel -0.4, BaseLevel 10, MaxLevel 60) gives -11 - 20 + 1 = -30. 887016 never applies
  against players (`Unit.cpp:10156-10163`); the PvP tuning aura applies only against players (`Unit.cpp:10177-10200`).
  Class tuning data applied by the engine: accepted, the `mana_drain` entries carry the derivation, no class-file
  change.
- **M-8-4.** `807635 behaviour_metric_delta refund` is removed: the entry read the entering refund alone at 20400 ms,
  the instant the suit ended; it was on no claim row, which claims 430 (`refund_enter`) and 431 (`refund_repeat`)
  prove. Its alert disappeared with the entry (I-18).
- **M-9-1, claim 437 "(8 sec vs players)" is status 3, proven impossible.** 807846 has TargetCreatureType 256
  (Mechanical); the only Mechanical player form (49, from 803451) carries SPELL_AURA_MOUNTED; an enemy Tinker in it
  refuses 807846 with SPELL_FAILED_CANT_BE_CHARMED 13. `coa-history spell 807846` finds 0 events in 186 logs. The
  row splits: part 0 "for up to $d" keeps `control_duration` and `control_lasts`, part 1 is ruled `new 437.1`
  status 3 in `decisions.json`.
- **Q-tk-12, claim 66 "the turret's health pool".** The recorded logs cannot tell redirect, untargetable and own
  health apart (`research/q66-report.md`). The owner kept the server (the passenger takes its own damage) and left
  the text. The row splits: part 0 is behaviour, part 1 is ruled `new 66.1` status 2.
- **The premise of 338.** The first pass called row 338 a tool gap on the strength of "12 creatures". The harness
  allows 16 creatures and 15 area dummies (`run.py:754`, `CoAGameplayTest.cpp:159`, `area_dummies.py:6`), so the cap
  is measured with 13 enemies, 12 struck, and a control at 12 (lot L-END3b1).
- **M-11, the last rows.** Row 65: `504680 aura_amount e1 #1` is dropped (the class contract zeroes Effect[1] of every
  X-13 rank; `summon_damage` measures the same 10%), `504680 effect_value e1 #1` links to `summon_damage` and
  `504680 aura_duration_ms #0` to `x13_lasts_held` and `x13_lasts_gone`. Row 414: `smash_count` is replaced by
  `overclock_held` and `overclock_gone` (it stays on row 416, whose clause promises it). Rows 289 and 303: value links
  to `707259` and `707277 behaviour_hit_ratio synergy_damage`, because the lifecycle hook bound to 707278 changes no
  707278 amount and their `707278e0` labels read `not_measured`. Row 197 gains `titan_held`, `titan_gone` and
  `titan_resist`; its "magic penetration" design D1 gap is recorded as an observation in the README. The alerts of
  rows 65 and 417 were stale C0 verdicts that exist only in `c0/compare/verdicts.json`; the I-23 value-806757 run
  cleared them.
- **The pair recovery.** After the pair, the claims that were not final came from labels, not from the server:
  129, 184 and 426 carried ledger label names that no longer matched the generated ones (renamed with no sha change;
  the dead links `560744 effect_value #3` and `681298 effect_value #0` dropped); 166, 179, 366, 373 and 375 had links
  that closed to `data` and each gained a behaviour label (lot L-END7). The closure script now resolves every
  ledger label against the regenerated manifest and re-runs the evidence check. The remaining flips were test faults
  and are in ADRs 1608 to 1610: claim 43 (the bomb debuff resisted at 12% without 823764; `event_delay` takes
  `caster_auras`), claims 365 and 212 (`phase_auras` 823764; `summoned_pet` takes `pet_auras`, Scrapmaw's hit),
  claim 366 (`after_setup_owned_auras`: the mine 50600 has no hit, a ranged roll missed about 3.75% per target).
  Run 2 of the pair ended `VERIFY ALL: FAILED` on the 500249 scenario, so the pair was not re-run. The count was
  re-audited on both runs with layered focused proves in the worktree that holds the pair build (flips x5, new
  entries x2, `mine_targets` x5), as the Guardian pass did.

## Consequences

- Every correction above is a ledger or class-file label change, with its evidence kept as a behaviour label, a value
  link or an `effect_overrides` row. No server code changed for any of them; the server fixes are ADRs 0003 to 0014.
- A value link closes only at the pair; the archive of the final pair holds its evidence.
- Status 2 is carried by rulings: 66.1 (Q-tk-12) and 92.0 (Q-tk-9 A). Status 3 is 437.1 (M-9-1).
- Every correction was applied by spell and clause quote, so a later change to a clause text shows as an unresolved
  label in the closure check, not as a silent shift.

# ADR 1523 — A metric delta can judge swing Rage over the stock formula

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-8-E / M-8-F1 item 6 (tool item T7); shared tool change under O-12
- **Extends:** ADR 1004 (`rage_per_damage`), ADR 1008 (option evidence words)

## Context

- Claim 207, Jagged Edge 707614: "Increases your Rage generated from damage dealt by $s1%." Its only effect is aura 213
  (`SPELL_AURA_MOD_RAGE_FROM_DAMAGE_DEALT`), resolved 20. Rage per swing follows the weapon damage roll, so a plain
  Rage contrast cannot read the 20%; a per-swing Rage read would hook `Unit::RewardRage`, a shared engine file (T6 note,
  not authorised).
- `Unit::RewardRage` (`Unit.cpp:17859-17878`) is linear in totals: per swing (7.5 d / c + f) / 2, capped at
  2 x 7.5 d / c, raised by `AddPct` of aura 213 and added as whole tenths; f is `int(attack time / 1000 x 3.5)` for
  the main hand, doubled on a critical hit (`Unit.cpp:1325-1339`). Dodged, parried and fully blocked swings also
  give Rage from their unlanded damage (`Unit.cpp:2384-2393`, `2139-2155`).

## Considered options

1. A harness Rage-per-swing event: shared engine file, refused by M-8-E.
2. A `metric_delta` option judging the phase's Rage over the formula from the existing melee totals, with the control
   phase reading 1 as the model check. Chosen (M-8-E).

## Decision

- `rage_per_swing: {"weapon_speed_ms", "energize_spells"}` on an `attack_swings` metric delta of the caster's Rage with
  `disable_regeneration`, no `phase_power`, a `before_expected` and an `expected`. The option resets Rage to 0 at each
  phase start and reads, right before each Rage reading, the melee damage, landed and critical hits, swings, attacks
  taken, attack time, level, maximum Rage and the listed energizes.
- The judged value of a phase is Rage / F, F = 10 x (7.5 D / c + N f) / 2; `ok` when each phase lies in
  [e - N / F, e] (truncation, 1e-5 relative float margin). A control off the formula alerts and says so.
- `unmeasured` when a swing did not land or was critical (a critical swing's doubled f meets the per-swing cap below
  8 c / 7.5 damage, 246 at level 60, which the totals cannot model; M-8-E's "no crit" guard), the caster is
  attacked, the attack time is not the weapon speed, a listed energize fires, the Rage reaches the cap or a reading
  is missing.

## Consequences

- E5b writes the 707614 entry (before 1, after 1.2, the 3600 ms weapon). If its control phase does not read 1 within the
  bound, M-8-E's stop rule applies (207 to status 3 with both designs written).
- Every swing must land without a critical hit: E5b adds Reduce Critical Strike Chance 64481 as a phase aura, and with
  dodges and parries possible at the dummy, the swing count per phase trades the chance of an `unmeasured` part
  against the truncation bound.
- The per-swing cap below 4 c / 7.5 damage is not modelled; it reads as a control below 1.
- Evidence: metric `rage_per_swing`, state, promise words `rage generated from damage dealt`.
- No finished class sets the key, so finished classes regenerate byte-identical (snapshot suites).
- Tests: `metric_delta_options/test_rage_per_swing.py` (reads and resets, refusals; a seeded per-swing truncated Rage
  is `ok` at 1 and 1.2; mutants without the raise or at 1.1 / 1.3 alert; a control at 1.1 alerts; guard cases,
  a critical hit among them, are `unmeasured`; the claim words give behaviour).

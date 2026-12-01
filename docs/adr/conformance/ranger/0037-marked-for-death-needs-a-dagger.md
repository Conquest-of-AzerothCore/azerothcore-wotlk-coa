# 0037. Marked for Death needs a dagger in either hand

- Status: accepted (mentor decision 24, M-r33-1 to M-r33-3)
- Date: 2026-11-28

## Context

Marked for Death `806973` (server Spell.dbc 4e4ed9ba): "While you have daggers equipped, direct critical strikes on
enemies below 35% health now have a chance to allow the use of abilities as if you were in Elude for $806974d."
Owner ruling Q-r1-3 (Ranger ADR 0004): "with a dagger equipped" counts a dagger in either hand.

`806973` is passive (Attributes 192) with EquippedItemClass -1 and one aura 42 that triggers `806974`. `806974` is not
passive, has EquippedItemClass 2 with EquippedItemSubClassMask 32768 (dagger) and aura effects 275 and 4. The effective
`spell_proc` row (`rev_20260921_40_ranger_dead_procs.sql`, ProcFlags 69972, HitMask 2) and the `conditions` row of
Ranger ADR 0018 carry no weapon test, and no script was bound to `806973`.

Measured before the change (s7a prove-01, two runs, exit 0): one forced critical Quick Shot `572732` at a dummy held at
30% health, Polearm set (15811, off hand empty, bow 3027): `806974` present, 1 against an expected 0, with the Daggers
set (`crit_below`) reading 1 in the same prove as the positive control.

Cause. The only weapon test is the item record of `806974`, checked when the proc casts it.
`Player::HasItemFitToSpellRequirements` (`Player.cpp:13562-13596`) finds no dagger in any slot, then takes the branch
"keep active non-passive auras (e.g. Bladestorm) when disarmed": `806974` is non-passive with aura effects, so the
function returns true and the cast goes through. Same mechanism as Ranger ADR 0027. Tip of the Spear `807024` is a
single `SPELL_EFFECT_TRIGGER_SPELL` with no aura effect, so the same branch falls through and its gate holds.

## Options

- (A) An `AuraScript` on `806973` whose `CheckProc` requires a dagger in either hand, reusing the helper of Ranger
  ADR 0004.
- (B) `EquippedItemClass` 2 and mask 32768 on `806973` through a DBC override. `Aura::GetProcEffectMask` tests the item
  of the attack type: a ranged Quick Shot would test the bow, so every ranged critical would stop proccing, and an
  off-hand dagger would count only for off-hand attacks. Rejected.
- (C) Bind `spell_ascension_ranger_polearm_gate` to `806974`. It tests the main hand only, so an off-hand dagger alone
  would not count. Rejected.
- (D) Change the engine branch. It decides every non-passive weapon-gated aura of every class; Q-rg-10 allows an engine
  change only without global risk. Rejected.

## Decision

Option (A): `aura_ascension_ranger_marked_for_death` in `src/server/coa/AscensionRangerAssault.cpp`, one `DoCheckProc`
returning `HasDaggerInEitherHand` for the aura owner, registered in that file, bound by one `spell_script_names` row in
`rev_20261128_04_ranger_marked_for_death_dagger_gate.sql`. `Aura::GetProcEffectMask` runs the script check after the
`conditions` check, so the health gate of ADR 0018 is unchanged. The helper stays in its anonymous namespace.

## Consequences

- A critical hit below 35% health grants `806974` only while a dagger is in the main hand or the off hand.
- Accepted residual: an `806974` already granted keeps its 5 s after a swap away from daggers. No cast path checks it
  again, and 5 s is shorter than any expected swap cadence.
- The ADR 0018 health gate is unchanged. `806974` Effect[1] (DUMMY) stays the separate observation of
  `rev_20260921_40`.
- The SQL change needs the maintainer's `sql-change-authorized` label, as the ADR 0027 row.
- Regression `ranger-marked-for-death-needs-a-dagger` (level 60, one forced critical Quick Shot at 30% health per
  Ranger): Polearm leaves `806974` absent, Mixed (sword 886 main hand, dagger 2534 off hand) and Daggers grant it.
  Passed on one build (verify runs 20261128-042731, 20261128-042906). The ADR 0018 scenario still passes (run
  20261128-042942).
- Class file entries `806973 crit_below_polearm` (expected 0) and `crit_below` (expected 1) prove claim 398.

## References searched

- Combat logs (coa-history spell 806974): one log with 65 applications, 164 refreshes and 65 removals; `806973` itself
  has no events (passive). Logs do not record weapons, so they cannot confirm or refute the gate.

# 0024. Skydiver lasts through Backstep's leap for Rangers who know Woodland Stalker

- Status: accepted (mentor decision 12, M-r18-1 and M-r18-2; owner question Q-rg-20 may overturn the gate)
- Date: 2026-11-28

## Context

Backstep `800685` (server Spell.dbc, Description[enUS]): "Leap backwards up to $a1 yds.$?s705034[ Your next
Skullpiercer used before you hit the ground is instant and deals $800684s2% increased damage for every $800685T2
second you were in the air, stacking $800684u times. Skullpiercers used with 5 stacks of Advantage with 10 stacks of
Skydiver will reset the cooldown of Backstep.][]" ($800684s2 10, $800685T2 0.1 s, $800684u 10).

Backstep's Effect[1] is a periodic trigger (aura 23, every 100 ms, `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`) of Skydiver
`800684` for its own 10 s (DurationIndex 1, interrupted on landing). Skydiver has StackAmount 10, a +10% damage and a
-100% cast time modifier on Skullpiercer, and **DurationIndex 0**. Its max duration is therefore 0
(`SpellInfo.cpp:3104-3116`, `SpellAuras.cpp:809-830`), the aura is expired on the next unit update
(`SpellAuras.h:163`, `Unit.cpp:4705-4708`) and each tick creates a new one-stack aura. Measured before the change
(fix lane inv10, diag-1, run `20261127-232704` at `63390a5db2`, caster with 705034): 31 Skydiver applications in 3 s,
presence and stacks 0 at 0, 50, 300, 1000 and 3000 ms; the same zeros in s4a prove-04/05. The earlier damage verdict
(+99.4%) set ten stacks with harness `set_aura`, which forces 60 s on a zero-duration aura and masked the defect.

The branch is rendered only for a Ranger who knows `705034`, Woodland Stalker, a class-tree talent whose own text is
unrelated ("While in Elude, your critical strike chance is now increased by $s1%."). No Spell.dbc record and no
snapshot names a Skydiver talent. The stock periodic would give Skydiver to every Backstep caster once it lasts.

## Options

- (A) Give Skydiver Backstep's duration for every caster: untalented Rangers would gain an effect their tooltip
  ("Leap backwards up to 10 yds.") does not state.
- (B) Give Skydiver Backstep's duration only to a caster who knows 705034, as the tooltip renders.
- (C) Leave Skydiver inert.
- (D) A contract on 800684's DurationEntry plus the 705034 reset in the same hook: same effect as (B) with the rule in
  two places.

## Decision

Option (B). `ranger_secondary_hits::OnCalcMaxDuration` (`AscensionRangerSecondary.cpp`, the
`ALLSPELLHOOK_ON_CALC_MAX_DURATION` hook called from `Aura::CalcMaxDuration`) sets Skydiver's max duration to Backstep
800685's own max duration, read from its SpellInfo (10000 ms), when the computed duration is 0 and the caster has the
Woodland Stalker aura (the talent check the Ranger talent code uses). An untalented caster keeps 0, as before. The
Felsworn Inner Demon 804216 contract (`AscensionFelswornContracts.cpp:81-84`) is the precedent for supplying a duration
to a zero-DurationIndex non-passive aura. No engine file, no SQL, no client text.

## Consequences

- A Ranger with 705034 builds one Skydiver stack per 100 ms while Backstep's aura lasts, up to 10, and the next
  Skullpiercer gains +10% per stack and the instant cast. A real client's landing still removes Skydiver
  (AuraInterruptFlags LANDING, `MovementHandler.cpp:636-638`); the 10 s bound acts only when no landing arrives.
- Untalented Rangers see no change.
- Not part of this decision: consumption by the next Skullpiercer (M-r18-3) and the Backstep cooldown reset
  (M-r18-4) are reproduced separately before any fix.
- Regressions in the class file (`800685` entries `skydiver_stacks`, `skydiver_stacks_early`,
  `skydiver_untalented` and `skydiver_damage` with a real Backstep); the harness never lands, so airtime is not
  modelled.

## References searched

- Combat logs (coa-history, 186 logs): 16 Backstep `SPELL_CAST_SUCCESS` by 3 players (7 logs), 0 Skydiver events of
  any type. Within 3 s after each of the 16 Backsteps, the same player cast no Skullpiercer (501715-501723): count
  none. Positive control: the same players log 113 Skullpiercer `SPELL_CAST_SUCCESS` (Wild 85, Soppsopp 24,
  Rangista 4). Talents are not logged, so this fits both a gated and a broken Skydiver.
- coabuildhub renders Backstep as "Leap backwards up to 10 yds." only; sidekick carries the raw `$?s705034[...]`
  text; bindmysoul and ascension-data name no Skydiver talent. No Ranger video index.

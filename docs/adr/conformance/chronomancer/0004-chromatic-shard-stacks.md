# 0004. A manual Chromatic Shard cast consumes its cast-time stacks

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-1b-2 (confirmed defect, lane F2, no owner card)
- Issues: #14889, #15094

## Context

Chromatic Shard rank 9 `567544` (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) says: "Dealing damage with Anomaly Spikes reduces
the cast time of this ability by `$503829s1`% for `$503829d`, stacking `$503829u` times." (10 %, 30 sec, 10 times:
`503829` has EffectBasePoints[0] -11 with DieSides 1 on aura 108 misc 10, DurationIndex 9, StackAmount 10). The aura
`503829` reads: "Reduces the cast time of Chromatic Shard by `${-$w1}`%`$?s503831[ and increases its damage and critical
strike chance by $503831s1%][]`. Stacks `$u` times." Neither text says what a cast does to the stacks: the tooltip is
silent, it does not contradict either reading.

The server applied `503829` on every damaging Anomaly Spike (`AscensionChronomancerSecondary.cpp`,
`chronomancer_secondary_hits`) and removed it nowhere in `src/` or the pending SQL, so the stacks lived until their
30 s expiry, refreshed by each spike: once at 10 stacks, every manual Chromatic Shard was instant. The lane's first
read on the unchanged build measured 3 stacks after a completed manual cast at 3 and 10 stacks after one at 10.

Live (R-1 report and its counter-review, re-computed by the mentor, logs 41, 42, 43, 90, 119, 168 and 264; log 99
holds one removal already pending at the log start; latest log 2026-08-29):

- `503829` events: 221 `APPLIED`, 1,406 `APPLIED_DOSE`, 373 `REFRESH`, 0 `REMOVED_DOSE`, 227 `REMOVED`.
- Every completed manual Chromatic Shard cast removed all stacks at once, at any count from 1 to 10: 154 of 154 (126
  `SPELL_CAST_START` followed by damage, 2 completed without damage, 26 instant `SPELL_CAST_SUCCESS` at 10 stacks).
- A cast started and cancelled kept the stacks: 11 of 11.
- The triggered Shards of Time Loop `807571` under Incarnation of Chaos (log 168) kept them: 158 hits while `503829`
  was active, 0 removals.
- The other removals are 30 s expiries (62) and caster deaths (7); none is unexplained.

[G-44](../../../coa/class-conformance-rulings.md) takes the expected value from the live logs first, and they have
no exception. #14889 and #15094 report the same from players ("When I cast Chromatic Shard I still keep all my
Chromatic Shard stacks"; "on Ascension CoA only automatically thrown Chromatic Shards in Time Loop whould not spend
them").

## Options

- Keep the stacks until expiry. Rejected: 154 live casts of 154 contradict it, and it keeps a permanent instant cast.
- Remove one stack per cast. Rejected: live has 0 `REMOVED_DOSE` events.
- Remove every stack on a completed non-triggered cast of a Chromatic Shard rank. Chosen.

## Decision

`chronomancer_secondary_casts::OnSpellCast`, in the non-triggered Chromatic Shard branch, removes the caster's own
`503829` (`RemoveAurasDueToSpell(SPELL_CHROMATIC_SHARD_CAST_TIME, player->GetGUID())`). The hook runs at the end of
`Spell::cast`, after the cast time was taken, so the cast that consumes the stacks still uses them, and a cancelled
cast never reaches it. Triggered casts (the Time Loop Shard of `spell_ascension_time_loop_shard`, the Aeon Rend
restrike) are excluded by the existing `!spell->IsTriggered()` guard.

A manual cast while Incarnation of Chaos is active follows the same rule: it uses the cast-time modifier like any other
cast. The live logs hold 0 such casts, so this arm is not observed on live; the regression records it as the rule's
consequence, not as a live fact.

Removing `503829` also removes its talent-gated effects 1 and 2 (damage and critical strike chance with `503831`),
which share the aura and its stacks.

## Consequences

- Regression `chronomancer-chromatic-shard-stack-consumption`: a manual cast at 3 stacks runs on 2450 ms and leaves 0;
  at 10 it is instant and leaves 0; the next Anomaly Spike damage gives 1; a client-cancelled cast keeps 3; Time Loop
  Shards keep 3; a manual cast under Incarnation of Chaos leaves 0 (not observed on live).
- No ledger claim covers the consumption (the tooltip is silent); the regression is its proof. Claims on the gain, the
  cap and the 10 % per stack set the stacks right before each cast.
- Reversible by deleting the removal line if a later live reading shows another rule.

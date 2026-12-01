# 0005. Doomrend on a Ruin target grants Ruinous Frenzy

- Status: accepted (mentor batch M-r3-2, 2026-11-30)
- Date: 2026-11-30

## Context

Ruin `805198` (text of `805199`, claim 341): "Using Doomrend on a target afflicted by Ruin will increase your haste by
$524692s1% for $524692d." Ruinous Frenzy `524692`: `Effect[0]` `SPELL_AURA_MOD_MELEE_HASTE` BasePoints 14 (+15%),
DurationIndex 28 (5 s). No file under `src/` or `data/sql/updates/` named `524692`; lot A (prove-07) read the
3800 ms polearm swing unchanged after Doomrend on a Ruin target.

Live logs (`coa-history`, the 7 logs that name Ruinous Frenzy): 1223 `524692` applications or refreshes, each after a
Doomrend hit by the same player on a target carrying that player's Ruin (1219 of them within 100 ms, 287 in the same
log millisecond); 1219 of 1227 such Doomrend hits are followed by `524692` within 300 ms, 0 of 1012 Doomrend hits on
a target without the caster's Ruin.

## Options

- A Doomrend `SpellScript` on effect hit: the hit order the logs show, and only a landed hit.
- A `spell_proc` on the Ruin debuff: the proc owner is the victim, not the Reaper.
- A cast hook in `AscensionCompat`: fires on a miss too.

## Decision

`spell_ascension_reaper_ruinous_frenzy` (`src/server/coa/AscensionReaperRuin.cpp`) runs on `EFFECT_0`
(`SPELL_EFFECT_SCHOOL_DAMAGE`) hit of every Doomrend rank (`800172`, `502668`-`502671`, `567531`, `567532`;
`rev_20261130_82_reaper_ruinous_frenzy.sql`) and casts `524692` on the caster when the hit target carries the
caster's Ruin `805199`.

## Consequences

- `524692`'s other effects (`Effect[1]` dummy with trigger `805077`, `Effect[2]` dummy MiscValue 21) come with the
  aura unchanged; their behaviour is not part of this decision.
- Regression: `apps/coa-gameplay-test/scenarios/reaper-ruinous-frenzy.json` (control Doomrend without Ruin, then
  Murder `504622` marks the dummy and Doomrend gives the 3304 ms swing).
- Pair `20261130-132043` / `20261130-132327` (both PASSED): control 3800 ms and no `524692`; with Ruin `524692`
  present, amount 15, swing 3304.35 ms.

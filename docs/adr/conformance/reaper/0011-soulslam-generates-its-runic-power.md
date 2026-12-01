# 0011. Soulslam generates its Runic Power

- Status: accepted (mentor batches M-r3-1 and M-r5-1, 2026-11-30)
- Date: 2026-11-30

## Context

Soulslam `504014` (claim 69): "Generates 20 Runic Power." Spell.dbc `504014` has no ENERGIZE effect (`Effect[0]`
aura 12 stun, `Effect[1]` SCHOOL_DAMAGE, PowerType 6, ManaCost 0) and no class-30 resource rule named it, so the
server gave no Runic Power. Every other Reaper generator whose tooltip names a Runic Power gain without a DBC
ENERGIZE (Soulrend, Doomrend, Requiem, Spectre Stride) gets it from `NativePowerGainRules` in
`src/server/coa/AscensionCustomResourceData.h`.

Live evidence (`coa-history`, 186 logs, `energize_near.py`, an energize on the caster 0-300 ms after the cast): Soulslam
0 of 74 casts. The M-r5-1 control, the spells whose tooltip names a Runic Power gain and whose Spell.dbc has no
ENERGIZE, also reads 0: Reap 0/5396, Doomrend 0/3768, Soulrend 0/539, Withering Touch 0/349, Dirge 0/80, Requiem 0/41,
Tormented Souls 0/12 (only unrelated Reliquary of the Lost, Soul Tap and Sacred Grove energizes, at most 1.6%), while
Scythe Rush, which has its own ENERGIZE spell `805339`, reads 448/448. Such gains are not written to the combat log, so
the logs cannot confirm or refute the Soulslam gain.

## Options

- Keep no gain: the tooltip sentence would be dropped from the client text (Q-r5-1 b).
- Add the gain in the class-30 rule table, as for the other DBC-silent generators.

## Decision

`NativePowerGainRules` gains `{30, 504014, 504014, 6, 200, FirstSuccessfulHostileTarget}`: 200 internal Runic Power
(20 shown) on the first enemy hit of a Soulslam cast. Soulslam has one rank (`AscensionCustomClassData.h`, level 20).

## Consequences

- Each Soulslam that hits at least one enemy gives 20 Runic Power once, whatever the number of targets; a Soulslam
  that hits nothing gives none, like Soulrend and Requiem.
- Owner trust order of 2026-11-30 (live, then DBC, then tooltip): live is void for this gain and the DBC holds no value
  for it, as for every other Reaper Runic Power generator; the rule follows the tooltip value.
- Regressions: class file entry `504014 behaviour_metric_delta runic_power` and
  `scenarios/reaper-soulslam-runic-power.json`.
- Counted pair (fix lane 4 `prove-01`, server `433de454bc62+`, runs `20261130-140644` / `20261130-140717`): 0 without a
  cast, 200 after one Soulslam, ok in both runs. Catalog pair `20261130-140520` / `20261130-140601` PASSED (0 / 200 both
  runs).
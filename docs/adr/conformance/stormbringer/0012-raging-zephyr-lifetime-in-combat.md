# 0012. Raging Zephyr lasts its duration in combat too

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-12 (F-26), confirmed defect, no owner card

## Context

Raging Zephyr 704201 says "Summon a Raging Zephyr at the targeted location for $d" (DurationIndex 29 = 12 s). The
class script summoned the zephyr 4078281 as `TEMPSUMMON_TIMED_OR_DEAD_DESPAWN`, whose timer in
`TempSummon::Update` runs only while the creature is alive and out of combat and is reset to the full lifetime
otherwise. A probe with a hostile dummy 8 yd away read the zephyr in combat 12.3 s after the cast and still present at
14.5 s (lot W fix note 03 read it at 18 s); with no enemy in its area the zephyr was gone by 14.5 s. So an enemy in
the pull area kept the zephyr alive for as long as it fought, plus a fresh 12 s.

## Options

- Keep the summon type and despawn the zephyr from its AI when the periodic aura 725390 ends.
- Summon as `TEMPSUMMON_TIMED_DESPAWN`, whose timer counts down in any state.

## Decision

`TEMPSUMMON_TIMED_DESPAWN` with the same duration (base duration plus the caster's duration modifiers), the value the
script already gives the periodic aura 725390. A dead zephyr is still removed at once by `TempSummon::Update`.

## Consequences

- The zephyr lives its duration whether or not it is in combat; nothing else in the summon changes.
- Thunder Orb and the Wind Gate use the same summon type (`AscensionStormbringerThunderOrb.cpp`,
  `AscensionStormbringerWindGate.cpp`) and are not changed here.
- Scenario `stormbringer-raging-zephyr-lifetime-enemy` reads the zephyr present at 12.3 s and gone at 14.5 s with a
  hostile dummy in its pull area, and the class file holds lot W's held arm as `zephyr_duration_enemy` next to the
  no-enemy `zephyr_duration` control.

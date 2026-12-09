# 1694. Spirit stat slope in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 tool lane T6-T8 (mentor batch M-2-21, item T8)
- Builds on: ADR 1554, ADR 1639

## Context

Chronomancer (class 22) damage follows Spirit through Wand Expert 574308 (aura 212, 100% of Spirit as ranged attack
power; the wand's normalized speed 2.8 gives 0.2 damage per point) and the Discovery bonus hit's `$spi*0.25` term
(704197, row 14). `hit_ratio` `stat_slope` read `attack_power`, `block_value`, `spell_power`, `stamina` and
`ranged_attack_power` (ADR 1639), not Spirit. The item also named `ranged_attack_power`, which already existed.

## Decision

`spirit` joins `hit_ratio_stat_slope.STATS`, read as the caster's `stat` 4 (`STAT_READS`), as `stamina` reads `stat` 2.
Its arms come from QA Test +1000 Spirit 486 (Effect[0] aura 29 misc 4, the only effect) at two `aura_amounts`.

## Consequences

- Opt-in: no finished class file uses the stat; the 18 finished classes regenerate byte-identically.
- Proves (lane T6-T8 plans folder, two runs each): 574308 `spirit_slope` +412.4 and +412.6 against 412; 806216
  `spirit_slope` +413.4 and +410.9 against 412; 801281 `rap_slope` (existing stat, `done_effect` 0) +600 twice against
  600. Discovery 704197 `spirit_slope` alerts (+4.3 and +2.0 against 515) until lane F28 adds the Spirit term.

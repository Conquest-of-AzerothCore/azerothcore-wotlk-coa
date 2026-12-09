# 1676. A metric delta reading can be timed from the gate learn

- Status: accepted (provisional number, renumbered at merge)
- Date: 2026-12-09
- Decided by: Chronomancer closing plan tool lane T13 (mentor M-5-3, item d)
- Builds on: ADR 1389

## Context

Chronological 592008 says "Every $t1 sec, your next Discordance within $542728d is instant cast." It is a passive
periodic trigger (aura 23, EffectAmplitude 20000 ms, EffectTriggerSpell 542728, a 10000 ms buff): the grant starts
when the passive is learned, not at a cast. The row read "Every $t1 sec" only as `aura_amplitude_ms` (a readback) and
one presence read 22 s after the learn without a game-time stamp. `game_time` stamps the trigger cast;
`game_time_anchor` (ADR 1389) stamps a setup cast and refuses anything else; `aura_timeline` (ADR 1580) judges a stack
cap, an expiry after the last application, or stack gains; `shield_after_learn` (ADR 0861) reads an equipped slot.
None times a reading from the learn.

## Decision

`game_time_anchor` takes `"learn": true` in place of `setup_spell`. The scenario reads the game time right before the
last learn of the gate (`gate_spell`, else `spell`) before the trigger cast, and the after and expired windows are
judged from that stamp; the entry's `game_time` windows from the trigger cast still apply. It needs a gate learn, so
it is refused with `setup_only_after`; exactly one of `setup_spell` and `learn` is given. Python only; no harness
change. With `setup_spell` (or without the option) the scenario, the record and the judge are unchanged.

## Consequences

- Chronological: `chron_tick_one` (542728 absent 17500..19500 ms and present 21000..25000 ms after the learn) and
  `chron_tick_two` (absent 37000..39500 ms, present 41000..45000 ms) read the 20 s period and its start at the learn.
- The finished classes set no learn anchor: their generated scenarios are byte-identical.

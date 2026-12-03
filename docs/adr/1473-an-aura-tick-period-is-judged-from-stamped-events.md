# 1473. An aura tick period is judged from stamped events

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Builds on: [ADR 0552](0552-a-hit-period-is-judged-from-stamped-hits.md) (`hit_period`), ADR 0535 (the
  `cast_period` judge), [ADR 1120](1120-a-hit-period-can-make-real-setup-casts-before-its-trigger.md) (setup casts),
  [ADR 1360](1360-hit-period-first-tick-at-apply.md) (a first event at the start stamp)

## Context

The value scenario writes every `amplitude_ms` token of a foreign spell (`$502946t3`, the `$t1` of a pulled
`@s:705985:0@` tooltip) or of a passive (`$T2` of Ambush Predator 800878) as an unmeasurable `aura_amplitude_ms`
("amplitude of a foreign spell or a passive effect has no scenario yet"). Its own-spell route reads the stored
`aura_amplitude_ms`, a readback. The Venomancer (class 29) wave C-amplitude holds seven such claims: Wicked Poison
705985 (Wicked Barbs 504402, Wicked Poison 705982), Beetle Slime 704347 (Slimy 705998, Slimy Stingers 706001),
Mycelial Ring 681291 (805238), Ambush Predator's Burrow cooldown cut (800878 Effect[1]) and Shadra's Prayer's
energize (502946 Effect[2], Ritual Healing 681047).

`hit_period` counts the damage of one hit spell on the dummy after one caster cast at the dummy. It has no energize or
cooldown-modify events, no self-cast trigger, no forced crit, sets no power after a form fixture (a form change zeroes
Rage), has no control arm without the talent and does not guard the trigger cast. `cooldown_tick_cut` judges a percent
cut, `energize_range` amounts, `metric_delta` exact absolute reads.

## Options

1. More `hit_period` options (stream, target, force_crit, control). Every option touches a module whose generated
   scenarios the finished classes' snapshots pin.
2. A new kind module that reuses `hit_period`'s setup casts and the `cast_period` judge.
3. Server event stamps (`event_interval_*_ms`): exact, but the cooldown-modify packets carry no stamp, so a second
   judge would remain.

## Decision

Option 2: kind `aura_tick_period` (`kinds/aura_tick_period.py`, page `docs/kinds/aura_tick_period.md`).

- The stated period is DBC `EffectAmplitude` of `amplitude: [spell, effect]`, never typed; 0 is refused.
- `stream` counts `spell_damage_count`, `spell_heal_count`, `spell_energize_count` (optional `power`) or
  `spell_cooldown_modify_count`, all EVENT rows of `coverage.METRIC_EVIDENCE`: the ticks acting, not a stored value.
- Steps: learn, precondition fixtures, a control read, setup casts (each flat cost paid first), the trigger's flat
  cost, a start stamp, the trigger, polls of game time and count every `poll_ms` to `window_ms`, the trigger's
  `cast_failure`. The poll spacing must stay below the G-19 band and the window must hold `events` periods plus the
  band. Without a trigger the setup casts are the cause (a dummy striking the caster for a taken-hit proc, with
  `caster_health` set first) and the start stamp follows them.
- Judge: a failed trigger or a missing read is `unmeasured`; `events` >= 3 uses the `cast_period` mean-period bracket
  with its `first_tick_at_apply` anchor (a passive ticks out of phase with the trigger); `events: 2` uses its one-gap
  bracket. `control: true` arms read no event at all over `events` periods.
- `quote_spell` takes the quote from a tooltip the entry spell's tooltip pulls (`@s:<id>:`), so a claim in a pulled
  tooltip keeps its own spell.

## Consequences

- No class file of a finished class uses the kind: their generated scenarios and snapshot digests are unchanged.
- A doubled application (two events between polls) and a period 10% off alert; an aura that never ticks is
  `unmeasured`, and its control arm without the talent shows the effect comes from the talent.
- Tests: `kinds/test_aura_tick_period.py` (DBC period, step order, stream fields, refused layouts, judge seeds).

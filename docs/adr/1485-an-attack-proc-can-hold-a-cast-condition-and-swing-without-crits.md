# 1485. An attack proc can hold a cast condition and swing without crits

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: G-21 (point 6, fixtures), guide 3.4 (a real cast where it costs about the same)

## Context

Vulnerability 574354 (Venomancer, claim 132.0): "While Blight Venom is active, your auto attacks now have a $h% chance
to apply it." The handler (AscensionVenomancerEvents.cpp:85-86, 195-196) accepts a damaging auto attack while Blight
Venom 805776 is held and rolls `Chance(player, 574354)` (10%), or any damaging critical strike without the roll, and
then casts Blight Venom 805896 at the target. Wave c5-B6 found no route: `attempt_auras` on an `attack` trigger is
refused unless the aura is an active self-buff cast by the entry (`cast_self_buff`), 574354 is a passive, and a held
805776 by harness `set_aura` would be a fixture where a real cast costs the same. Critical swings add unrolled events.

## Decision

Two opt-in `procs` keys, both refused off an `attack` trigger (module `proc_held.py`):

- `held_casts` (`[{"spell", "power", "source"}]`): each spell is learned and cast for real at the caster before the
  swings of every part (before the baseline swings in part 1); with it the attack baseline runs without
  `cast_self_buff`, so the baseline holds the condition too. After every swing block an assert reads each held aura on
  the caster (at least 1 stack).
- `uncritical_swings` (`{"source"}`, not with `most_procs_per_trigger`): 34640 with effects 0 and 1 at -100000 (the
  `critical_trials` suppression, ADR 1250) before the swings and every 6000 ms of swinging (34640 lasts 8000 ms), and
  an assert after every swing block that no landed swing was critical.

## Consequences

- Absent, the swing steps are unchanged; classes 13, 14, 15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27 and 31
  regenerate byte-identically.
- A dropped condition or a critical swing fails the run (a broken fixture), never a verdict.
- Tests: `test_proc_held.py`.

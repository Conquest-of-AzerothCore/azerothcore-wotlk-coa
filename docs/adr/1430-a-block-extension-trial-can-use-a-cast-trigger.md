# 1430. A block extension trial can use a cast trigger

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 7 (lot D claim 174, mentor M-r11-2); shared tool change under O-12
- Extends: ADR 1216 (`block_extension_trials`)

## Context

Painbringer 680995: "If Masochistic Rage is already active, it will instead extend the duration by
$/1000;520877s1 sec." ApplyPainbringer (AscensionReaperTalents.cpp:113-136) runs on every Reaped Soul gain and rolls
RollTalent, a raw roll_chance_i(ProcChance 10) with no spell modifier, so no fixture forces it; when it passes while
Masochistic Rage 570097 is on, the aura's duration and max duration grow by 520877 Effect[0] (3000 ms). The judge that
fits a random extension, `block_extension_trials` (per trial expiry inside the base or the extended band, the
extended share reported and not judged), took only a blocked strike as its trigger. Lot D closed the claim at status 3
on that gap.

## Options

- A `metric_delta` read of the remaining duration after N soul gains: "base + k x 3000 ms" with k unknown cannot be
  judged.
- An opt-in cast trigger in `block_extension_trials`: the same per-trial expiry judge, the trigger a caster's cast at
  a dummy, one landed hit per trial.

## Decision

`cast_trigger` `{"spell", "source", "power"?, "auras"?}` (no `shield`, `strike_spell`, `block` or `mode`): per trial
the aura is removed and cast, then the listed caster auras are set, the trigger's power set, its cooldown reset and it
is cast at the stock dummy once; the cumulative landed hits of the trigger on the dummy are read. A trial whose trigger
did not land exactly one hit, or whose cast left no aura, is void. Expiry bands, alerts and the unmeasured rule for no
extended trial are unchanged. The scenario runs under the accelerated cap. Without the key the kind generates as before.

## Consequences

- Tests: `kinds/test_block_extension_trials.py` `CastTriggerExtensionTests`.
- Block-mode and grant-mode scenarios are unchanged; finished-class digests do not move.
- Entry hint lot D: `aura` 570097, `extension_spell` 520877, `cast_power` 0, `trials` at least 73 (two runs both need
  an extended trial: 2 x 0.9^73 = 9.2e-4), `cast_trigger` `{"spell": 500646, "power": 1000, "auras": [[500363, 0]],
  "source": ...}`, `void_on_cast_failure` true, Harvest weapon set. Not run.

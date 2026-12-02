# ADR 1450 — Flat chance rate sums chained trial hits

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Shadowsong's Mandate 805439 (Starcaller): "While active, your damaging critical strikes have a 40% chance to trigger
  Warden's Blade." The server rolls on every damaging critical strike and casts Warden's Blade 805508
  (`AscensionStarcallerEvents.cpp`, case 805439: `damage && crit && Chance(player, id)`).
- The triggered Warden's Blade hit is itself a damaging critical strike under a forced crit, so it rolls again: a
  chain. Lot C's pilot (cycle 1) counted Sentinel Glaive 800506 hits as trials and Warden's Blade casts as events and
  read 0.679 and 0.693 events per trial, near q/(1-q) = 0.667 for q 0.40. `flat_chance_rate` read one trial spell, so
  the claim had no judge (held, claim 434).

## Decision

- A `flat_chance_rate` `trial` read of `spell_damage_count` takes an opt-in `also_spells` list: each listed spell is
  read with the same metric, target and periodic filter at every edge where the trial is read
  (`<trial label> <spell>`), and the judge adds their differences to the trials. The events, the sizing rule, the
  band and the judge are unchanged.
- Refused: `also_spells` on the event, on another trial metric, an empty, repeated or non-integer list, the trial
  spell itself, and a combination with `charge_slots` (which compares the trials with the open charge slots).
- The contract names the summed spells; `model['trial_spells']` lists them.

## Consequences

- With the Warden's Blade hits summed, the share of events over all landed hits is the stated chance (0.40), not the
  chain ratio.
- No harness change. An entry without `also_spells` generates unchanged; the source stage regenerates the finished
  classes against their digests.
- A triggered Warden's Blade that does not land (miss, dodge) is an event without a trial; the forced crit fixture
  and the dummy make that rare, and the verdict shows the counts.
- Tests: `kinds/test_flat_chance_rate.FlatChanceSummedTrialTests` (reads and labels, unchanged entry without the key,
  refusals, the stated rate ok, the mutant reading the trigger hits alone alerts, a missing summed read unmeasured).

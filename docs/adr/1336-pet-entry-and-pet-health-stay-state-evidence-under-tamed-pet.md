# 1336. Pet entry and pet health stay state evidence under the tamed pet option

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29
- Amends: ADR 1340 (tamed pet option), for the `pet_entry` and `pet_health` rows only

## Context

ADR 1340 registered the tamed pet metrics on the option module and promised not to override a base `coverage.py` row.
It classed `pet_entry` and `pet_health` as `event` evidence, which proves any claim whatever its words. ADR 1335
(#14114, Witch Hunter) later added both metrics to the base tables as `state` evidence with promise words
(`pet_entry`: hound, pet, summon, dismiss, bring back; `pet_health`: dead, resurrect, revive, bring back, health).
Merging `origin/main` into the Primalist branch made the option's `event` rows override the base rows for every
class: Witch Hunter's coverage test then proved an unrelated clause ("Deals 50 Fire damage.") from a pet read.

Under the base rule alone, two Primalist Spirit Beast Master 92148 claims fall from behaviour to data (audit over the
39 archived Primalist verdict sets: 509 behaviour before, 507 after):

- "You may now tame beasts in Azeroth to aid you as a companion." (`92148 behaviour_metric_delta tame_beast`);
- `@ext::ext@` (`92148 behaviour_metric_delta harness_20s`). The raw Spell.dbc text is `@ext:@s:574301:0@:ext@`, which
  the client expands to Harness Animal Spirit 574301: "Begin harnessing an animal spirit, after 20 sec you successfully
  tame the animal spirit."

## Options

- Keep the option's `event` rows: proves pet reads for any clause of any class, against ADR 1335.
- Drop the rows and accept the two data rows.
- Drop the rows, and recover a claim only where its own tooltip words promise a tamed pet.

## Decision

The option no longer registers `pet_entry` or `pet_health`; the base `state` rows apply to every class. `tame\w*` joins
the `pet_entry` promise words: taming a beast is the act that sets the pet entry. The `harness_20s` ledger row names
the earlier 92148 clause as its `promise_of` source (ADR 0707), because its own expanded text promises the same tame.

## Consequences

- Primalist audit over the same 39 verdict sets: 549 claims, 509 behaviour, 0 data, 40 unproven, identical row by row to
  the branch before the merge. With the promise word only, 508 behaviour; the `promise_of` field recovers the last row.
- No other class changes: no other ledger names a `tame` word, and a worst-case audit that judges every claim label of
  Templar, Necromancer, Witch Hunter, Witch Doctor, Felsworn, Cultist, Sun Cleric and Bloodmage as a passing learned
  `pet_entry` or `pet_health` read gives the same evidence with the old and the widened words.
- Merged `metric_evidence()` equals `origin/main` for every base key. Primalist generation is byte-identical (2,742
  scenarios, 190 unmodelled), and Witch Hunter generation matches `origin/main`'s.

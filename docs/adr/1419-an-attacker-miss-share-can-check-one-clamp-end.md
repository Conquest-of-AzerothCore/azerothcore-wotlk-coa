# 1419. An attacker miss share can check one clamp end

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 6 (claim 312, mentor M-r10-5, lot B gap G-11); shared tool change under O-12
- Extends: ADR 1189 (`attacker_miss_share`)

## Context

Deathstalker 804054 applies Anxiety 807776 (Effect[0] aura 54, BasePoints -26 + DieSides 1 = -25): "Increases the
target's chance to miss attacks by $s1%." The judge left a control share unmeasured unless it lay at least
`|expected|` points from both ends of the 0 to 60% miss clamp (`kinds/attacker_miss_share.py`, the former check at
341-345). A +25 change then needs a control share between 25% and 35%; a same-level Kobold Vermin misses about 4-6%
(lot B prove runs: 5.94% and 3.64%), so claim 312 could never be judged. A rise can only be hidden by the upper end.

## Options

- Make the check one-sided for every entry: the contract text of existing entries (Sun Cleric 572752, Felsworn)
  changes, so finished-class digests move, and a previously unmeasured control could become judged.
- An opt-in entry field that checks only the end the stated change moves toward.

## Decision

`attacker_miss_share` takes `one_sided_clamp: true`. The control share must lie inside 0 to 60% and the control share
plus `expected` must too (above 0% for a fall, at most 60% for a rise); otherwise the reading is unmeasured with the
moved share named. The contract states the checked end and the model carries `one_sided_clamp`. Absent or false keeps
the two-sided rule; a non-boolean value or the option on a full reduction is refused.

## Consequences

- Tests (`kinds/test_attacker_miss_share.py`): a 2% control judged ok with the option and unmeasured without, a
  missing change alerts, 58% + 3 unmeasured and 57% + 3 judged, the lower end for a fall, opt-in model and contract,
  refusals.
- Entries without the field keep their scenario, contract and judgement; finished-class digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/kinds/attacker_miss_share.md`.
- Sizing is unchanged: about 17,000 swings per arm for a 1-point half-width at 5% / 30% (lot B entry note); the
  pilot and run length are the lot's call.

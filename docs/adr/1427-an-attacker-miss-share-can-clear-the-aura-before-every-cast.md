# 1427. An attacker miss share can clear the aura before every cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 7 (claim 312, lot B gap G-14); shared tool change under O-12
- Extends: the `attacker_miss_share` kind (`docs/kinds/attacker_miss_share.md`, ADRs 1189, 1386, 1419)

## Context

Anxiety 807776 (aura 54, -25 hit chance, DurationIndex 8 = 15000 ms) comes from Deathstalker 804054 (RecoveryTime
90000 ms). The kind casts the spell every cycle after `reset_cooldown`, so with a 7000 ms cycle each cast lands on a
target that still carries Anxiety. In prove-33 the treatment aura read 0 at 84 of 6777 cycle ends in run 1 and 1516 of
6777 in run 2, so the guard left the claim unmeasured although the pooled shares read +25.16 and +25.04 points against
+25. Why the recast loses the aura was not traced; the reads show that a refresh does not reliably keep it.

## Options

- A cycle longer than the aura: the kind refuses it (the cycle must stay under the aura's duration), and swings after
  expiry would need their own exclusion.
- Accept the treatment reads when the aura is present on most cycles: a judgement change (the guard reads every cycle).
- Opt-in `clear_auras`: remove the listed auras from every attacker right before every treatment cast.

## Decision

`clear_auras` lists distinct spell ids and must name the judged `aura`. Right before every treatment cast (after the
pre casts, power and caster auras, with no wait), each listed aura is removed from every attacker with the harness
`set_aura` stacks 0 on the attacker (RemoveAurasDueToSpell with no caster filter, CoAGameplayTest.cpp:9495-9516). The
contract's fixture text and the model's `fixture` state it. The judge and its guards are unchanged.

## Consequences

- Tests: `kinds/test_attacker_miss_share.py` (clear_auras scenario and parse tests).
- Only entries that set it generate other steps; finished-class digests do not move.
- A swing that lands between the removal and the new aura counts in the treatment arm without the aura; the steps
  have no wait between them, so this window is the server time of the cast itself.
- Entry hint lot B: add `"clear_auras": [807776]` to the 804054 `anxiety_miss` entry (or `[804054, 807776]` if the
  mark must go too; not established).

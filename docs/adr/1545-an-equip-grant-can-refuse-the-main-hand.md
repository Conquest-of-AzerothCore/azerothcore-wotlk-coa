# 1545. An equip grant can refuse the main hand

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Polearm Training 802299 / 803832 / 807892 "Allows you to wield polearms and to wield them with a shield equipped."
`equip_grant` equips the pair's main hand in the unlearned arm and requires it to be accepted, then expects the off hand
refused. Without the rank the polearm main hand is itself refused (equip error 8, `EQUIP_ERR_NO_REQUIRED_PROFICIENCY`,
skill line 229 set), so lot G3's entries failed at the main-hand step (p26, gap G3-1). With the rank,
`Player::CanUseTwoHandWithShield` lets a Guardian hold a polearm with a shield.

## Options

- A separate kind: duplicates the equip_grant arms and verdict for one changed step.
- An `equip_grant` key `refused_hand` (`"off_hand"` by default, or `"main_hand"`). Chosen.

## Decision

- With `refused_hand: "main_hand"` the unlearned arm adds both items and sends only the main-hand equip, with
  `rejected: true`; the learned arm equips main hand then off hand, both accepted. The pair is held when the unlearned
  main hand does not hold its item and the learned arm holds both. The model carries `refused_hand` only when it is
  `"main_hand"`; any other value than the two hands is refused.

## Consequences

- Without the key the scenario, contract and model are byte-identical (Shieldlord's Strength 803738 and every finished
  class regenerate unchanged).
- Guardian 802299, 803832, 807892 with polearm 420 and shield 17190: the unlearned main hand is refused (error 8,
  the reference shield worn) and the learned arm holds polearm and shield, ok in a counted pair. The same entries
  without the key are lot G3's p26 run, which alerted at the main-hand step on all three.
- Test: `kinds/test_equip_grant.py`
  (`test_a_refused_main_hand_is_the_unlearned_arm_and_both_hands_hold_after_the_learn`,
  `test_the_default_refuses_the_off_hand_and_a_bad_refused_hand_is_refused`).

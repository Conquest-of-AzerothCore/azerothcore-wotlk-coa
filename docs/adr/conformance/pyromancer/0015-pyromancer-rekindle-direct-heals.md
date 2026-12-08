# 0015. Pyromancer Rekindle raises direct heals as well as periodic ones

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2d-2 (lot W1 fix note 805448, claim 345)

## Context

Rekindle 805448 reads "Healing done by Kindle now increases your healing done on the target `$805474s1`% for
`$805474d`, stacking `$805474u` times." Aura 805474 reads "Healing from the Pyromancer is increased by `$w1`%." Server
DBC 805474: effect 0 aura 283 (healing received from the caster), BasePoints 4 (5%), StackAmount 2, class mask
4418 / 1048584 / 1048576 (Cinderheart, Kindle, Ember Touch, Cleansing Flames, Roaring Pyre). Text and DBC put the
bonus on direct heals: +10% at 2 stacks.

The class contract makes 805474 a dummy and applies the bonus itself in its `ModifyHealReceived(target, caster)`
override. The engine calls that hook with two orders: a periodic tick passes (target, caster)
(`SpellAuraEffects.cpp`), a direct heal passes (healer, recipient) (`Unit::HealBySpell`). For a direct heal the class
code looked for 805474 on the Pyromancer, cast by the healed ally: never there. Lot W1 measured +0.03% on Ember Touch
with 2 stacks. Self heals worked by accident, and two Pyromancers who Rekindled each other got the other's bonus.

The fork already offers the unambiguous form: `UnitScript::ModifyHealReceivedFor(recipient, first, second, ...)`, which
`HealBySpell` feeds with the recipient and a periodic tick with its target (`AscensionTierSetDungeonBonuses.cpp` reads
the healer as `recipient == first ? second : first`).

## Options

- Swap the arguments in `Unit::HealBySpell`: engine file, and other CoA scripts read the present direct order.
- Restore the stock aura 283 and drop the hook: changes the present scope (every non-derived class heal against the
  DBC list), which waits for owner card Q-py-5.
- Override `ModifyHealReceivedFor` in the class script with the same body and scope.

## Decision

The third option. The Pyromancer contract script takes the healed unit from `recipient` and the healer from the other
argument; the guards (`Owner`, family 30, `Derived`) and the amount read from 805474 are unchanged.

Regression: `scenarios/pyromancer-rekindle-direct-heal-bonus.json`, level 60, 5000 spell power, two grouped allies.
Ember Touch 572894 on an ally with 1 and 2 stacks gives +5% and +10% over 0 stacks; a second ally without stacks gets
+0%; the Pyromancer healing itself with 2 stacks on itself gets +10% once; Cinderheart 502052 gives +5% and +10%; the
Roaring Pyre 704279 ticks on an ally with 2 stacks give +10% over an ally without stacks. Ratios use the mean of at
least 8 non-critical heals per arm against a half-step band; the contract states the dice arithmetic.

## Consequences

- Claim 345 is judged on direct and periodic heals.
- Rekindle's scope beyond the DBC list is unchanged and stays with Q-py-5.
- No text change; no engine file, no shared CoA file and no other class.

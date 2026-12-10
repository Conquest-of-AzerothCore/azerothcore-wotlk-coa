# ADR 1628 — A debuff resist rate can hold treatment auras

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-11-7 item 2 (lane T item T-18); shared tool change under O-12
- **Extends:** ADR 1268 (`debuff_resist_rate`), ADR 1382 (its `added` mode)

## Context

- Claim 319, Runic Tattoos: Air 802630: "and gives you a $s2% chance to resist movement impairing effects."
  Effect 1 is SPELL_AURA_MOD_MECHANIC_RESISTANCE (117) for roots, effect 2 the same for snares. The aura exists only
  after a real cast of the tattoo.
- `debuff_resist_rate` mode `added` is the right read (Ranger Dirty Fighter 705044), but its treatment arm only learns
  `spell`; the kind has no key that holds a cast aura on the caster (closing pass 2 gaps, no design could run).

## Considered options

1. A treatment cast of `spell` before the arm: the strikes, their clears and the low-health steps could end or refresh
   the aura, and a cast adds failure modes (power, cooldown, target) to a rate read.
2. A `treatment_auras` list of `[spell, stacks]` pairs set on the caster before every strike after the learn, the same
   shape as `cast_time_cut` `treatment_auras`. Chosen (M-11-7).

## Decision

- `debuff_resist_rate` takes `treatment_auras` (default empty), in every mode. In each trial after the learn
  (treatment and low-health trials, every lockout trial) the pairs are set on the caster after the cleared auras and
  the health step, before the strike. The control trials never get them. The contract names them.
- A pair needs a spell id and at least one stack; the spells are distinct and cannot be the strike spell or a cleared
  aura. Any other shape is refused at generation.

## Consequences

- Claim 319 can be read in mode `added` with `treatment_auras` [[802630, 1]]. The closing author writes the entry,
  picks a strike without a diminishing-returns group on a player, and proves it.
- Finished classes: byte-identical; without the key the steps and the contract are unchanged (`snapshots` check).
- Test: `kinds/test_debuff_resist_rate.py` `test_treatment_auras_are_held_before_every_strike_after_the_learn`.

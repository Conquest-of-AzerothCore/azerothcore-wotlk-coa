# ADR 1665 — A duration modifier in the school lockout end of the conformance tool

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Pyromancer cycle 2 designs, tool item T-1; shared tool change under O-12
- **Amends:** the `school_lockout` kind (`expiry.school_lockout_scenario`)

## Context

Constant Burning 707126 says of Spellburn 800808 "and increases its duration by $/1000;s2 sec." Its effect 1 is a flat
duration modifier (aura 107, misc 1, +1000 ms). `school_lockout` states the end as the DBC duration of
`interrupt_spell` (5000 ms), so an entry with the talent learned would alert on a correct 6000 ms lockout.

## Considered options

1. An opt-in effect index of the entry's `spell`, its amount read from the DBC.
2. A stated duration written in the entry: a number the tool could not check against the data.

## Decision

Option 1: `duration_mod_effect`. The stated end is the duration of `interrupt_spell` plus that effect's flat amount.
The effect is refused unless it is aura 107 with misc 1 and its class mask meets the interrupt spell's family flags.

## Consequences

- Claim 235 of the Pyromancer can be proven.
- Entries without the field generate the same scenarios; no server or harness code changes.

# 1556. A spell crit read promises "critical chance"

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

A state read proves a clause only when the clause names the state (`coverage.STATE_PROMISES`). The spell crit reads
`spell_done_crit_chance`, `spell_done_crit_chance_scripted` and `spell_taken_crit_chance` accept "critical strike
chance", "chance to critically" and "critically strike/struck". Guardian's Elegant Combat 804047 says "and increase
its critical chance by $524615s2%." (claim 403): 524615 Effect[1] is a SPELLMOD_CRITICAL_CHANCE modifier on Ram, read
by `spell_done_crit_chance_scripted`, but "critical chance" matches none of the words, so a passing read stays data.
Mentor decision M-7 (claim 403) asks for `critical chance` on that metric. Its earlier clause names no crit, so a
`promise_of` (ADR 0707) cannot lend the words.

## Considered options

1. Add `critical chance` to `spell_done_crit_chance_scripted` only. Rejected: the three spell crit reads share one
   promise on purpose (tests pin `spell_taken_crit_chance` and the scripted read to `spell_done_crit_chance`).
2. Add `critical chance` to the shared promise of the three spell crit reads. Chosen.
3. Add it to `CRIT_WORDS`, which melee, ranged and owned-creature crit reads also use. Rejected: wider than the claim
   needs.

## Decision

`coverage.SPELL_CRIT_WORDS` is `CRIT_WORDS`, "critically strike/struck" and `critical chance`; the three spell crit
reads use it. The learned-contrast rule, the partner rule of the scripted read (`PARTNERED_CONTRASTS`) and
`conditional_text` are unchanged, so a conditional "critical chance" clause still needs a gain arm and a zero-gain
arm.

## Consequences

- Only one ledger clause of every class names "critical chance" (Guardian 804047, scanned 2026-12-04), so no other
  clause changes evidence; generated scenarios do not depend on the promise.
- Guardian entries 804047 `ram_crit` (+10 after a Ballad proc) and `ram_crit_no_ballad` (0 without the Ballad) prove
  claim 403.
- Test: `test_coverage.ScriptedCritPartnerTest.test_a_critical_chance_wording_is_promised_and_still_needs_both_arms`.

# 1357. counter_transform kind: a spell replaced after a stated count of casts or critical strikes

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-16; mentor M-r3-10 and M-r6-9 (D6); contributor-owned kind module (ADR 0581)

## Context

Ranger Falconstrike 573060 ("Every 5th Quick Shot within $573248d transforms into Falconstrike.", claim 154) and Dirty
Fighter 806978 ("Every 2nd critical strike with Skullpiercer or Assault within $684329d now transforms your next
Assault within $681787d into Sucker Punch.", claim 399) count casts or critical strikes and then replace a spell on the
action bar. The metric `temporary_spell_replacement` existed (`Player::GetTemporarySpellReplacement`, which returns
the original spell when nothing replaces it), but no kind drove a counter to its threshold.

Server paths: `AscensionRangerFalconstrike.cpp` stacks the counter 573248 on each Quick Shot cast and, once its stacks
plus one reach its `StackAmount` (5), casts the ready aura 573338, so the fifth Quick Shot press is Falconstrike
and the replacement shows after four casts. `AscensionRangerDirtyFighter.cpp` adds a stack of 684329 on each
critical Skullpiercer or Assault hit and at two stacks casts 681787, which replaces the Assault ranks by Sucker Punch
681235; casting Falconstrike or Sucker Punch clears the replacement.

## Decision

- A kind module `counter_transform` (opt-in). The count N is read from the quote's one "Every Nth" token. `transforms:
  itself` (the Nth counted cast is the replacement: it shows after N - 1 casts) requires a quote without "transforms
  your next"; `transforms: next` (it shows after N) requires one with it.
- Control: N counted casts without the talent, no replacement after any. Treatment: the talent learned, no
  replacement before the threshold cast and the stated replacement after it. The replacement is then cast and the
  read must show no replacement again. The scenario never learns the replacement itself.
- `force_crit` sets the crit rating and the matching hit rating to 100000 (the `last_application_expiry` precedent)
  and reads the counted spell's critical damage events after each cast; a count that does not rise by one per cast is
  unmeasured, not judged.
- A counted or replacement spell whose DBC row names a `CasterAuraSpell` gets it from a `set_aura` step before each
  cast (Skullpiercer 802036 needs Advantage 804329). The scenario contract names that fixture (G-21 point 6, mentor
  M-r8-4): a precondition that is not the subject of any check. A seeded test asserts the sentence.
- The evidence metric `counter_transform_casts` is registered as `event` in the kind's `METRIC_EVIDENCE`.

## Consequences

- Run 20261127-184241 (temporary class-file entries; server 16d5a285db8b+; scenarios and verdicts in the tool lane's
  plan folder `tool4/d6`): Falconstrike: control 5 x 572732; treatment 572732 x 3 then 806443 after the fourth Quick
  Shot; 572732 again after casting Falconstrike (ok). Dirty Fighter with forced ranged crits on Skullpiercer 802036
  (cumulative critical hits 1, 2, 3, 4): control 803108 twice; treatment 803108 then 681235 after the second critical
  hit; 803108 again after casting Sucker Punch (ok). The mutant counting Skullpiercer for Falconstrike never
  transforms and alerts. A repeat of the Dirty Fighter scenario (run 20261127-184329) reads the same, ok.
- Run 20261127-184057, before the forced hit rating and the crit reads, read no Dirty Fighter transform after two
  casts; its cause was not observed (the scenario then read no damage events). The crit reads now turn such a run
  into `unmeasured`.
- "Using a Horn instantly transforms Quick Shot" (claim 161), the counter windows ($573248d, $684329d, $681787d) and
  Sucker Punch's damage and Advantage are not covered by this kind.
- No existing scenario changes; the finished classes regenerate byte-identical.
- Tests: `kinds/test_counter_transform.py`.

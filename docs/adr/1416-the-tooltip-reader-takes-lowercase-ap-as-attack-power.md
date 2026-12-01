# 1416. The tooltip reader takes lowercase $ap as attack power

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 5 (lot D claim 348, coordinator); shared tool change under O-12
- Amends: the "lowercase `$ap`" exclusion of `docs/tooltip-reading.md`

## Context

Wraithblade 806823: "Strike for $s3% Weapon Damage plus ${$m2+0+$sp*0.625+$ap*0.18} Shadow damage". The reader took
`$sp`, `$bh`, `$pl` and the lowercase school powers, but only `$AP` in upper case (`Tooltip.caster_value`), so the
Shadow part of 806823 was unreadable and its data label `806823 effect_value #1` could not pass (lot D gaps.md). The
tool test pinned `${$ap*2}` as unreadable. How the 3.3.5a client resolves a lowercase `$ap` was not checked against the
client source in this session (the decompilation is not on this machine).

## Options

- Keep `$ap` unreadable: claim 348's data check stays unreadable.
- Read `$ap` as `$AP`, as the reader already does for the other lowercase caster variables.

## Decision

`Tooltip.caster_value` reads `ap` like `AP`. `$RAP` and the other variables are unchanged.

## Consequences

- `test_tooltip.py` `test_unsupported_patterns_are_reported_verbatim`: `${$ap*2}` now reads 400 (fixture AP 200)
  instead of being unreadable.
- Finished classes: no finished class file, fixture class file or snapshot holds a lowercase `$ap`, and no spell id
  named in a finished class file has one in its served `Description`/`ToolTip` (scan of the server DBC set with streamed
  texts; the one match, 1826, is a number in prose, not a spell of those files). Their digests are checked by the
  source stage.
- Documented in `apps/coa-gameplay-test/conformance/docs/tooltip-reading.md`.
- The weapon part of 806823 (effects 121, 2, 31) stays unmodelled; see the tool-lane design note for batch 5.

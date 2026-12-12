# 0007. Consuming Blade Gore critical strike chance follows the DBC

- Status: accepted (mentor M-4-A3, 2026-12-02)
- Date: 2026-12-02

## Context

Consuming Blade `707388`, claim 203: "Increases the critical strike chance of Gore by $s1%". Spell.dbc
(`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Effect[0] aura 107 MiscValue 7, BasePoints 29 + DieSides 1 = 30;
Effect[1] expertise 4 + 1 = 5. The class contract wrote the crit effect with 25 points when #4845 found no effect rows
for `707388` and used the community text (bindmysoul, 2026-07-22: "by 25%"). The installed DBC now carries the row
and governs over the older community text. Lot W's prove p18 read +25 against +30, both runs. Rank 2 `707839` is not
rewritten and reads +60. No usable live read.

## Options

- Keep 25 (the older community text).
- Stop rewriting the crit effect and use the DBC row as it stands.
- Keep the rewritten effect (Gore class mask, expertise) and set its amount to 30.

## Decision

The contract keeps its rewritten effects and sets the Gore crit amount to 30, the DBC value. The expertise effect (5)
and the Gore class mask are unchanged. Only the class code changes.

## Consequences

- Gore gains 30% critical strike chance with rank 1.
- Regression: catalog scenario `knight-of-xoroth-consuming-blade-crit-and-expertise` asserts +30 and cites the DBC;
  the lot W behaviour `707388 crit_gore` reads +30, both runs of lane F2 prove f1.

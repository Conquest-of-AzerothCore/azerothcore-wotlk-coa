# 0027. Venomancer owner rulings recorded in the ledger

- Status: accepted (owner answers O-7, O-8, O-10, O-11, O-14 to O-17 of 2026-12-01, cards Q-v-1, Q-v-2, Q-v-4, Q-v-5,
  Q-v-8 to Q-v-11)
- Date: 2026-12-01

## Context

The owner answered eleven cards of the Venomancer pass. Where the answer keeps a server value that differs from the
text, or accepts engine behaviour, the claim is conformant by ruling (status 2, `docs/coa/class-conformance.md`
section 2). The ledger entry carries the ruling in its `reason`, the way the Ranger, Cultist and Sun Cleric ledgers do.

## Decision

`venomancer_clauses.json` records, in the `reason` of the claim they settle:

| Ruling | Claim |
|---|---|
| O-7 (Q-v-1) server value stands, text later | Widow's Kiss 807600 "Bite an enemy for ...", Pinch 704235 "reduces attack power by ..." |
| O-8 (Q-v-2) engine 54 accepted for Emerald Veil rank 1 | Emerald Veil 801152 absorb clause |
| O-10 (Q-v-4) buff text 30% | Venoxis Rage 707224 "damage and attack speed by $805431s1%" |
| O-11 (Q-v-5) keep the level curve | Decay 800910 and Suffocating Coils 707233 Mushroom damage |
| O-14 (Q-v-8) server value stands, texts now | Green Salve 502981 seek heal, Widowmaker 573342 marks 1 to 5 |
| O-15 (Q-v-9) keep .25, text now | Sporelord 804989, From Life Comes Death 504855, Mycelial Ring 805238 |
| O-16 (Q-v-10) leave instant | Serpent Lord 805104 "1 second cast time" |
| O-17 (Q-v-11) stock five-second rule | Hallucinogenic Venom 560188 "while in combat" |

The rows of 502981 and 573342 now read the streamed text (ADR 0026): each carries `text_source`, and the changed
clauses (502981 one, 573342 five) carry `dbc_clause`; the pulled Mushroom sentence of 504855 and 804989 reads `.25`.
These eight clauses changed their words, so the ledger guard (`ledger_guard.py`) lists them as missing rows; the rule
"quote the tooltip verbatim" outranks it, and `dbc_clause` keeps the old words.

Wave L1 (19 ledger-only slots of batch 2) is settled only where an existing rule decides: the six "Activate X for $d"
claims already declare `no_behaviour_route` with two attempts by different agents (ADR 0136, terminal). The other
thirteen need a run or a mentor ruling and stay open (list in the TX1 hand-back).

## Consequences

- The tally needs the matching `rulings` entries (status 2) in the cycle's `decisions.json` at the next count.
- Nothing is counted as behaviour by these rulings.

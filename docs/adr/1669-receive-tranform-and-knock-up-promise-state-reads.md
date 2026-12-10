# ADR 1669 — "Receive", "tranform" and a knock-up promise state reads

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-C item 2 (mentor M-10-2, M-10-3); shared tool change under O-12
- **Extends:** ADR 1660 (promise words)

## Context

- Thunderkeg 807849, claim 414: "Players in your party or raid may interact with it to receive $807850s1 tankards of
  Thunderale." The entry `keg_ally_ale` reads `item_count` 0 then 5 on a grouped ally (ok in both runs of lot X p17),
  but `item_count` was promised by `creat|brew|conjur` only, so the claim audited as data.
- Tempest Calling 707615, claim 268: "... tranforming your Conjure Storm into Updraft and Call Lightning into
  Aeroblast." The entries `conjure_to_updraft` / `call_to_aeroblast` read `temporary_spell_replacement` with a learned
  contrast (ok in both runs of lot W p01). The audit read the claim as data because the clause matches none of
  `transform\w*|replac\w*|last \w+ consumed`: the server text misspells "transforming".
- Whirlpool 526362, claim 80: "After $t3 sec, enemy players in the area are knocked up into the air." `position_z`
  was promised by `teleport\w*` only (lot X gap 4).

## Considered options

1. New entries with other metrics for 414 and 268: the entries already measure the promise.
2. Add the words to `coverage.STATE_PROMISES`. Chosen: `item_count` gains `receiv\w*`; `temporary_spell_replacement`
   reads `trans?form\w*`; `position_z` gains `knock(?:s|ed|ing)?(?: \w+){0,3} up|into the air|lift\w*`.

## Decision

- The three rows above. No other metric changes.
- Claim 80 is proven by events, not by `position_z`: on a client-controlled player `Unit::KnockbackFrom` sends
  SMSG_MOVE_KNOCK_BACK and moves nothing on the server (guide section 2 item 4). The tried `position_z` read stayed at
  57.3053 at 3.5 s in both runs. The entries read the packet on the enemy player: none at 2.5 s, one at 3.5 s, vertical
  speed -15 (upward), horizontal 0.2.

## Consequences

- A ledger scan of every finished class, Bloodmage and Stormbringer shows the texts the new words reach; the audits of
  the 16 finished classes against the records repository are identical before and after. In Stormbringer only
  claims 268 and 414 change (data -> behaviour).
- Tests: `test_coverage.py` (`test_an_item_count_is_promised_by_a_receipt`,
  `test_a_spell_replacement_read_is_a_state_that_the_last_tonic_promises`,
  `test_a_height_is_a_state_read_where_the_clause_promises_a_knock_up`). Doc: `docs/clause-ledger.md`.

# ADR 1708 — A gained CoA rank takes over the buttons of the rank it follows

- **Status:** accepted (provisional number, renumbered at merge)
- **Date:** 2026-12-15
- **Decided by:** owner ruling, 2026-12-15 (decision page option B): "Swap only the buttons: after each rank
  learned, the server puts the new rank on the buttons that held the old one; the old ranks stay in the spellbook."
  Open questions Q1 = automatic progression and Book purchases, Q2 = no repair, Q3 = inactive slots too (taken for
  the owner to confirm); re-learning owned ranks is not a gain (controller decision after review, 2026-12-15)
- **Related:** #15847

## Context

- CoA class spells gain ranks through `AscensionProgression::Ranks` (2712 rank rows for classes 12-32): the
  automatic progression sync when `CoA.AutoProgression` is on or the Book's restore request, the purchased-rank
  restore, and Book of Ascension purchases (`CoA.AutoProgression` ships as 0, so players buy ranks there).
- `Player::addSpell` supersedes a lower rank, and the client swaps its buttons on `SMSG_SUPERCEDED_SPELL`, only when
  the spell is not stackable with its ranks. `SpellInfo::ComputeIsStackableWithRanks` keeps every non-passive
  mana or health cost spell stackable, so such a CoA rank arrives as `SMSG_LEARNED_SPELL` alone and the bar keeps the
  old rank (Etching of the Dextrous 561237 -> 561238 in #15847).

## Options

- A. Supersede: make CoA progression ranks non-stackable. Lower ranks leave the spellbook and downranking is lost.
  Rejected by the ruling.
- B. Buttons only (chosen): keep every rank known and active, and move the buttons.
- Q1, which gains count: (A) the automatic sync only; (B) every CoA progression rank gained, including Book
  purchases and GM or harness learns; (C) automatic progression and Book purchases, without GM and harness learns
  (chosen). Under every option, re-learning a rank the character already owned is not a gain: a specialization or
  slot switch removes talent-entry spells with their rank chains and re-learns the ranks one at a time, so counting
  those re-learns would walk a deliberate downrank up to the top rank.
- Q2, bars that already hold an old rank: (A) no repair (chosen); (B) a one-time login pass to the top rank, which
  would also undo deliberate downranks.
- Q3, inactive specialization slots: (A) rewrite their stored bars too (chosen); (B) the active bar only, which lets
  the old rank return on the next slot switch.

## Decision

- Every learn of a progression rank by a CoA class character (12-32) that is not a Wildcard hero is given a
  `RankGainSource`, and `AscensionClassService::RankGainMovesActionButtons(RankGainSource)` alone decides whether it
  moves buttons. Q1 is flipped there:
  - `AutomaticProgression` (moves): learned inside `SynchronizeProgression` (level-up, login, the Book's restore
    request), tagged by a `RankGainSourceScope`.
  - `BookPurchase` (moves): claimed by `OnPlayerLearnTrainerSpell`, which the Book of Ascension and
    `Trainer::TeachSpell` call after the learn.
  - `OwnedRankRestore` (never moves): the rank is already listed in `core.ascension_purchased_ranks`, the record of
    every rank the character owned (written before a specialization switch removes ranks, at each progression sync,
    and by the Book for its purchases). This covers `RestorePurchasedRanks` after a specialization or slot switch,
    at login and after a prestige, and the Book's free restore of previously learned rows. Loading the character
    uses `addSpell` without the learn hook and never reaches the rule.
  - `DirectLearn` (does not move): any other learn, such as GM `.learn` and the harness `learn`. It is decided one
    tick after the learn, when no Book purchase claimed the rank. Harness `learn` steps are fixture setup that
    author their own bars, so they keep the bars they set.
- `OnPlayerLearnSpell` (it runs only when `addSpell` kept the lower ranks active) classifies the learn; the decision
  runs at once for automatic progression and owned ranks, at the trainer hook for a purchase, and one tick later for
  a direct learn.
- The rule applies when the gained spell is a progression rank, no higher rank of its chain is known, and the
  highest known lower rank is active. Only spell buttons holding exactly that rank move to the gained rank
  (`IsButtonOnRank`); a button on a deeper rank stays. Several ranks gained in a row step one rank per learn.
  Because restores never move, a deeper rank also stays through a specialization switch and back.
- Live bar: the buttons are rewritten and saved with the character; the client receives one `SMSG_ACTION_BUTTONS`
  state 1 after the `SMSG_LEARNED_SPELL` of the new rank, as `ReplaceSpellOnActionButtons` does in
  `Player::addSpell`: at the end of a progression batch, from the trainer hook after a purchase, or one tick after a
  direct learn if `DirectLearn` is switched on. An open `ActionButtonsBatchScope` swallows it during a slot switch.
- With `GainedRankRewritesStoredSlotBars` (Q3), the stored records of the other specialization slots
  (`core.ascension_slot.<n>`) and every stored archetype bar (`core.ascension_bar.<spec>`,
  `core.ascension_slot.<n>.bar.<spec>`) get the same exact replacement.
- Nothing repairs bars saved before this change (Q2).

## Consequences

- Stock classes, Wildcard heroes, pet bars, macros and superseding ranks keep their current behaviour.
- A GM `.learn` or a harness `learn` of a progression rank moves no button.
- Ranks re-learned after a prestige are owned ranks and move no button; the prestige module places them through
  its own remembered bar.
- A button that holds a temporary replacement of the old rank is left to the talent replacement system.
- The client's drawing of a mid-session state 1 list is relied on through existing precedents (talent
  replacements, removed-spell reconcile); it has no client lab observation for this case.
- The order of the learn and bar packets is not observable in the gameplay harness, which keeps per-opcode
  counts and payloads only.
- Regression: gameplay scenario `runemaster-rank-up-moves-action-buttons-15847` (Book purchases, the restore through
  a specialization switch and back, a direct learn).

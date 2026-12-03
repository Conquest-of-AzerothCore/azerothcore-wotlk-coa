# ADR 1509 — A critical block rate can cast its summons before every window

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-5-B (tool item T4, claim 94); shared tool change under O-12
- **Extends:** ADR 1310 (`critical_block_rate` proves the chance and the doubled blocked amount)

## Context

- Demonic Bulwark 573066, claim 94: "Chance to trigger is increased by $805916s3% for each Hellfire Imp you have
  active." The aura amount is `30 + 3 x` the caster's live Hellfire Imps (`AscensionXorothContracts.cpp:588-589` at
  application, `AscensionXoroth.cpp:212-213` on the 250 ms refresh; 805916 Effect[2] BasePoints 2 + 1 = 3).
- Lot D proved the 30% base with `critical_block_rate` (prove p2j) but could not bring real imps: the kind has no
  setup cast, and the `critical_block_chance` readback is data (`c1/lot-d/progress.md`, p2j).
- A Hellfire Imp from Call: Hellfire Imp 804883 lives 12 s (805966 SpellDuration 29); the kind's arms run 10 s windows
  for minutes, so the imps must be cast again before every window, and the previous ones must be gone first.

## Considered options

1. A fixed `phase_auras` fixture of 573066 at 36: no imp, the per-imp term is assumed, not read.
2. `metric_delta` with `setup_casts` and the `critical_block_chance` readback: data (G-21 point 1), lot D's gap.
3. `setup_casts` in `critical_block_rate`, repeated per window, with the creature count read around every window.
   Chosen: real summons, the existing rate judge, and a count that voids rather than misjudges.

## Decision

- `kinds/critical_block_rate.py` entry key `setup_casts` `{"spells", "wait_ms", "creature": {"entry", "count"},
  "gap_ms"?}`: before every combat window of both arms, wait `gap_ms`, cast each spell at the caster after a
  cooldown reset and wait `wait_ms`; the spells are learned with `learn`. `owned_creature_count` of the entry is read
  right before and right after every window; a count other than `count` or a missing read voids the arm. Contract
  sentence. Refused shapes listed in the kind doc.
- `classes/knight_of_xoroth.json`: `573066 behaviour_metric_delta crit_block_rate_imps` (two 804883 casts 1600 ms
  apart, 3000 ms gap, 6 s windows: the first imp is 9.2 s old at the window end, the previous window's last imp 13.8 s
  at the next start; 1 control window, 30 treatment windows, 8 parts, expected 36%).

## Consequences

- Claim 94 is proven by `crit_block_rate_imps` (prove `t4-4`); its `effect_value 805916e2` readback moves to the
  claim's dropped labels in the ledger work copy.
- Finished classes regenerate byte-identical (Cultist and Starcaller `critical_block_rate` entries do not use the key;
  the model and contract are unchanged without it).
- Test: `kinds/test_critical_block_rate.CriticalBlockSetupCastsTests` (casts, gap and reads around every window of both
  arms, the learn before the gate; the key absent leaves scenario and model unchanged; judge: 36% passes, 30% (imps
  ignored), 33% and 39% alert, a count of 1 or 3 or 0 or a missing read is `unmeasured`; refused shapes).
- Doc: `docs/kinds/critical_block_rate.md`.

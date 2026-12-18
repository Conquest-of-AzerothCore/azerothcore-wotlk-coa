# 0085. Study of Death reduces Unholy Frenzy on a 35% proc chance without a global ICD

- Status: accepted
- Date: 2026-12-17

## Context

`Study of Death` (`704721`) states: "Frost and Physical damage dealt by your Undead minions now reduces the cooldown of Unholy Frenzy by `$/1000;302597S1` sec. Each Abominations or Decaying Collosus active causes damage dealt by your Undead minions to reduce the cooldown by an additional 1 sec."

Previously, PR `#15757` (`182e422f0a`) removed the 1 s global internal cooldown (`State.cooldowns`) so rapid Physical and Frost hits from multiple minions could each proc the reduction. Without an additional gate, every eligible minion hit reduced `Unholy Frenzy` (`805029`, 120 s cooldown with `Unstoppable Frenzy` `573426`) at a 100% rate, resetting `Unholy Frenzy` every 7.0–9.4 s in Rexxar combat logs (`Nazarik` vs Rattlegore).

## Live evidence

1. **Spell.dbc**: Spell `302597` (`Study of Death`, `Effect[0] = 165` mod recovery by `-500 ms` on `805029`) carries `ProcChance = 35`.
2. **Archived live combat logs (`coa-log-history`, May–August 2026)**:
   - Across 165 non-infinity `Unholy Frenzy` cooldown intervals paired with eligible Physical/Frost minion damage events:
     - Any global ICD `>= 0.25 s` is refuted by observed interval reductions faster than `0.5 s` per 0.25 s.
     - Fixed per-hit proc rates `<= 25%` are refuted (rates below `0.25` produce impossible intervals, while higher rates are bounded by the upper envelope).
     - `35%` per Physical/Frost minion damage event (`302597` `ProcChance = 35`, no global ICD) matches both the live non-M+ upper envelope (`0/64` impossible intervals, `max ratio = 0.95`) and the live M+ upper envelope (`0/101` impossible intervals, `max ratio = 1.00`).

## Considered options

1. **35% proc chance per Physical/Frost minion hit (`study && roll_chance_i(study->ProcChance)`), no global ICD**: matches `302597` DBC `ProcChance` and the full live interval envelope. Recommended.
2. **1 s or 250 ms global internal cooldown**: refuted by live intervals and breaks rapid multi-minion scaling.
3. **100% deterministic proc rate (keep `#15757` unchanged)**: resets a 120 s cooldown in 7–9 s, contradicted by live logs.

## Owner ruling (2026-12-17)

Option 1 accepted: `Study of Death` (`704721`) rolls `302597` `ProcChance = 35` (35% per eligible Physical/Frost minion damage event) with no 1 s global ICD. Affected deterministic conformance checks and gameplay tests move to statistical bounds matching a 35% proc rate.

## Decision

- `src/server/coa/AscensionNecromancerEvents.cpp`: gate the `805029` `Reduce(...)` call inside `aura_ascension_necromancer_event::Proc` on `SpellInfo const* study = sSpellMgr->GetSpellInfo(302597); study && roll_chance_i(study->ProcChance)`.
- `apps/coa-gameplay-test/conformance/triggers.py` & `compare.py` & `kinds/cooldown_clear_time.py`: support optional `proc_chance` on `cooldown_delta` minion entries and `cooldown_clear_time` entries so expected per-event cut scales by `p` with a 99.9% (`3.29 * SE`) normal-approximation binomial margin around `expected * p`.
- `apps/coa-gameplay-test/conformance/classes/necromancer.json`: add `"proc_chance": 0.35` to `triggers[18]` and `behaviours[237]`, and widen the gate waits on `triggers[14]` (`170000 ms`) and `triggers[15]` (`150000 ms`) so both pass reliably at 35%.
- `apps/coa-gameplay-test/scenarios/necromancer-study-of-death-rogue-command.json`: accumulate three consecutive `Command: Skeletal Rogues` (`504318`) bursts (60–90 Physical hits over ~4.2 s) and assert the net `805029` cooldown drop lies strictly between the 1 s global-ICD ceiling and the 100% deterministic rate.

## Consequences

- Expected reduction per eligible minion hit becomes `0.35 * 500 ms = 175 ms` baseline, or `0.35 * (500 + 1000 * Abom/Colossus)` ms.
- `704721` passes deterministic cooldown-gate checks at longer gate waits (`170 s` and `150 s`) and probabilistic cut checks with zero code changes to non-Necromancer classes.

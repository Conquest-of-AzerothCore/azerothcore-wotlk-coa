# ADR 1520 — A minion proc can read the presence of its proc aura

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-8-D3 / M-8-F1 item 3 (tool item T7); shared tool change under O-12
- **Extends:** ADR 0340 / ADR 0343 (minion procs, `aura_on_minion`)

## Context

- Hellfire Reprimand 706565 (claims 185, 186): "Your Hellfire Imps now have a $h% chance on hit to launch a
  firebolt". Its two effects are `SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS`, but the Hellfire Imp 50301 is a
  summon its owner does not list in `m_Controlled` (`SpellAuras.cpp:2976-2990`), so 706565 never reaches it. The proc
  runs through 800443, which the imp gets at summon (`AscensionXorothSummons.cpp:156`) and whose handler checks
  `player->HasSpell(706565)` and rolls its chance (`AscensionXorothEvents.cpp:47-49`).
- Lot D4 measured 3391 events in 16748 trials (0.2025 against 20, baseline 0 in 22), but every part read the
  `aura_on_minion` presence (50301 holding 706565) at 0, so the rate was voided.

## Considered options

1. Drop the presence read: a part where the imp lost its proc aura would still be judged.
2. An opt-in key naming the creature entry and the spell whose presence stands for the proc aura. Chosen (M-8-D3).

## Decision

- `presence_read: {"entry", "spell"}` on a `procs` entry with a minion trigger and `aura_on_minion` replaces the final
  aura read by `owned_creature_count` of `entry` holding `spell` cast by the caster. A read of 0 leaves the part
  uncounted, as an absent aura does; the comparison names the minion and the spell.
- Refused without a minion trigger and `aura_on_minion`, or with ids that are not two positive integers.

## Consequences

- Lot E5a reruns the D4 706565 entry with `presence_read: {"entry": 50301, "spell": 800443}`. In the generated part
  the last imp raise precedes the final read by 6000 ms of waits, inside the 12 s imp duration.
- Entries without the key generate and judge as before; no finished class sets it, so finished classes regenerate
  byte-identical (snapshot suites).
- Tests: `test_presence_read.py` (the read and the model with the key, the passive read without it, refusals; an ok
  verdict with the imp present, a mutant that procs more often alerts, a part without the imp's aura is not counted).

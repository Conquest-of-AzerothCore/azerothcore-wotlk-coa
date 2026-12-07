# ADR 1586 — Charm casts after the trigger and evidence rows for control reads

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-g (claims 378 and 379); shared tool change under O-12
- **Extends:** ADR 1575 (`after_trigger_casts` pet casts)

## Context

- Claim 378: Build: Destructo-Bot 804673 "Build a Destructo-Bot that you can see through and directly control."
  804673 summons 50300 with SummonProperties 65 (SUMMON_CATEGORY_PUPPET), so `Puppet::InitSummon` possesses it
  (`SetCharmedBy(owner, CHARM_TYPE_POSSESS)`): the caster's charm, mover and viewpoint become the bot. The harness
  reads them as `charm_entry`, `controls_self` and `viewpoint_entry`; the first two had no evidence class in
  `coverage`, and the `viewpoint_entry` promise ("vision", "sight", "eye") did not name "see through".
- Claim 379: "The bot is capable of exploding, dealing massive Fire damage to enemies nearby and disorienting them for
  $802176d." Self-Destruct 802176 is the bot's spell (creature_template_spell 50300). The harness `cast_charm` step
  sends a pet cast request from the charmed unit, but `after_trigger_casts` offered it only for the pet.

## Considered options

1. A creature `cast` by a bound owned unit (`Creature::CastSpell`, triggered): skips the request path a controlling
   player uses.
2. `after_trigger_casts` `charm: true` (the `cast_charm` step from the charmed unit), and `coverage` rows for the
   control reads. Chosen.

## Decision

- `after_trigger_casts` items take `charm: true`, with only `spell`, `delay_ms` and `in_before`: a `cast_charm` step
  without `pet` or `target`, no cooldown reset, no caster fixture.
- `coverage.METRIC_EVIDENCE` lists `charm_entry` and `controls_self` as `state`, promised by "control", "possess"
  (and "charm" for `charm_entry`); the `viewpoint_entry` promise adds "see through".

## Consequences

- Claim 378 gets `804673 behaviour_metric_delta bot_viewpoint`, `bot_charm` and `bot_mover` (prove g1: 0 to 50300,
  0 to 50300, 1 to 0; ok in both runs).
- Claim 379 gets `804673 behaviour_metric_delta bot_disorient` (802176 on the dummy at 2700 ms, gone at 3300 ms) and
  `bot_explodes` (at least one 802176 hit from 50300 on the dummy); ok in both runs. The damage amount ("massive") is
  not judged.
- Entries without `charm` generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_after_trigger_casts.py` (`AfterTriggerCharmCastTests`), `test_coverage.py`.

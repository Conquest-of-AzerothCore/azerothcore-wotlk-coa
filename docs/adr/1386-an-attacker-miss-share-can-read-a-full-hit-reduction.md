# 1386. An attacker miss share can read a full hit reduction

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1189](1189-a-hit-chance-debuff-is-read-on-the-attackers-miss-share.md) (attacker miss share)

## Context

Ranger Dust Toss 807820 (claim 416): "Throw dust in an enemy's eyes, reducing their chance to hit by 100%". Its
Effect[0] is aura 333 `SPELL_AURA_ASCENSION_MOD_HIT_CHANCE_ALL_PCT`, BasePoints -1001 + DieSides 1 = -1000, on the
enemy target for 4000 ms. `AuraEffect::HandleAscensionModHitChanceAll` calls `HandleModHitChance` and
`HandleModSpellHitChance`, so on a creature the amount reaches `m_modMeleeHitChance`, the term
`Unit::MeleeSpellMissChance` subtracts from the attacker's hit. `attacker_miss_share` (ADR 1189) had three limits
for this claim (Ranger s6b):

- it accepted only aura 54;
- it required `expected` to equal the DBC amount, and refused to judge a control share within `expected` points of
  the 60% miss clamp, so a 100 point reduction (1000 in the DBC) could never be judged;
- it had no fixture for the caster's stance: Dust Toss's `Stances` require form 30 (Elude 801345).

A first run (tool17 prove-01) also showed that a settle under the cast's `StartRecoveryTime` (1000 ms) lets the
global cooldown refuse the first cycle's cast: the harness `reset_cooldown` is `RemoveSpellCooldown`
(`CoAGameplayTest.cpp:9632`) and leaves the global cooldown running.

## Decision

- Aura 333 is accepted beside aura 54.
- Full reduction: `expected` 100 reads the tooltip's "by 100%" as the loss of the whole chance to hit. The quote
  must carry `100%` and the DBC amount must lower the hit chance by at least 100 points. Every treatment swing is
  expected to miss: the treatment miss share is judged against 100% with the taken-outcome 99% interval and the band
  of 5 points; the control share must lie below 95%. The engine's 60% miss clamp is not part of the expectation.
- `caster_auras`: auras set on the caster right before every treatment cast and cancelled right after it, a named
  precondition fixture of the cast that never lasts into the counted swings (Elude is a stealth; cancelling it keeps
  the attacker able to see and strike the caster).
- A settle or a cycle under the cast's `StartRecoveryTime` is refused.

## Consequences

- Entries without `caster_auras` and with an `expected` other than 100 keep their scenarios and models
  byte-identical; the existing entries' settles (3000 to 13000 ms) and cycles (5000 to 8000 ms) lie above their
  global cooldowns, so no finished entry is refused (classes 13, 14, 15, 19 and 19 with `--stack`, 23, 25 and 27
  regenerate byte-identically, tool17).
- The Wald interval of a share of exactly 100% has no width: with at least 100 treatment swings, a server whose true
  share is 94% passes all of them with probability 0.2%, 90% with 2.7e-5.
- Tests (`kinds/test_attacker_miss_share.py` `FullReductionTests`): the cast framed by the caster aura, the model and
  contract of a full reduction, a plain entry unchanged, every swing missing passes, a 60% share and an unchanged share
  alert, a near-full control or a short arm unmeasured, malformed entries and a settle under the global cooldown
  refused.
- Ranger tool17 prove-02: see `flow/tool17/progress.md` (entry `flow/tool17/entries-dust-toss-miss.json`).

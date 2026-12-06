# ADR 1577 — `shifted_control` `modified`: a flat modifier of a penetration effect as the shift

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** designs-m5 (lane T3 item T3-f, claims 166 and 224); shared tool change under O-12
- **Extends:** ADR 1281 (`metric_delta` `shifted_control`)

## Context

- Hacking the Enemy 705796 ("grants you $s2 increased spell penetration") is a SPELL_AURA_ADD_FLAT_MODIFIER
  (SPELLMOD_EFFECT2, -10) on Piercing Augmentation's passive 653235, whose Effect[1] is the
  SPELL_AURA_MOD_TARGET_RESISTANCE. `shifted_control` derived its shift only from a MOD_TARGET_RESISTANCE effect, so a
  talent that raises an existing penetration could not be judged.

## Considered options

1. A harness read of the total MOD_TARGET_RESISTANCE on the caster: a C++ change (G-39 owner go), and still a
   readback.
2. A `phase_aura_amounts` fixture for 653235 with the modified amount: it would state the expected amount instead of
   letting the server compute it.
3. An optional `modified: [spell, effect]` key: the shift spell may then be a flat modifier of that penetration
   effect, its points (at the caster level) the shift, checked against the DBC (aura 107, matching SPELLMOD_EFFECTn
   or ALL_EFFECTS, same family, intersecting class mask). Chosen.

## Decision

- `modified` names the penetration effect; the effect must be a MOD_TARGET_RESISTANCE of the entry's school. With it,
  `shift_spell` must be a flat modifier of that effect; without it, a flat modifier is refused as before.
- The judge, reads and fixture are unchanged: the control arm carries the unmodified penetration, the treatment the
  modified one, and the shifted control lowers the dummy's resistance by the modifier's points.

## Consequences

- Claim 224 (705796 `spell_pen_more`, shift 10) gets an event entry; claim 166 (653234 `spell_pen`, shift 32) uses
  the unchanged option.
- Entries without the key generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_shifted_control.py` (`ShiftedControlModifierTests`).

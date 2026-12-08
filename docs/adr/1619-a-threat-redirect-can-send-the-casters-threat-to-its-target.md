# ADR 1619 — A threat redirect can send the caster's threat to its target

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Runemaster mentor rulings M-2-8 and M-4-10 (lane T item T-5); shared tool change under O-12
- **Extends:** the `threat_redirect` kind (Templar Barrier of Light 805417)

## Context

- `threat_redirect` models an ally's threat going to the caster: the ally attacks the dummy before and after the
  caster casts the spell at itself, and the ally's threat must move to the caster.
- Leyline Adjustment 561265 (claim 126, "redirect the threat you generate for $d to the targeted party member")
  works the other way: Effect[0] 130 SPELL_EFFECT_REDIRECT_THREAT at TARGET_UNIT_TARGET_PARTY registers the
  caster's threat for the target (`Spell::EffectRedirectThreat`). Lot S p08 read the ally's own threat in both arms
  (176 and 174), which cannot show it.

## Decision

- A `threat_redirect` entry takes `direction`: `to_caster` (the default, the current scenario) or `to_target`.
- With `to_target` the caster is relocated onto the dummy and is the attacker; it casts the spell at the grouped
  ally. Control: the caster's threat grows and the ally's stays 0. Treatment: the caster's stays 0 and the ally's
  grows. The model carries `redirect: {attacker, receiver}`; the judge reads the roles from it, or from the read
  order (ally then caster) without it, so existing models judge as before.
- Another value is refused.

## Consequences

- Leyline Adjustment 561265 (claim 126) is judged: p10 control caster 524 and 548, ally 0; treatment caster 0, ally
  564 and 540; `ok` in both runs.
- Entries without the key generate and judge unchanged; finished classes regenerate byte-identical
  (`snapshots.py check`).
- Tests: `test_threat_redirect_direction.py` (default unchanged, the reversed roles, `ok` when the caster's threat
  moves to the member and `alert` when it stays or splits, the refusal).

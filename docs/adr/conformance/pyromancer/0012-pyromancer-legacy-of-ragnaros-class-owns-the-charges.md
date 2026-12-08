# 0012. Pyromancer Legacy of Ragnaros: the class owns the three charges

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2c-1 (lane F11)

## Context

Legacy of Ragnaros 704824 reads "Pyroclasm now causes your next 3 Lava Shards within `$524707d` to trigger no cooldown
and be free of cost." Pyroclasm 520019 casts 524707 (12 s), whose three `SPELL_AURA_ADD_PCT_MODIFIER` effects (-100,
Lava Shard family mask) modify the cooldown (misc 11), the global cooldown (misc 21) and the cost (misc 14). The DBC
gives no proc charges; the class sets 3. Lots measured the buff gone after the first Lava Shard.

A throwaway debug read of one Lava Shard 503237 cast (not committed) gave the charges of 524707 at four points:
3 after `Snapshot`, 2 at `OnSpellCast` before `Finish`, 1 after `Finish`, then 0. The prediction was 3, 2, 1, 1. The
three consumers:

1. `Player::RemoveSpellMods` at the missile's launch (the aura entered `Spell::m_appliedMods` with the cost modifier).
2. The class's `Finish`, which decremented the charges itself.
3. Lava Shard is instant: `Spell::prepare` calls `TriggerGlobalCooldown` after `cast()`, while the missile is in
   flight. The global cooldown modifier calls `Player::ApplyModToSpell`, which registers 524707 in `m_appliedMods` a
   second time, and `Spell::finish` drops another charge when the missile lands (`RemoveSpellMods`, the aura removed
   by expiry).

## Options

- Stop the engine from counting the aura: a `spell_proc` row (SQL, out of scope) or an engine change (forbidden for a
  class item); `Aura::SetUsingCharges(false)` does not hold because `Aura::SetCharges` turns it back on.
- Give 524707 the guard Fire Within 802168 already has: snapshot the charges when the cast starts, set them to one less
  in `Finish` and take the aura out of the spell's `m_appliedMods`, and also take it out after the global cooldown
  modifier registers it again.

## Decision

The second option, the smaller diff in class code. `AscensionPyromancerAbilities.cpp`: `OwnsCharges` names 802168 and
524707; `Snapshot` keeps each one's starting charges under its own key, `Finish` sets them to start - 1 or removes the
aura, and a new `OnSpellGlobalCooldown` hook erases 524707 from `m_appliedMods` for a cast that snapshotted it. Each
non-triggered Lava Shard under the buff uses exactly one charge whatever the engine does. The three DBC modifiers stay
the only source of "no cooldown" and "free".

`Reduce(player, 803950, INT32_MAX)` in `OnSpellCast` is kept: it only runs for a cast that snapshotted the buff, so the
fourth Lava Shard, cast without the buff, still starts its 10 s cooldown (asserted by the regression). Removing it
would be a separate behaviour change with no measurement behind it.

Regression: `scenarios/pyromancer-legacy-of-ragnaros-three-lava-shards.json` (talent off control, then 3, 2, 1, gone,
mana unchanged, no cooldown, a Flare Bolt takes no charge, the fourth costs 244 and starts its cooldown, the fifth is
refused, unused charges end with the 12 s buff).

## Consequences

- Fire Within keeps its guard unchanged; its starting charges now sit under the same key scheme.
- Observation, not changed: by code reading the global cooldown modifier (-100%) brings the global cooldown below
  `MIN_GCD`, which the engine raises back to 1 s, so a Lava Shard under the buff does not skip the global cooldown.
- No engine file, no SQL and no other class.

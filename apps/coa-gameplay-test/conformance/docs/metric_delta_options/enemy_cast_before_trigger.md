# Enemy cast before trigger (`metric_delta` `enemy_cast_before_trigger`, ADR 1643, provisional)

`enemy_cast_before_trigger` is `{"spell": id, "lead_ms": n}` for an entry whose trigger strikes the enemy player
(`target: "enemy"`, no `attack_swings`, no `trigger_item`). The enemy learns `spell` once, before the first trigger
cast; right before each caster cast of `trigger_spell` it resets the spell's cooldown, starts casting it at the
caster, and the scenario waits `lead_ms`, so the trigger lands while the enemy casts. `spell` must have a cast time
longer than `lead_ms` and `SPELL_INTERRUPT_FLAG_PUSH_BACK` (0x02) without `SPELL_INTERRUPT_FLAG_ABORT_ON_DMG` (0x10)
in `InterruptFlags`, or generation stops. The module also gives the read `cast_pushback_ms` (event: the enemy's
cumulative pushback from `SMSG_SPELL_DELAYED`, players only) its `coverage.METRIC_EVIDENCE` row. Absent, the scenario
is unchanged. Unlike [`enemy_casts_before`](enemy_casts_before.md), the cast aims at the caster and repeats before
every trigger.

Named points: `fixtures` (steps and contract sentence), `model`.

Barbarian: Spirit of War 712467 `enemy_pushback` (an enemy mage starts Frostbolt 116, 1300 ms, at the caster and
Ancestral Strike 802450 lands 800 ms into it: pushback 500 ms without the Spirit, 600 ms with its -20% aura 149).

# 0015. Annihilation's health bonus ticks from its state aura

- Status: accepted (mentor M-10-A3, 2026-12-03)
- Date: 2026-12-03

## Context

Dread `706502`, claim 179, describes Annihilation `504581`: "Deals $712402s1% increased damage if you are above 75%
health or below 35% health." In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Annihilation's state aura
`712294` (cast at 10 Dread stacks, consumed by the Annihilation cast) has Effect[0] SPELL_AURA_DUMMY and Effect[1] and
Effect[2] SPELL_AURA_PERIODIC_TRIGGER_SPELL, amplitude 1000 ms, of `712320` and `712402`. Both are SPELL_AURA_ADD_PCT_
MODIFIER SPELLMOD_DAMAGE, BasePoints 19 + 1 = +20%, class mask 131072 (Annihilation), duration index 39 = 2000 ms.
`712402` carries CasterAuraState and TargetAuraState 23 (health above 75%), `712320` both 13 (health below 35%).

The class contract zeroed both periodic effects of 712294 (completion commit 46bf8121e5, no recorded reason), so no
bonus aura was ever applied. Lot E6a read the Annihilation damage modifier at 1000 at 80%, 50% and 30% health (f1),
1200 with 712402 set by hand (f2), and no 712402 after a cast (f3). No live log of 504581.

## Options

- Restore both periodic effects and keep the DBC aura states: 712402 above 75%, 712320 below 35%. The states would
  gate the casts on their own, but the target state check runs on a self cast and an aura state drop unapplies the
  effects of owned auras with that CasterAuraState (`Unit::ModifyAuraState`).
- Restore Effect[2] only, gate each 1 s tick on the caster's health in the class aura script, and clear the aura
  states of 712402 so one aura carries the bonus in both bands (mentor M-10-A3: +20% once, never 712320 as well, the
  tooltip cites only 712402).
- Apply and remove 712402 from the 712294 apply/remove handling, without the periodic effect.

## Decision

The contract keeps 712294 Effect[1] (712320) off and leaves Effect[2] as the DBC has it. The Xoroth lifecycle aura
script prevents an Effect[2] tick while the caster's health is from 35% to 75%. The contract clears CasterAuraState and
TargetAuraState of 712402, so the triggered self cast passes below 35% and a health change never unapplies it. Only the
class code changes.

## Consequences

- While 712294 is up, the caster above 75% or below 35% health holds 712402: Annihilation deals +20%, once. Between 35%
  and 75% no tick applies it, and a 712402 applied earlier expires within 2 s.
- The first tick comes 1000 ms after 712294 is applied, as in the DBC (no SPELL_ATTR5 initial tick). An Annihilation
  cast in that first second has no bonus; a scenario has to wait at least one tick after setting 712294.
- Regressions (readbacks; they do not count claim 179): the class-file behaviours `504581 metric_delta
  modifier_health_80/50/30` (the 504581 SPELLMOD_DAMAGE modifier 1500 ms after 712294 at the held health: 1200, 1000,
  1200) and `cast_aura_health_80/50/30` (712294 set, health held, Greatness `60235` and 1200 ms, one real Annihilation,
  then 712402 on the caster: 1, 0, 1). Counted pair f7-05: all six ok on both runs; f7-07 reran them with the other
  504581 and 706502 behaviours on this build, all ok.
- Stop-rule probe f7-06 (not committed): one non-critical Annihilation per scenario after one tick, 20 hits per arm over
  two runs: mean 861.9 at 80% health against 710.4 at 50%, ratio 1.213, so the modifier reaches the damage.

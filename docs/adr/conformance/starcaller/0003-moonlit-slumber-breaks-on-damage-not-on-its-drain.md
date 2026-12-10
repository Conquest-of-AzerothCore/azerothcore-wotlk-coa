# 0003. Moonlit Slumber breaks on damage, not on its own mana drain

- Status: accepted (mentor M-3-1, decisions C-18 and C-19, 2026-12-02)
- Date: 2026-12-02

## Context

Moonlit Slumber `805546` (claims 450 and 451): "Put an enemy to sleep for $d (6 sec vs players). Damage dealt will end
the effect. While sleeping, you drain ${$805547m1+$805547ppl1} mana from them every $805547t1 sec." In Spell.dbc
(`/srv/coa/server-data/dbc`) `805546` has AuraInterruptFlags 0, Mechanic 10, aura 12 MOD_STUN and DurationIndex 9
(30000 ms); the leech `805547` has aura 64 PERIODIC_MANA_LEECH, EffectAmplitude 3000, DurationIndex 9 and
AuraInterruptFlags 0. Text and DBC agree on a drain every 3 sec while the sleep lasts; no live log holds `805546`,
`805547` or "Moonlit Slumber" (`coa-history`, 186 logs).

`AscensionStarcallerContracts.cpp` added `AURA_INTERRUPT_FLAG_TAKE_DAMAGE` to `805546` to implement "Damage dealt will
end the effect". The stock leech tick (`AuraEffect::HandlePeriodicManaLeechAuraTick`) ends with
`RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_TAKE_DAMAGE)`, so the first drain removed the sleep, and the sleep's
Remove hook (`AscensionStarcallerAuras.cpp`) removed the leech. Lot B measured one 98 mana tick at 3500 ms, sleep and
leech gone, and no second tick up to 9500 ms.

## Options

- Drop the interrupt flag and end the sleep from a Starcaller `UnitScript` `OnDamage` hook on damage above 0 (first
  pass, commit `77d09b07cc`). Rejected in review (decisions C-18/C-19): `Unit::DealDamage` (`Unit.cpp:1245-1257`)
  removes TAKE_DAMAGE auras on fully absorbed damage, honours `SPELL_ATTR4_DAMAGE_DOESNT_BREAK_AURAS` and excludes the
  damaging spell's own id; `OnDamage` sees post-absorb damage and no spell, so it diverged on all three.
- Keep the flag and pass the leech's own id to the tick's removal (`RemoveAurasWithInterruptFlags(..., GetId())`).
  Not sufficient alone: the sleep `805546` and the leech `805547` are different ids (the sleep's Apply hook casts the
  leech), so excluding `805547` still removes `805546`.
- Keep the flag, and give the leech tick the same two rules as `Unit.cpp:1253-1254`: skip the removal for a spell
  with `SPELL_ATTR4_DAMAGE_DOESNT_BREAK_AURAS` and exclude its own id; set that attribute on `805547`.

## Decision

The third option. `AscensionStarcallerContracts.cpp` keeps `AURA_INTERRUPT_FLAG_TAKE_DAMAGE` on `805546` and adds
`SPELL_ATTR4_DAMAGE_DOESNT_BREAK_AURAS` to `805547`. `AuraEffect::HandlePeriodicManaLeechAuraTick`
(`SpellAuraEffects.cpp`) removes TAKE_DAMAGE auras only when its spell lacks that attribute, and excludes its own id,
as `Unit::DealDamage` does for damage. Every damage path keeps the stock interrupt: direct, periodic and fully
absorbed hits end the sleep, and the existing Remove hook drops `805547`.

A scan of the server Spell.dbc (`/srv/coa/server-data/dbc`) found 115 spells with an aura 64
`SPELL_AURA_PERIODIC_MANA_LEECH`: none has `AURA_INTERRUPT_FLAG_TAKE_DAMAGE` or `SPELL_ATTR4_DAMAGE_DOESNT_BREAK_AURAS`,
no server correction or `spell_dbc` row adds either to one, so both rules change nothing for the other 114.

## Consequences

- The sleep lasts its 30 sec (6 sec on players) unless its holder takes damage, absorbed or not, and drains 98 mana
  every 3 sec.
- `805547` ticks no longer break crowd control from another source on the sleeping target (stock leech ticks do). The
  tooltip names only damage as ending effects, and the drain is power, not damage.
- The change in the shared leech tick is inert for any spell without the attribute and without the flag on its own id.
- Regression (class file `starcaller.json` behaviours of `805546`, Mylentha Riverbend 11795 for the drain): `holds`,
  `damage_ends` (Darkrend Scythe 704256 tick ends the sleep), `absorbed_ends` with its controls `absorbed_tick` (absorb
  64) and `absorbed_no_damage` (0) under Hardened Skin 71586, `drain_early` 2434, `drain_tick1` 2336,
  `sleep_after_tick1` (sleep present at 3500 ms) and `drain_tick2` (6500 ms: 2238 plus 0 to 3 regeneration ticks of
  17). Lane F pair on worldserver `fd64f597168b` (this commit's C++ on `77d09b07cc`): runs `20261202-003629` and
  `20261202-003709`, 9/9 ok in both, `drain_tick2` read 2272 in each.

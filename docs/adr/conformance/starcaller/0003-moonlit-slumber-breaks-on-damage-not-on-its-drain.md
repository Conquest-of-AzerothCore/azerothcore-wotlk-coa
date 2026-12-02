# 0003. Moonlit Slumber breaks on damage, not on its own mana drain

- Status: accepted (mentor M-3-1, 2026-12-02)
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

- Change the stock leech tick in `SpellAuraEffects.cpp` (a core file shared by every class).
- Drop the interrupt flag and end the sleep in Starcaller code when its holder takes damage.

## Decision

The flag on `805546` is removed. `starcaller_scaling` (`AscensionStarcallerContracts.cpp`) gains the `UnitScript`
`OnDamage` hook (`UNITHOOK_ON_DAMAGE`, dispatched from `Unit::DealDamage`): when a unit with `805546` takes damage
greater than 0, it loses `805546`, and the existing Remove hook drops `805547`. A mana drain is power, not damage, and
does not reach `DealDamage`.

## Consequences

- The sleep lasts its 30 sec (6 sec on players) unless its holder takes damage, and drains 98 mana every 3 sec.
- Known difference from the flag: stock `DealDamage` also breaks TAKE_DAMAGE auras on a fully absorbed hit and honours
  `SPELL_ATTR4_DAMAGE_DOESNT_BREAK_AURAS`; `OnDamage` sees post-absorb damage only, so a fully absorbed hit no longer
  wakes the target and that attribute no longer protects the sleep. Accepted: the tooltip says "damage dealt", and an
  absorbed hit deals none.
- The hook runs for every damaged unit; its cost is one `HasAura` check. No other class uses `805546` or `805547`.
- Regression (class file `starcaller.json` behaviours of `805546`, Mylentha Riverbend 11795 for the drain): `holds`,
  `damage_ends` (control: Darkrend Scythe damage still ends the sleep), `drain_early` 2434, `drain_tick1` 2336,
  `sleep_after_tick1` (sleep present at 3500 ms) and `drain_tick2` (6500 ms: 2238 plus 0 to 3 regeneration ticks of
  17). Lane F counted pair on worldserver `fae65addc806` (server commit 0ea258350b): runs `20261202-001827` and
  `20261202-001906`, 6/6 ok in both, `drain_tick2` read 2272 in each.

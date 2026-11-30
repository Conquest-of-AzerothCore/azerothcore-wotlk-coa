# Bounce amounts (`bounce_amounts`, ADR 0587)

A bouncing spell's amount per enemy struck. The entry names `cast_spell` (cast at the primary dummy), `hit_spell` (the
bouncing hit), `distances` (the primary and the further dummies, nearest first, in yd from the caster), `cast_wait_ms`,
an optional `cast_power` and `caster_auras` (precondition fixtures such as the crit and resist removers). One more
dummy stands 16 yd beyond the last.

The scenario casts `cast_spell` before the entry's spell is learned (control), learns it, and casts again (treatment).
After each arm it reads every dummy's `hit_spell` damage total and hit count; the treatment hits are the difference.
The judge needs the control to strike the primary only, every further dummy struck with the talent and the far one
never; the per-hit means, largest first, divided by the primary's, must lie within 5% (G-19) of
`EffectDamageMultiplier[0]` of `hit_spell` raised to the jump number (0.7 and 0.49 for Crypt Swarm 800343).

Necromancer: Crypt Keeper 560596 "at ${-($800343f1-1)*100}% reduced value per enemy struck" (claim 116.0).

`modifier: "damage_multiplier"` with `casts` (ADR 1385, provisional) reads a talent that changes the jump multiplier
of a spell that already bounces ("Your Hunting Shot now deals 25% increased damage for each subsequent target it
ricochets to."): the entry's spell holds exactly one `SPELL_AURA_ADD_PCT_MODIFIER` effect of
`SPELLMOD_DAMAGE_MULTIPLIER` (20) with s percent, which `SpellEffectInfo::CalcDamageMultiplier` applies to
`EffectDamageMultiplier[0]` m. Each arm casts `casts` times and reads non-critical hits only. Both arms must strike
every dummy in reach and never the far one; the per-hit means of the bounces over the primary's (the cast target),
smallest change first, must lie within 5% of m^k in the control and (m (1 + s / 100))^k in the treatment. Without
`modifier`, `casts` stays 1 and nothing changes. Ranger: Hunting with Precision 524867 (Hunting Shot 547205, 1.25 and
1.5625).

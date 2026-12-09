# 0015. Never Strikes Twice? strikes again after an Electrocutioner cast

- Status: accepted
- Date: 2026-12-08
- Owner answer: Q-sb-10 A (2026-12-08); mentor decisions M-6-3, M-6-4 (F-15)

## Context

Never Strikes Twice? 804828 says "Your Electrocute now has a $h% chance to strike again" (ProcChance 25). Electrocute
501428 needs a target below 35% health (TargetAuraState 13); Electrocutioner 804592 lifts that for one cast (Effect[0]
aura 262) and adds damage through its Effect[2] percent modifier, which Fast as Lightning 570057 raises to +20%. The
class script removed 804592 at the first hit result of the Electrocute and rolled the second strike afterwards, so on a
target above 35% health the triggered recast was refused (lot L t27: 4,586 casts of 501428 failed with reason 27 in
18,711 attempts). The owner chose that the second strike always fires and is identical to the first, Fast as
Lightning's +20% included, also above 35% health after Electrocutioner.

## Options

- Recast with a custom amount copied from the first hit: the done multipliers would apply twice and the crit roll
  would be lost.
- Roll and recast before Electrocutioner is removed, so the recast sees the same aura-state exemption and modifier.

## Decision

`stormbringer_talent_casts::OnSpellHitResult` rolls Never Strikes Twice? and casts the triggered Electrocute before
`ConsumeElectrocutioner` removes 804592 (Electrocute is instant with no travel time, so the recast resolves inside
that call). The roll now also runs before the Electrocutioner talent's own roll on the same hit, so a fresh 804592
from that roll no longer buffs the recast: it is kept for the next cast.

## Consequences

- On a healthy target, an Electrocute cast through Electrocutioner strikes again at 25% and the second strike takes
  the same +20%; below 35% health nothing changes.
- Scenario `stormbringer-never-strikes-twice-electrocutioner` reads more than 40 hits from 40 casts on a full-health
  dummy and every hit in the +20% range; the class file's Never Strikes Twice? proc entry now uses Electrocutioner on
  a healthy dummy (M-6-3 design 2) and reads 24.83% / 25.01%. It replaces design 1 (the dummy held at 30%), which the
  tool cannot keep beside it; scenario `stormbringer-fix-random-chance-procs-never-strikes-twice` still covers the
  below-35% recast.

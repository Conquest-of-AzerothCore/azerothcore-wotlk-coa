# 0029. With Blightcap Ingestion, Venom Bolt applies Blightcaps

- Status: accepted (tooltip and live logs, no owner card; rootcause c12 Q3)
- Date: 2026-12-02

## Context

Venom Bolt (800869 chain, 573334 at level 60): "Spew poison on an enemy, dealing ... Nature damage$?s560282[ and
reducing healing received by $800868s1% for $800868d, stacking $800868u times][]." Blightcap Ingestion 560282 is a
passive whose two effects are poison and disease resistance (aura 178); Blightcaps 800868 is a healing-received
debuff (aura 118, -15%, 10 s, StackAmount 2). No server code or SQL applied 800868 on a Venom Bolt: only Spindlebind
504706 triggered it, unconditionally. The ledger's three readings of the clause were data reads.

Live logs show the debuff on Venom Bolt casts: Sub, 2026-08-02 20:33:23.233 and 20:38:27.148 (log
2026-08-02-18.28.55), Blightcaps applied at Gri'lek right after a Venom Bolt 573334 cast start, dose 2 on the next
bolt; Noghri 2026-08-09 with Venom Bolt 502873. No Spindlebind cast nearby.

## Options

- Apply 800868 at the target when a Venom Bolt rank hits and the caster has 560282. Chosen.
- Apply it at launch (the live log line precedes the damage line by the bolt's flight). Rejected: a missed bolt
  would still apply the debuff, which the tooltip ("dealing ... and reducing") does not say.
- Leave the server as it is. Rejected: the tooltip and the live logs agree.

## Decision

`venomancer_spells::OnSpellHitResult` (`AscensionVenomancerAbilities.cpp`) casts Blightcaps 800868 at the hit target
after a Venom Bolt rank (800869 chain) hits while the caster has the Blightcap Ingestion aura 560282. Stacking, the
cap of 2 and the 10 s duration come from Spell.dbc.

## Consequences

- Regressions (spell 573334): `blightcaps` (1 stack after one hit with 560282, 0 without) and `blightcaps_cap`
  (2 after three hits with 560282, 0 without).
- Gameplay change: Venomancers with Blightcap Ingestion reduce the healing their Venom Bolt targets receive.

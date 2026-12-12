# 0017. Toxic Expulsion casts its slime at the target

- Status: accepted (mentor decision D-19, 2026-12-01)
- Date: 2026-12-01

## Context

Toxic Expulsion 705959: "Hivebreak now consumes 2 sec of Venomtip Poison's duration to gush toxic slime, dealing 20
Nature damage to 5 enemies within $803202a1 yds." The c5-B7 pair read the debuff consumed (`consumes_expiry`) but no
toxic slime damage: 0 against 20, and the helper 803202 refused with `SPELL_FAILED_DONT_REPORT` (27).

803202: Effect[0] SCHOOL_DAMAGE, TargetA 6 `TARGET_UNIT_TARGET_ENEMY`, TargetB 16 `TARGET_UNIT_DEST_AREA_ENEMY`, radius
index 8, MaxAffectedTargets 5; Effect[1] 177 `SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION`, BasePoints -2001 (-2000),
MiscValue 572058, TargetA 6.

Cause: the proc (`AscensionVenomancerEvents.cpp`, case 705959) cast 803202 at the target's coordinates. TargetA 6 needs
a unit; without one `SpellInfo::CheckExplicitTarget` returns `SPELL_FAILED_BAD_TARGETS`, which a triggered cast reports
as 27. This is the Slimy (ADR 0011) and Miasma (ADR 0014) case.

Trap: once 803202 lands, its Effect[1] takes another 2000 ms off the caster's Venomtip Poison 572058
(`Spell::EffectAscensionModifyAuraDuration`), on top of the proc's own `SetDuration(... - 2000)`: 4 s consumed.

## Options

- Cast 803202 at the target unit and zero its Effect[1], so the proc's deterministic 2000 ms stays the only
  consumption. Chosen: the area centres on the target (TargetB 16 takes the dest from the unit) and the consumption
  that `consumes_expiry` proves is unchanged.
- Cast at the unit, keep Effect[1] and drop the proc's own `SetDuration`. Rejected: a missed or refused 803202 would
  then consume nothing, which the tooltip does not support.

## Decision

- Case 705959 (`AscensionVenomancerEvents.cpp`) casts 803202 with the class helper `Cast(player, target, 803202)`.
- The 803202 contract (`AscensionVenomancerContracts.cpp`) also sets `Effects[1].Effect = 0`; it keeps the
  `RealPointsPerLevel = 0` of ADR 0005. `Amount(803202, 1)` still reads BasePoints, so the proc keeps its 2000 ms.

## Consequences

- Regression: `705959 behaviour_metric_delta slime_damage` (one Hivebreak at a dummy holding the caster's Venomtip
  Poison: 0 uncast, 20 after) turns from alert to ok. `705959 behaviour_metric_delta consumes_expiry` guards the
  double consumption: the debuff is still held 11.3 s after the cast (gone near 9.4 s with 4 s consumed).
- The first pair after the fix read one 803202 hit of 40, a crit: 803202 has DmgClass 2 (melee) and the entry's
  crit fixture 984954 adds +101% weapon crit (aura 52) while it removes spell crit. The entry now also sets 64481
  (aura 52, -999% weapon crit); the second pair read 20 in both runs.
- Reruns: `slime_edge` and `consumes_expiry`, ok in both runs. The returned "to 5 enemies" claim can now be authored.

# 0013. Mycelial Ring heals the allies inside at its end

- Status: accepted (mentor decision D-18, 2026-12-01)
- Date: 2026-12-01

## Context

Mycelial Ring 805238 / 681056: "At the end of the duration, up to $681301i allies inside are healed for
${$681301m1+$681301ppl1+$spn*0.65}." The ring 681291 lasts 10000 ms (DurationIndex 1); 681301 MaxAffectedTargets is
15. The c5-B3 pair read no 681301 heal on a grouped ally nor on the caster inside the ring, 10300 ms after the cast.

The class contract turns the DBC heal (681291 Effect[1] PERIODIC_TRIGGER_SPELL 681301 at 9500 ms) into a periodic
dummy, so the aura script's removal hook is the only heal path. It had two gates:

1. It tested the application's remove mode for AURA_REMOVE_BY_EXPIRE. A ground aura never ends that way: at expiry
   `DynamicObject::Update` removes the dynamic object, whose `RemoveAura` calls `Aura::_Remove(AURA_REMOVE_BY_DEFAULT)`.
   The aura's duration is 0 at that moment (`Aura::IsExpired`).
2. It ran only for the first effect of the aura. Effect[0] (TARGET_UNIT_DEST_AREA_ENEMY) reaches enemies only, and
   Effect[1] (TargetA 31, no TargetB) is filled by `DynObjAura::FillTargetMap` with the attackable-unit search, so
   with no enemy inside the ring no application existed whose removal could heal.

## Options

- Test `Aura::IsExpired` before the first-effect gate, and give Effect[1] the ally search through its TargetB
  TARGET_DEST_DYNOBJ_ALLY. Chosen: the caster and grouped allies inside the ring then hold an application whose
  removal at expiry runs the heal once (the aura's script value guards it), with or without an enemy inside.
  Precedents: Cultist `AscensionCultistAuras.cpp` (final tick by `IsExpired`); Primalist Sacred Grove and Witch
  Doctor Big Voodoo (TargetB TARGET_DEST_DYNOBJ_ALLY on a persistent area aura's ally effect).
- Heal from a timer on the caster. Rejected: the ring's own expiry is the stated moment and is already observable.

## Decision

- `AscensionVenomancerAuras.cpp` `Remove`: for 681291, when the aura is expired and the heal has not run, cast 681301
  on up to MaxAffectedTargets allies inside the ring, before the first-effect gate.
- `AscensionVenomancerContracts.cpp`: 681291 Effect[1] TargetB = TARGET_DEST_DYNOBJ_ALLY.

## Consequences

- Regression: `805238 behaviour_metric_delta ring_heal` (the caster inside its ring) and `ring_heal_ally` (a grouped
  ally inside it): 300 each at spell power 0, 0 before the cast (control).
- A ring removed before its end (duration above 0) heals no one.

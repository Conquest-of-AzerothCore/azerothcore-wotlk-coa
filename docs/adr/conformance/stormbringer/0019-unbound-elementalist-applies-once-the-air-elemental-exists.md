# 0019. Unbound Elementalist applies once the Air Elemental exists

- Status: accepted
- Date: 2026-12-08
- Mentor ruling: M-16b-3 (2026-12-08)

## Context

Unbound Elementalist 705702 says "Increases the effectiveness of your Unshackle by $s2%." It is a passive with
Effect[0] on the caster (aura 108 ADD_PCT_MODIFIER, misc 8, class mask 16) and Effect[1] (aura 108, BasePoints 19 + 1)
and Effect[2] (aura 4) on `TARGET_UNIT_PET`. `ApplyUnboundElementalistContract` copies Effect[1]'s 20% into the owner
effect, the one that modifies Unshackle 706625.

A learned passive is applied by a plain triggered cast. `Spell::CheckCast` refuses every spell with a
`TARGET_UNIT_PET` effect while the caster has no guardian pet (`SPELL_FAILED_NO_PET`, sent as
`SPELL_FAILED_DONT_REPORT` for a triggered cast), so a talent learned before the Air Elemental exists, the order of a
real login, never gets its aura. Nothing cast it again at the summon. Probe (2026-12-08, before the fix): learned
before the summon, aura 705702 absent on the owner and the pet after the summon and 5 s later, Unshackle 25 / 30 on
the pet, cast speed 0.769231; learned with the pet present, aura on both, 30 / 36, 0.735294.

## Options

- Change the engine check for this spell or its effect targets: an engine-file or spell-data change for one talent.
- Apply the passive from the class's pet lifecycle hook once the pet exists, as the hook already does for the Air
  Elemental passive and the Comforting Winds bond.

## Decision

The second option. `stormbringer_pet_lifecycle::OnPlayerUpdate` casts 705702 on the owner when the owner knows it, the
Air Elemental is alive in the owner's map and phase, and the owner or the pet lacks the aura. No engine file and no SQL
change; the learn-time refusal without a pet still happens and is harmless.

## Consequences

- The talent works in both learn orders: probe after the fix, learned before the summon, aura on both and Unshackle
  30 / 36 on the pet, cast speed 0.735294.
- The class file's `705702 effective_haste` and `strike_effective` learn the talent before the summon (`gate_timing`
  `start`) and read 0.735294 and 4620; their `void_on_cast_failure` names the learn-time refusal (705702, 27) as the
  one exception.

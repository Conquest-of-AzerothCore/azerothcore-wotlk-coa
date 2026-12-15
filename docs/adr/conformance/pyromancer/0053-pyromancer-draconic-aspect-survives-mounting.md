# 0053. Pyromancer Draconic Aspect survives mounting

- Status: accepted
- Date: 2026-12-15
- Issue: #13827
- Source: owner ruling of 2026-12-15 (decision page, answer B)
- Revises: the mount cancel of #7779 (commit e374bb25ae, issue #7766); its engine lines stay

## Context

Draconic Aspect 802117 swaps the Pyromancer's display to the Dracthyr model 142067. Its text says nothing about
mounts. Spell.dbc (server set, equal to the last live patch-T) gives it SPELL_ATTR0_ALLOW_WHILE_MOUNTED and
AuraInterruptFlags 0. #7779 (fixing #7766) made three changes:

- `Unit::IsInDisallowedMountForm` answers false for a display form whose spell carries
  SPELL_ATTR0_ALLOW_WHILE_MOUNTED, so model 8772 (no CREATURE_MODEL_DATA_FLAGS_CAN_MOUNT) no longer refuses a mount;
- `Spell::CheckCasterAuras` dismounts a caster who enters 802117 on a mount (a taxi flight answers
  SPELL_FAILED_NOT_ON_TAXI);
- the class aura script `aura_ascension_pyromancer_draconic_form` added AURA_INTERRUPT_FLAG_MOUNT to 802117 at load,
  so `Unit::Mount` removed the form when the mount landed.

#13827 reports that mounting drops the form, which stayed on a mount on Ascension (the reporter's video and a quoted
changelog line, neither confirmed in our references; 802117 appears in 2 archived logs only). The owner ruled: mounting
no longer removes Draconic Aspect; casting the form while mounted still dismounts; the #7779 engine lines stay.

## Options

- Keep the mount cancel: rejected by the ruling.
- Drop the class's AURA_INTERRUPT_FLAG_MOUNT and keep both #7779 engine changes.
- Also drop the dismount on cast: the ruling keeps it.

## Decision

The second option. `aura_ascension_pyromancer_draconic_form::Register` no longer adds AURA_INTERRUPT_FLAG_MOUNT, so
802117 keeps its DBC AuraInterruptFlags 0 and `Unit::Mount` leaves it on. The mount check of `IsInDisallowedMountForm`
and the dismount of `Spell::CheckCasterAuras` are unchanged.

Regression, rewritten: `scenarios/pyromancer-draconic-aspect-mount-7766.json`. Casting the form while mounted still
dismounts and applies it (R1, R2, unchanged). Mounting while in the form now lands the mount and keeps the aura and the
Dracthyr display (R3); dismounting through the client's mount-cancel request keeps them (R4); the on-foot cast control
is kept.

## Consequences

- How the client draws a rider whose model has no mount flag is not observed (socketless session).
- No class conformance entry or clause covers the mount; none changes. No other scenario pinned the cancel.
- No engine file, no SQL and no other class. The Wildcard's own Draconic Aspect 280600 is a separate spell, untouched.

# 0014. Withering Venom casts Miasma at the target

- Status: accepted (mentor decision D-18, 2026-12-01)
- Date: 2026-12-01

## Context

Serpent Lord 805104: "Increases the damage of Withering Venom by $s3% and causes it to create a Miasma." The c5-B4
pair cast Withering Venom 707090 in Spider Form with Serpent Lord known: no Miasma damage, and result.json showed
570208 refused with reason 27 (SPELL_FAILED_DONT_REPORT).

Cause: the Withering Venom apply hook (`AscensionVenomancerAuras.cpp`) cast 570208 at the target's coordinates.
570208 Effect[0] TargetA 53 TARGET_DEST_TARGET_ENEMY makes its explicit target mask TARGET_FLAG_UNIT_ENEMY, so
`SpellInfo::CheckExplicitTarget` refuses a cast without a unit (SPELL_FAILED_BAD_TARGETS), reported as
SPELL_FAILED_DONT_REPORT for a triggered cast. Same mechanism as Slimy (Venomancer ADR 0011).

## Options

- Cast 570208 at the target unit with the class `Cast` helper. Chosen: TargetA 53 then places the cloud on the target.
- Change 570208's targets in data. Rejected: the direct cast of Miasma uses the same targets correctly.

## Decision

The hook calls `Cast(player, target, 570208)`.

## Consequences

Regression: `805104 behaviour_metric_delta miasma_created` (three Miasma ticks on the dummy 4600 ms after a Withering
Venom: one on apply, 570208 carries SPELL_ATTR5_EXTRA_INITIAL_PERIOD, then at 2000 and 4000 ms; 0 before Serpent Lord
is learned, the control). The c5-B4 entry expected two: it left out the tick on apply.

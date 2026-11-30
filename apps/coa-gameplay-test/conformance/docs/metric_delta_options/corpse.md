# Corpse fixture (`metric_delta` `corpse`, ADR 0493)

`corpse` (`{"entry", "health", "distance"}`) adds a creature `corpse` of that entry, at the class level, with that
health, `distance` yd from the caster. A `setup_only_after` entry kills it with a real cast (`setup_target:
"corpse"`, for example Void Zone 92559 for 1000 Physical damage) in the treatment phase only, so the control phase has
no corpse. Corpse Explosion 533239: a Humanoid corpse explodes on the dummy near it, a Mechanical (480) or an Elemental
(2022) corpse does not.

The killing cast may instead be one entry of [`setup_cast_targets`](setup_cast_targets.md) naming `corpse` (ADR 1400,
provisional), so other setup casts of the treatment phase go to other units; the fixture and `setup_only_after` rules
are the same. Reaper: Soul Capture 561289 "Can only be used once per corpse." (claim 130): Void Zone 92559 at the corpse,
a first Soul Capture at the caster, its cooldown cleared again (`trigger_reset_after_setup`), then the trigger Soul
Capture: Reaped Soul 500363 reads 0 in the control phase (no corpse, the capture is refused) and 1 after two captures
of one corpse (the second capture finds no corpse without Soul Captured 572887, `AscensionReaperTalents.cpp:282-322`).

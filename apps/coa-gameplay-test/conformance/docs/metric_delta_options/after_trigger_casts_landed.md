# After trigger casts landed (`metric_delta` `after_trigger_casts_landed`, ADR 1587, provisional)

`after_trigger_casts_landed` is `true` or absent, on an entry with `after_trigger_casts`. In the after phase, before
the setup casts and the trigger, the scenario reads `spell_go_count` (the caster's native `SMSG_SPELL_GO` packets) of
each `after_trigger_casts` spell, labelled `<spell> after_trigger_casts_landed <cast spell>[ pet] at the trigger`, and
reads it again right after the after reading (`... at the reading`); a pet cast is counted with `pet: true`. The
reading must rise by at least the number of after-phase casts of that spell, the trigger included when it is the same
spell. Fewer packets, or a missing read, make the run `unmeasured`, never `ok` or `alert`: the cast was refused or
silently dropped, so the reading is not the effect. A full count leaves the verdict and adds the counts to its
explanation. It adds no counted label.

`void_on_cast_failure` sees only refusals that send `SMSG_CAST_FAILED`; this option also sees a cast the server drops
without an answer, such as a cast of a spell the caster does not know.

Charm casts are not counted (their packets come from the charmed unit). Refused with no counted cast, with
`attack_swings` or an `in_pet_window` cast (those flows do not pass the mark before the trigger), and when an
`after_trigger_casts` spell is also a setup cast.

Named points: `phase_steps` (the mark, after phase only), `fixtures` (the second read and the contract sentence),
`model`, `verdict`.

Tinker (ADR 1587, diagnostic): the lot L-MOD Deathball 500236 entry with Build: Mortar Turret 500537 as its
`after_trigger_casts` cast read the control cooldown after the cast. With the option, Mortar read 0 of 1 casts in both
runs and the run was `unmeasured` (it was an `alert` before): the cast step shows `spell_active` false, so Mortar was
not known to the caster. The same entry with Build: Restorative Beacon 801801 read 1 of 1 casts and stayed `ok`.

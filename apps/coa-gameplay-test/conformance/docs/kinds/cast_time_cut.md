# Cast time cut (`behaviour_metric_delta`, `kind: "cast_time_cut"`, ADR 1457, provisional)

A cut of a spell's cast time, read as behaviour from the cast itself. `cast_spell` is cast `repeats` times (at least
2) at `cast_target` (`"caster"` or `"dummy"`) in a control arm, then `repeats` times in a treatment arm. The treatment
arm learns `treatment_learn` first and, before every cast, makes the real `treatment_casts`
(`[{"spell", "target", "wait_ms"}]`, each waited out like a `hit_ratio` cast plus `wait_ms`) and sets
`treatment_auras` (`[[spell, stacks]]`) on the caster; at least one of the three is required. `cast_power` (optional)
sets the power before each cast, else the cast pays its own cost. `target_auras` (`[[spell, stacks]]`, optional, ADR
1460, provisional) has the caster set those auras on the dummy (owned by the caster) right before every cast of
`cast_spell` in both arms, so a cast that needs a state on its target is not refused; the cast must target the dummy.
Starfire Shot 804469 is refused without a Scattered Star 804378 on its target, so Marksman 680801 (Starfire Shot cast
time -0.5 sec) sets `[[804378, 1]]`.

Each cast start is stamped in game time right before the cast step, then the caster's `casting` state and the game
time are polled every millisecond over the arm's window (`windows: [[low, high], [low, high]]`, control then
treatment, after the start). A cast ends between its last casting and its first idle poll
(`pushback_reduction.pushback_end_bracket`). The judge takes the mean bracket middle of each arm and the cut
`(1 - treatment / control) x 100` with its 99% interval (delta method): `ok` inside `expected_pct` +- the G-19 band,
`alert` outside, `measured` across an edge. A cast still casting at its window's end (or idle at its first poll)
leaves its end open on that side: the arm means are then bounded, and the cut range they allow is `alert` when it lies
wholly outside the band, else `unmeasured` (widen the window). A recast after an idle poll or a missing read is
`unmeasured`.

Generation refuses an instant cast spell, a non-positive or non-integer `base_cast_ms`, a cut outside (0, 100), one repeat,
an empty treatment, a target other than the caster or the dummy, and a window that does not hold the expected end
(the cast time — using optional `base_cast_ms` when the server baseline differs from `/srv/coa/server-data/dbc` due to
`Auto Shot` haste or `SpellInfoCorrections` — and that cast time less the cut).

The metric `cast_time_casting` is registered as state evidence (`METRIC_EVIDENCE`) with the state promise
"cast time" (`STATE_PROMISES`). The contrast is `learned` with `treatment_learn`, else `condition`.

Why: the harness stamps a spell cast at `SMSG_SPELL_GO` (`CoAGameplayTest.cpp` `ObserveSpellCasts`), so
`event_first_ms` with `since_spell` measures from the cast end and read 0 ms in both arms for Lunar Swiftness 503779
(Starcaller row 39). Lunar Swiftness: a Moon Arrow 803925 hit with 503779 known puts 503780 (SPELLMOD_CASTING_TIME
-20%) on the caster, and the next Hand of Elune 801990 (2000 ms) takes 1600 ms.

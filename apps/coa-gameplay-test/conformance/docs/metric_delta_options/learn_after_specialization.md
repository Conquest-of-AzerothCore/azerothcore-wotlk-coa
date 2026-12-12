# Learn after specialization (`metric_delta` `learn_after_specialization`, ADR 1502)

`learn_after_specialization` is a non-empty list of distinct spell ids. It requires `specialization` and runs at
`ORDER = 28`, after `specialization` (`ORDER = 26`) and `unlearn_after_specialization` (`ORDER = 27`), emitting
`learn` steps for each spell before the `before` measurement.

A specialization switch removes every CoA talent entry spell the caster knows (`SwitchSpecialization`,
`AscensionCompat.cpp`). A spell taught by the entry's `learn` key runs before the switch and is gone in both arms when
it is such a spell; this option teaches it inside the specialization instead, in the order the player takes.

Refuses an entry without `specialization` (use `learn` instead). Absent, the scenario is unchanged.

Named points: `check`, `phase_steps(spec, value, after)` (steps only when `after` is false), `fixtures`.

Knight of Xoroth: Impcaller 706755 `transform` (spec 17, learns `[804883]` Call: Hellfire Imp, then the talent turns
it into Impcaller 707666).

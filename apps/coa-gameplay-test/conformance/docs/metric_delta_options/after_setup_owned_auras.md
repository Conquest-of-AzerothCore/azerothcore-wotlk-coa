# After setup owned auras (`metric_delta` `after_setup_owned_auras`, ADR 1610, provisional)

`after_setup_owned_auras` is `{"index": i, "entry": id, "auras": [[spell, stacks], ...]}`, with `i` a setup cast index
from 0, `entry` a creature entry, `stacks` from 1 to 255 and each spell named once. In every phase that makes the
entry's `setup_casts`, right after setup cast `i` (and its `setup_wait_ms`), the scenario sets each aura with the
harness `set_aura` step and its `owned_entry` key: the recipient is the caster's own living creature of that entry
(`GetOwnedCreature`, within 100 yards and the caster's phase), and the aura's caster is that creature. The step fails
when the setup cast left no such creature. It adds no check and no read.

Use it for a fixture on a creature that exists only after a setup cast, when `bind_owned` cannot name it (its bind step
runs before the first read, so the creature must already exist) and `phase_auras` are set at the start of the phase,
before the setup cast. Needs `setup_casts` (at least `i + 1`) and no `attack_swings`. Refused with `setup_only_before`.
Absent, the scenario is unchanged.

Named points: `setup_cast_steps` (at index `i`), `fixtures` (contract sentence), `model`.

Tinker: Gazlowe's Wisdom 803074 `mine_targets` (claim 366). Shrapnel Mine 706647 summons the mine 50600 in the after
phase only; the mine casts 706648 (ranged Physical) on each of up to 5 enemies and has no hit of its own, so each roll
can miss (about 4%). The entry sets 43689 (+20% Hit Chance, aura 333) on the mine right after the setup cast, so the
five damage events are not left to the roll.

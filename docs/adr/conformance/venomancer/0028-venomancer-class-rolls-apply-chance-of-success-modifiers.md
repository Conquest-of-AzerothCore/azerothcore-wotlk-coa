# 0028. Venomancer class rolls apply chance-of-success modifiers

- Status: accepted (owner ruling O-12, card Q-v-6, 2026-12-01)
- Date: 2026-12-01

## Context

`AscensionVenomancer::Chance` rolled `roll_chance_i(min(100, ProcChance))` and then scheduled its internal cooldown.
The conformance forcing fixture (a SPELLMOD_CHANCE_OF_SUCCESS +1000% modifier on the talent, ADR 0588, 0702) only
reaches rolls that apply that modifier, so five Venomancer clauses could not be proven: 503960 "Can only occur once per
sec.", Death Spray 706271 "once every 2 sec", Surprise Strategy 706035 "once per 5 sec" and Serpent Lord's Ritual
706018's extension and cap. Unforced, an internal cooldown needs two procs inside one window (about 1 in 400 per window
at 5%). The study `rs1-forced-rolls.md` proposed the shape the Necromancer, Pyromancer, Starcaller and Cultist (Cultist
ADR 0003) helpers already use; the inert check found no SPELLMOD_CHANCE_OF_SUCCESS modifier in Spell.dbc,
SpellAffect.dbc or CoA code that reaches any of the 28 ids passed to `Chance`.

## Options

- Statistical trials only. Feasible for 503960 alone; the other clauses would end at status 5.
- A test-only roll override in the harness. Rejected: harness code for one class, where the sibling helpers already
  give the route.
- Apply SPELLMOD_CHANCE_OF_SUCCESS in `Chance`. Chosen by the owner.

## Decision

`Chance` (`AscensionVenomancer.cpp`) reads `float(ProcChance)`, calls
`player->ApplySpellMod(id, SPELLMOD_CHANCE_OF_SUCCESS, chance)` and rolls `roll_chance_f(clamp(chance, 0, 100))`.
The aura and timer checks before the roll and the cooldown scheduled after it are unchanged.

## Consequences

- Inert in play: no modifier reaches the 28 ids (inert check), and `roll_chance_f(c)` against `roll_chance_i(c)` keeps
  the odds of a whole-percent chance. The inline raw rolls (Envenomed Weapons, Spider Lord melee, 806603, 504375,
  503799) stay as they were.
- Regression: 503960 `forced_roll` (`metric_delta`, `forced_roll` 503960): five strikes 1200 ms apart give no 503953
  cast before the learn and five after it; unforced, five of five is 0.3^5 = 0.24% per run.
- Reruns: every 503960 entry. The rate entries of the other `Chance` ids are rerun on the class-end pair.
- The forced ICD and Ritual entries (C-roll wave) can now use `forced_roll`, `proc_gate_interval` `forced_talent` and
  the `last_application_expiry` `forced_roll` option.

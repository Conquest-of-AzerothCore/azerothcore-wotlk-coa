# 1359. summon_lifetime setup casts, setup auras and a dummy distance

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-21 point 6; Ranger lot B tool findings (claims 159, 226, 238); extends ADRs 0544 and 1355

## Context

`summon_lifetime` casts its trigger at the dummy at 3 yd and has no way to prepare the caster. Ranger War Falcon claims
need a state first: Phoenix Plumes 705074 summons after a Skullpiercer with Advantage stacks, Falconstrike after a Quick
Shot. The lot B author fell back to `metric_delta` `owned_creature_count` with game-time brackets for 159, 226 and 238.

## Decision

- `summon_lifetime` takes three opt-in fields. `setup_casts` lists spells learned once and cast at the dummy before
  every trigger cast (cooldown reset, cost set, `CasterAuraSpell` set, one global cooldown waited). `setup_auras` lists
  `[spell, stacks]` pairs set on the caster with `set_aura` after the setup casts and removed at the end.
  `dummy_distance` places the dummy through `behaviours.dummy_placement`.
- Both arms run the setup. The treatment reads the owned count after the setup, before the cast, and that read
  opens the spawn polls (the `spawn_at_cast` shape), so a creature present after the setup is `unmeasured`.
- The contract names the setup as a precondition fixture, not a subject of any check. A kill as setup is not modelled.

## Consequences

- Without the fields the steps, contract and creature fixture are unchanged and the finished classes regenerate
  byte-identical.
- No gameplay run: the option reuses the fixture actions of the shipped kinds (`cast`, `set_aura`, `set_power`,
  `reset_cooldown`) and the `spawn_at_cast` read, and the tool lane's rule is a seeded test for each new option.
- Tests: `kinds/test_summon_lifetime.SummonLifetimeSetupTests`.

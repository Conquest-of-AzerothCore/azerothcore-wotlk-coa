# ADR 1610 — A metric_delta can set auras on its own creature right after a setup cast

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker final integration I-26 (claim 366, `803074 mine_targets`); shared tool change under O-12
- **Extends:** `metric_delta` `after_setup_auras` (ADR 1391), `bind_owned` (ADR 1576), `phase_auras` (ADR 0170)

## Context

- Gazlowe's Wisdom 803074 (claim 366) is read by `mine_targets`: the Shrapnel Mine 50600, summoned by the setup cast
  706647 in the after phase only, casts 706648 on up to 5 enemies when Remote Detonation 801798 fires; the entry
  counts the damage events of 706648 from creature entry 50600 (expected 5, control 0).
- 706648 is a ranged Physical spell with `SPELL_ATTR0_NO_ACTIVE_DEFENSE`, cast by the mine, which has no hit of its own
  (the caster's `spell_hit_rating` fixture does not reach it): it rolls `Unit::MeleeSpellMissChance`
  (Unit.cpp:17063). Diagnostic of 32 copies of the scenario on the pair build: 160 `spell_go_count` packets of 706648
  from 50600, 154 damage events, 6 of 32 runs one event short (five different targets over the series); the entry
  flipped 2 of 5 in the I-25 prove.
- No existing option puts an aura on that mine: `phase_auras` and `after_auras` are set at the start of the phase,
  before the setup cast; `bind_owned` binds the creature before the first read, when it does not exist yet (its
  `summon` would create it in the control phase too, which reads 5 instead of 0); `after_setup_auras` names the caster
  or the dummy only.

## Options

1. A new option `after_setup_owned_auras` `{index, entry, auras}`: after setup cast `index` and its wait, one
   `set_aura` per aura with the harness `owned_entry` key (the caster's own creature of that entry).
2. Extend `after_setup_auras` so `on` may be a creature entry: overloads the `[spell, stacks, on, by]` shape and its
   units tuple, and ties two unrelated uses to one parse.
3. Read the five events over runs where all five landed: hides a blast that deals damage to fewer targets.

## Decision

Option 1. Python only, no harness change (`set_aura` with `owned_entry` exists, `GetOwnedCreature`). Absent, the
scenario is unchanged byte for byte. Present, each phase that makes the setup casts gets the steps right after the
named cast's wait; the contract names the creature and the auras and the model carries the option. The aura is set with
the creature as its own caster, as `pet_auras` does (ADR 1609). Refused with `setup_only_before`, like the other
options that act on the after phase's setup casts.

Tinker: `803074 mine_targets` carries `{"index": 0, "entry": 50600, "auras": [[43689, 1]]}`: 43689 is +20% Hit Chance
(aura 333, `HandleAscensionModHitChanceAll`, which adds to a creature's `m_modMeleeHitChance`, `m_modRangedHitChance`
and `m_modSpellHitChance`, SpellAuraEffects.cpp), the aura ADR 1609 gives the Scrapmaw. `MeleeSpellMissChance` subtracts
the ranged hit bonus and clamps at 0.

## Consequences

- Entries without the key generate unchanged; no finished class uses it (`snapshots.py check` for the finished
  classes).
- The scenario bytes of `803074 mine_targets` change by one `set_aura` step and the contract.
- Seeded tests in `metric_delta_options/test_after_setup_owned_auras.py`: the step follows each named setup cast and
  its wait, a later index follows its own cast, an absent option changes nothing, the Tinker mine entry gets exactly
  one step in the after phase between the mine cast and the detonation and only that step is added, refused shapes. A
  mutant that drops the step fails the first and the Tinker tests.

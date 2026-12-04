# 0006. Reflective Shield ends on its first reflect

- Status: proposed (mentor M-5-1 F2-c; owner Q-gd-7 A, SQL authorized, 2026-12-04). The mentor's plan kept the
  script's Check() unchanged; the trace found a second blocker there (Context), so this change waits for the mentor's
  confirmation (class-conformance section 7, item 5).
- Date: 2026-12-04

## Context

Reflective Shield `300927` (claim 23): "Raise your shield and reflect the next harmful spell cast on you within $d."
(bindmysoul: same). In Spell.dbc (sha256 `4e4ed9ba...`) `300927` has DurationIndex 27 (3000 ms), Effect[0] aura 28
SPELL_AURA_REFLECT_SPELLS, Effect[1] aura 42 and no ProcCharges, so only the CoA script can end it:
`AscensionGuardianEvents.cpp` case `300927` removes the aura when the proc event carries PROC_HIT_REFLECT. Lot Q4
measured the aura still up after a reflected Light of the Naaru `41394` (p02, both runs); the reflect itself works.
Live logs hold no `300927` event.

Trace of the reflect proc event:

1. `Spell.cpp:2499-2508` queues a ReflectEvent; `ReflectEvent::Execute` (`Spell.cpp:8574-8579`) calls
   `Unit::ProcSkillsAndAuras` with TAKEN_SPELL_MAGIC_DMG_CLASS_NEG, PROC_EX_REFLECT, phase HIT and no DamageInfo, no
   HealInfo and no Spell.
2. With no damage or heal, `Unit.cpp:7812-7817` types the event PROC_SPELL_TYPE_NO_DMG_HEAL, and the `300927` row's
   SpellTypeMask 1 (`rev_20260908_05_guardian_completion.sql:18`) rejects it in `SpellMgr.cpp:994-997`.
3. With no Spell and no DamageInfo, `ProcEventInfo::GetSpellInfo` (`Unit.cpp:500-512`) returns null, so the script's
   `spell &&` precondition in Check() also rejects the event.

Lane F3 pair f01 (both runs) changed only the SpellTypeMask: the aura still read 1 after the reflected hit and a second
hit 500 ms later was reflected too (caster health 100000). Both blockers are CoA data and CoA code.

## Options

- Keep the server as it is: the shield reflects every harmful spell for 3 s, against the tooltip.
- Let the reflect event reach the script and end the aura on it.

## Decision

The same new `pending_db_world` file as ADR 0005 sets the `300927` SpellTypeMask to 5 (DAMAGE | NO_DMG_HEAL) with an
UPDATE of that column only. Check() accepts a PROC_HIT_REFLECT event without a spell; the energize branch still needs
the spell and a direct hit with damage.

## Consequences

- The first reflected harmful spell ends Reflective Shield; a later spell inside the 3 s lands.
- A non-damaging harmful spell that is not reflected passes the row but not Check() (no damage), so it neither ends the
  shield nor restores Energy.
- Regression: class-file behaviours `300927 metric_delta reflect_consumed` (aura read present after the setup casts,
  0 after one reflected Holy hit) and `300927 metric_delta reflect_next` (two Holy strikes 500 ms apart: 97800 without
  the shield, 98900 with it), controls `reflect_damage` and `energy_hit` unchanged, proven in lane F3 pair f02 (both
  runs, level 60).

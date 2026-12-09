# 1697. A cast while dead claim for peaceful resurrections

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 tool lane T11 (mentor batch M-3, item M-3-1)
- Builds on: ADR 1569

## Context

Resynchronize 807949 "Can be cast while dead, but cannot be used in combat." The `peaceful_resurrect` kind reads the
refusal in combat; nothing read a cast by a dead caster. 807949 has SPELL_ATTR0_ALLOW_CAST_WHILE_DEAD (Attributes
0x10810000); `Spell::CheckCast` refuses a dead caster without it (SPELL_FAILED_CASTER_DEAD).

## Decision

An opt-in `dead` claim. After the in-combat arm, the ally still dead, the caster dies (harness `die`, body
unreleased) and its `alive` and `combat` are read as preconditions (0 and 0, else unmeasured); the same cast is made
while dead and must complete, and the ally answers and must be alive. A spell without the attribute is refused at
generation (Do Over 803578). Without the claim the scenario is unchanged.

## Consequences

- Row 301 splits into two claims: "Can be cast while dead," (`807949 behaviour_cast_combat peaceful dead`) and "but
  cannot be used in combat." (`peaceful refusal`). Prove `t9a`, two runs: every claim of 807949 ok, the dead arm read
  alive 0, combat 0, cast_failure 0, ally alive 1.

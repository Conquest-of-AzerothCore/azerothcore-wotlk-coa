# 1353. cast_state proves a state the spell's cast keeps

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger lot B gap T1; owner question Q-elude stays open for hostile casts

## Context

`cast_state` proves "Usable while feared."-shaped claims by a control spell the state refuses. For stealth no spell is
refused: `Spell::prepare` removes the caster's `AURA_INTERRUPT_FLAG_CAST` and `AURA_INTERRUPT_FLAG_SPELL_ATTACK` auras
for every spell without `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` (`SpellInfo::IsBreakingStealth`; SharedDefines.h titles
the attribute "Does not break stealth"). Ranger Elude 801345 is the class stealth (aura 16 `SPELL_AURA_MOD_STEALTH`,
form 30) with interrupt flags 0x23c07, which include the cast flag. The Ranger claims "Usable while stealthed." and
"Usable while in Elude." (lot B claims 28, 51, 64, 135, 332) had no form.

Exploratory run 20261127-175527 (tool lane plan folder `g5/`): with Elude set on the caster, Quick Shot 572732
(no attribute) and Precision Shot 572113 (attribute, hostile) both end Elude; Guise 520753, Adrenaline Rush 520578 and
Falcon Scout 561395 (attribute, cast on the caster) keep it; all five casts read 0.

## Decision

- `cast_state` takes `kept: true` in place of `blocked_result`: the caster sets the state on itself, casts the control
  spell on itself (cast 0, state 0), sets the state again after the global cooldown and casts the spell on itself
  (cast 0, state 1). Four exact readings, the existing `behaviour_cast_condition` check.
- A control spell carrying the attribute is refused at generation; `kept` and `blocked_result` together, or neither,
  are refused.
- A tested spell that is the state aura, applies aura 16 (stealth) or 36 (shapeshift), or reaches either through a
  trigger-spell effect (64, 142) is refused at generation: it would read `kept` 1 trivially (mentor M-r6-6 Minor).
  Guise 520753, Adrenaline Rush 520578 and Falcon Scout 561395 pass this check.

## Consequences

- Reading "Usable while stealthed" as "does not break stealth" rests on the attribute's meaning; the mentor or the
  owner confirms it before a verdict counts.
- Hostile casts (Precision Shot 28, Knockout 332) end Elude on the hit, so this form cannot prove them; Q-elude stays
  open for them.
- Run 20261127-175729 (temporary class-file entries, control Battle Screech 706399, state Elude 801345): Guise (claim
  64), Adrenaline Rush (claim 51) and Falcon Scout (claim 135) read control 0 / state 0 / allowed 0 / kept 1, all ok.
- Mutant: a kept reading of 0 and a control that keeps the state each alert (seeded).
- The existing form is unchanged; the seven finished classes regenerate byte-identical.
- Tests: `test_behaviours.CastStateKeptTests`.

# 0009. Skull Smash removes bleeds only with Plugging the Hole

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-5-1 (confirmed defect, fix F-bb-9, 2026-12-07)

## Context

Skull Smash `560532`: "Pick up a rock and hurl it at an enemy's skull, disorienting them for `$d` (8 sec vs players).
Damage taken will end this effect.`$?s561314[ Removes all bleed effects on the target.][]`". The bleed clause is shown
only when Plugging the Hole `561314` is known. Plugging the Hole: "Your Skull Smash now removes all bleed effects on the
enemy."

In the server Spell.dbc, `560532` Effect[2] is `SPELL_EFFECT_FORCE_CAST` (140) of `560554` "Blood Loss" (Effect[0]
`SPELL_EFFECT_DISPEL_MECHANIC`, MiscValue 15 bleed, cast by the struck unit on itself). The record carries no condition
on `561314`, and no server code gated it, so every Skull Smash that landed removed the target's bleeds, with or without
the talent. `561314`'s own effects (Effect[0] aura 107 cooldown modifier, Effect[1] `SPELL_EFFECT_DUMMY` with trigger
`560460` "Torpedo") remove nothing. Conformance lot S2 measured Rend `772` gone 800 ms after Skull Smash both without and
with `561314`.

Live (combat log 2026-07-12, 23:50:18): a Skull Smash landed on a target that carried two bleeds from two players (Rend
`17504`, Gutspiller `806885`); both kept ticking until the target died. One landed cast; the log does not say whether
the caster knew `561314`. It is enough to rule out a removal for every caster.

Audit scenario `barbarian-audit-1217-plugging-the-hole` (#4757) read the removal as unconditional ("already delivered by
Skull Smash's own unconditional effect"). No ruling, ADR or code comment asked for that.

## Options

- A: keep the unconditional removal (the talent then buys nothing, against both tooltips and the live line).
- B: gate effect 2 in a hook the class already registers: `barbarian_casts::OnSpellCalculatedTarget` drops
  `EFFECT_2` from the hit's effect mask when the caster lacks `561314`.
- C: a spell script on `560532` that prevents `EFFECT_2`'s default handling, as `SuppressStun` does for other
  Barbarian abilities. It needs a `spell_script_names` row, that is a SQL change.

## Decision

B. The hook runs at the end of `Spell::DoAllEffectOnLaunchTarget`, after the launch-phase handlers (the force cast acts
only in the hit phase) and before `Spell::DoAllEffectOnTarget` reads the mask; the gate checks the caster itself, of any
class, for the passive's aura `561314`. `560554`, `561314`'s own effects and the 8 s player duration of `560532`
(`SpellMgr.cpp`, ADR 0007) are unchanged. No SQL.

## Consequences

- Without `561314`, a landed Skull Smash disorients and slows as before and leaves the target's bleeds. With `561314`,
  it also removes them. Players without the talent lose a removal they had on this server only.
- Scenario `barbarian-skull-smash-bleed-removal-needs-plugging-the-hole` reads the three states (no talent: bleed stays;
  talent: bleed gone; talent with Smash `501034` in place of Skull Smash: bleed stays). The `561314` `bleed_removed`
  behaviour entry of `classes/barbarian.json` reads the same contrast for claim 83.
- The audit scenarios for #1217 and #1144 keep their steps (they learn `561314` before the cast, or do not read the
  bleed); their texts now state the conditional reading.
- `561314`'s hidden cooldown modifier on `807046` and its Torpedo dummy stay as they are (observation, not changed).

# 0025. Fray Magic silences the unit it interrupted

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-8 (confirmed defect, text and live 4 of 4, lane F21, no SQL)

## Context

Fray Magic `510236` says "Stop your enemies' timeline, interrupting their spell cast for $d. Successfully
interrupting an enemy will additionally silence them for $510237d." (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`). Its only effect is
`SPELL_EFFECT_INTERRUPT_CAST` (68) at the enemy target; nothing in the DBC triggers Frayed `510237` (effect 0
`SPELL_AURA_MOD_SILENCE`, DurationIndex 35 = 4000 ms) and no class code cast it. Lot C1 read 510237 absent after
an interrupt of the dummy's Evocation `12051` channel (`510236 silence` alert in both runs) while the interrupt and
the school lockout were ok.

Live (mentor M-2-8): the 4 `SPELL_INTERRUPT` events of 510236 in the logs each have 510237 applied on the same target
at the same instant.

## Options

- A `spell_script_names` row and a SpellScript on 510236. Rejected: SQL is not authorised, and the effect handler
  does not tell whether a cast was actually interrupted.
- The class `AllSpellScript::OnSpellSuccessfulInterrupt` hook, which `Spell::EffectInterruptCast` calls once per
  target only after at least one cast was interrupted. Chosen (Felsworn and Necromancer use the same hook).

## Decision

- `chronomancer_control_effects::OnSpellSuccessfulInterrupt` casts `510237` (triggered) from the caster on the
  interrupted unit when the interrupting spell is `510236`.
- A Fray Magic cast at a unit that casts nothing interrupts nothing and applies no silence.

## Consequences

- Lot C1's `510236 silence` reads 1 after the interrupt; `silence_none` stays 0; `interrupt`, `lockout_held` and
  `lockout_free` are unchanged.
- New entries `510236 silence_held` (510237 present 3500 ms after the cast) and `silence_gone` (absent at 4500 ms).
- Recorded, not changed: Frayed's own description says "3 sec" while its duration is 4000 ms (class-end text list).
  50 live Frayed events have no logged Fray Magic interrupt near them; the server follows the text.
- Claim 26 (audit index).

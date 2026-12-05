# 0009. Turn the Blade procs on a parried melee ability

- Status: accepted (mentor M-8-4; owner Q-gd-10 A, SQL authorized, 2026-12-04).
- Date: 2026-12-04

## Context

Turn the Blade `707170`: "Parry the next attack against you within $d. Successfully parrying an attack in this way will
disarm the enemy's melee weapons for $707722d." Live logs hold no event of `707170` or `707722` (186 logs).

The `707170` row of `spell_proc` (`rev_20260908_05_guardian_completion.sql:19`) has ProcFlags 40 (taken auto attack 8
plus taken melee-class spell 32), so it intends abilities, with SpellTypeMask 1 (DAMAGE). A parried ability deals no
damage and `Unit.cpp:7803-7817` types it PROC_SPELL_TYPE_NO_DMG_HEAL, which mask 1 rejects (`SpellMgr.cpp:994-997`).
Only a parried auto attack consumed the charge and disarmed (lot D-273). The charge also stayed on after a parried
ability, so the +100% parry (Effect[1] aura 47) kept parrying further abilities until a white swing or the end of the
window.

## Options

- Keep the data: a parried ability never disarms and the parry outlasts "the next attack" (owner option B).
- Reword the tooltip to auto attacks only (option C).
- Type the parried ability into the row: a parried melee ability counts as the next attack (option A).

## Decision

A new `pending_db_world` file sets the `707170` SpellTypeMask to 5 (DAMAGE | NO_DMG_HEAL) with an UPDATE of that column
only, as ADR 0006 did for `300927`. In `AscensionGuardianEvents.cpp`, `case 707170:` is split out of the shared
`802188`/`504910` branch in `Check` to require `!outgoing && !(event.GetHitMask() & (PROC_HIT_MISS | PROC_HIT_DODGE |
PROC_HIT_EVADE | PROC_HIT_IMMUNE))`, so missed or dodged attacks do not consume the single parry charge without
parrying or disarming while parried and landed hits still do.

## Consequences

- A parried creature melee ability consumes the charge and disarms the attacker, as a parried auto attack does.
- A dodged or missed attack leaves Turn the Blade `707170` intact and applies no disarm; a landed hit consumes the charge.
- Counter Stance `802188` and `504910` keep their separate branch and are not changed here.
- Regression: class-file behaviours `707170 metric_delta ability_disarm` (an untriggered creature melee ability, Speed
  Slash `2118233`, parried 500 ms after the cast: `707722` read on the striker, 0 before) and `ability_consumed`
  (`707170` read 0 on the caster after it), proven ok in two runs; `disarm_expiry` unchanged and still ok; and standalone
  scenario `apps/coa-gameplay-test/scenarios/guardian-turn-the-blade-miss-dodge-preserves-charge.json` (dodged ability,
  missed/dodged burst, parried ability, and behind-target landed ability).

# 0010. Scattering Blades adds its chance to Aspect of the Warden once

- Status: accepted (mentor M10-1, 2026-12-02)
- Date: 2026-12-02

## Context

Scattering Blades `806738`: "Your Warden's Blade now increases the chance to trigger Aspect of the Warden by
$806739s1% for $806739d." The aura `806739` has Effect[0] aura 107 `SPELL_AURA_ADD_FLAT_MODIFIER`
`SPELLMOD_CHANCE_OF_SUCCESS` (misc 18), BasePoints 9 + 1 = 10, on class mask word 2 = 262144, Aspect of the Warden
`801128`, whose ProcChance is 10. Tooltip and DBC give 10 + 10 = 20%.

`AscensionStarcaller::Aspect` read `Amount(806739)` while the aura was up and passed it to `Chance()` as an explicit
bonus for `801128`; `Chance()` then applied `SPELLMOD_CHANCE_OF_SUCCESS` from the same aura through
`Player::ApplySpellMod`, so the 10 points counted twice: 30%. A lane F pair on the pre-fix build, with a fixture that
removes and sets `806739` before every Auto Shot so each roll sees a fresh 8000 ms aura, read 0.3030 and 0.3046
(99% intervals [0.2952, 0.3108] and [0.2926, 0.3165]); the earlier 0.2455 / 0.2478 readings came from a fixture that
let the aura expire in a quarter of the rolls (mentor M10-1).

## Options

- Keep the explicit bonus and drop the spell modifier (the aura then works only through this one script line).
- Drop the explicit bonus and let the DBC spell modifier act, as it does for every other chance modifier.

## Decision

The explicit bonus goes. `Chance()` loses its `bonus` parameter, which no caller passes any more; the roll is the
ProcChance plus the caster's `SPELLMOD_CHANCE_OF_SUCCESS` modifiers.

## Consequences

- Aspect of the Warden procs 20% of the time with Scattering Blades up, 10% without.
- Regression: class-file behaviour `806738 behaviour_metric_delta blades_chance_rate` (20%, 12 parts, aura removed
  and set before every Auto Shot) with `801128 behaviour_metric_delta aspect_warden_rate` (10%) as the control.

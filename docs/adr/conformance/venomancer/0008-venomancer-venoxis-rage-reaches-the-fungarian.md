# 0008. Venoxis Rage reaches the Fungarian

- Status: accepted (cause established by the fix author FX1 under mentor decision D-6, 2026-11-30)
- Date: 2026-11-30

## Context

Venoxis Rage 707224: "Your Mycosis now enrages your Fungarians for $805431d, increasing its damage and attack speed by
$805431s1% for $805431d." Mentor ruling Q2 takes 30% for both (the server already sets 805431 effect 1 to 30).

The B7 entry `707224 attack_speed` read the Fungarian 45896 attack time at 2000 ms after a Mycosis 804986 hit, against
2000 / 1.30 = 1538.46; the triggered cast of 805431 was refused with SPELL_FAILED_DONT_REPORT.

Cause: the class event script casts 805431 from the player at each owned Fungarian (`AscensionVenomancerEvents.cpp`,
case 707224). Spell.dbc 805431 has `CasterAuraSpell` and `TargetAuraSpell` 807154 (Fungarian Passive). The triggered
cast skips the caster check, but `SpellInfo::CheckTarget` always checks `TargetAuraSpell`, and no code or creature
data gives the Fungarian 807154. The refusal returns SPELL_FAILED_TARGET_AURASTATE, which a cast with
TRIGGERED_DONT_REPORT_CAST_ERROR reports as SPELL_FAILED_DONT_REPORT.

## Options

- Clear 805431's caster and target aura requirements in `ApplyContracts`, where the class already rewrites 805431.
  Chosen: the script that casts it already chooses the Fungarians.
- Give the Fungarian its 807154 passive. Rejected: 807154 also carries a 40% movement speed aura, a gameplay change
  beyond the report.

## Decision

`ApplyContracts` sets 805431 `CasterAuraSpell` and `TargetAuraSpell` to 0.

## Consequences

A Mycosis hit enrages the caster's Fungarians: 30% damage and 30% attack speed for $805431d. Regression: the class
file entry `707224 attack_speed` (2000 ms before the learn, 1538.46 ms after).

Measured after the fix (two runs): Fungarian attack time 2000 ms before the learn, 1538.46 ms after Mycosis.

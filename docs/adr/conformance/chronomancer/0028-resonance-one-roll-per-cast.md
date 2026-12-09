# 0028. Resonance rolls once per Artificer's Wand cast and per Crystal Cannon launch

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-2 (confirmed defect by text, lane F25, no owner card), lot A2 fix note fn-a2-3
- Claim: 178

## Context

Resonance `706079` says "Casting Artificer's Wand or Crystal Cannon now has a $h% chance to reduce the cooldown of
Hasten by $/1000;570084s1 sec." (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): ProcChance 35, effect 0 aura 42 triggering
Precision Crafted Orbs `570084` (effect 165, Hasten `801304`, BasePoints -1001). The DBC gives ProcFlags 0.

The proc comes from `rev_20260918_32_chronomancer_resonance_proc.sql` and
`rev_20261031_98_chronomancer_resonance_crystal_cannon.sql`: family mask word 2 `0x1200` (each `561064` wand attack
and each `560134` Crystal Cannon attack), ProcFlags 256, SpellPhaseMask 2, AttributesMask 2, Chance 35. One
Artificer's Wand cast makes two `561064` attacks and one Crystal Cannon `704481` (aura 23, 500 ms) two `560134`
attacks, so each rolled twice. Lot A2 read 0.697 to 0.703 payload casts per Artificer's Wand cast over 25,344
casts, and with the roll forced 2 per Artificer's Wand cast and 2 per Crystal Cannon (`706079 res_rate`, `res_aw`,
`res_cc`, two runs).

No live event of `706079` or `570084` exists (0 in 279 logs). The tooltip word "Casting" is per cast on live for
Discovery (class ADR 0027, M-2-1).

## Options

- Keep the hit-phase proc. Rejected: two rolls per cast (1 - 0.65^2 per cast).
- An internal cooldown on the row. Rejected: SQL, and it would still give 1 - 0.65^2 when both attacks roll.
- Neutralise the proc effect in the class contract and roll once from the class cast hook. Chosen (no engine proc
  hook can veto one of the two rolls).

## Decision

- `ApplyAscensionChronomancerTalentContracts` turns `706079` effect 0 into `SPELL_AURA_DUMMY` with no trigger spell.
- `chronomancer_talent_casts::OnSpellCast` rolls once for a non-triggered Artificer's Wand cast (family 28 word 2
  `0x400`) and once for each Crystal Cannon launch `704481` (in game it is launched by Wand Mastery `806216` and
  Crystal Cannon `806204`; the hook does not test the triggered flag, and the scenario
  `resonance-crystal-cannon-proc-10371` casts it directly), when the caster has `706079`: the chance is `706079`'s ProcChance with the caster's `SPELLMOD_CHANCE_OF_SUCCESS`
  modifiers, as `Aura::CalcProcChance` applies them; a success casts `570084` on the caster.

## Consequences

- Prove runs 1 and 2 (`.cache/prove/la-b`): `706079 res_rate` 0.3543 and 0.3465 payload casts per cast (35 %, the
  lot's 25,344-cast sizing), `res_aw` 1, `res_cc` 1, `res_wot` 0: all ok.
- The `706079` row still procs on every attack; effect 0 does nothing there.

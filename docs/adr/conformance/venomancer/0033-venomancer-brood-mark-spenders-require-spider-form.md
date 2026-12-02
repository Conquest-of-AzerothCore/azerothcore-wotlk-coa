# 0033. Brood Mark spenders require Spider Form

- Status: accepted (owner ruling O-23, card Q-v-15, 2026-12-02)
- Date: 2026-12-02

## Context

All three Brood Mark spenders display `$?a800841[|cffffffff][|cffff3232]Requires Spider Form|r` in their tooltips:

- Facemelter (chain 800871, ranks 1-8 including 572901),
- Widowmaker (chain 804961, ranks 1-9 including 805517 and 573342),
- Rotfang (chain 804977, ranks 1-9 including 807605).

Server `Spell.dbc` sets `CasterAuraSpell = 804972` (Brood Mark) and `Stances = 0`. `venomancer_spells::OnSpellCheckCast`
(`AscensionVenomancerAbilities.cpp`) checked only `!Count(player, Brood)` (`SPELL_FAILED_NO_POWER`), so a Venomancer
carrying Brood Marks could cast any spender outside Spider Form (including in Beetle Form or unshifted). A full scan
of server `Spell.dbc` confirmed no talent, passive, or item (including Vile Fangs 706036) promises casting these
spenders outside Spider Form, and that Widowmaker rank 6 (805517) is a player-learned rank in chain 804961.

## Options

- Enforce Spider Form (`800841`) for `Spender(info)` in `OnSpellCheckCast` with `SPELL_FAILED_ONLY_SHAPESHIFT`
  (matching Hive Instinct 804968's check in the same hook). Chosen by the owner (O-23).
- Keep Brood Mark as the only gate and treat the tooltip line as advisory. Rejected by the owner.

## Decision

In `venomancer_spells::OnSpellCheckCast` (`AscensionVenomancerAbilities.cpp`), after the existing `if (!player ||
spell->IsTriggered() || result != SPELL_CAST_OK) return;` guard, a `Spender(info)`
refuses without the Spider Form aura, before the Brood Mark check and without replacing an earlier refusal (Parasite
800921 keeps `SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW`).

`Spender(info)` matches `Any(info, {804961, 800871, 804977})`, covering every rank of Facemelter, Widowmaker (including
805517 and 573342), and Rotfang. Beetle Form does not satisfy `Spider`; triggered casts remain exempt.

## Consequences

- Gameplay change: Facemelter, Widowmaker, and Rotfang (all ranks) fail with `SPELL_FAILED_ONLY_SHAPESHIFT` outside
  Spider Form even when Brood Marks are held.
- Regressions: `572901`, `573342`, `807605`, `805517` `spider_form_gate` (0 casts outside Spider Form, 1 cast in it);
  existing behaviour entries and value scenarios (`cast_auras`) that cast those spenders now set Spider Form `800841`
  as a precondition fixture without changing expectations.

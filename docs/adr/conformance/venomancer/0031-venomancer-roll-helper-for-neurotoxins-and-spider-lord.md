# 0031. Venomancer Roll helper for Deadly Neurotoxins and Spider Lord melee

- Status: accepted (owner ruling O-21, card Q-v-13, 2026-12-02)
- Date: 2026-12-02

## Context

Owner ruling O-12 (Venomancer ADR 0028) made `AscensionVenomancer::Chance` apply `SPELLMOD_CHANCE_OF_SUCCESS` before
rolling. Two proc gates in `AscensionVenomancerEvents.cpp` remained direct `roll_chance_i` calls outside `Chance`:

- Deadly Neurotoxins 504375 (`AscensionVenomancerEvents.cpp:188`): `roll_chance_i(GetSpellInfo()->ProcChance)` (40%)
  before extending Rotfang 804977 by 1 sec (504795).
- Spider Lord 704264 melee auto-attack route (`AscensionVenomancerEvents.cpp:91-92`):
  `roll_chance_i(sSpellMgr->GetSpellInfo(560988)->ProcChance)` (15%) before summoning Scarab 560989.

`Chance(player, id, cooldown)` could not be used directly for 560988 because the player carries 704264, not 560988.
Without `SPELLMOD_CHANCE_OF_SUCCESS`, the conformance forcing fixture cannot force either roll. The inertness check
(rootcause `c10.md`) confirmed that 504375 and 560988 are family 35 with all-zero `SpellFamilyFlags`, absent from
server `SpellAffect.dbc`, and that `roll_chance_f(c)` keeps the same odds as `roll_chance_i(c)`.

## Options

- Extract `Roll(Player*, SpellInfo const*)` from `Chance` and call it from `Chance`, 504375 and 560988 only. Chosen
  by the owner (O-21).
- Leave the two rolls direct and keep the slots at status 5. Rejected by the owner.

## Decision

Extract `bool Roll(Player* player, SpellInfo const* info)` in `AscensionVenomancer.h` / `AscensionVenomancer.cpp`:
read `float(info->ProcChance)`, apply `player->ApplySpellMod(info->Id, SPELLMOD_CHANCE_OF_SUCCESS, chance)`, and
return `roll_chance_f(std::clamp(chance, 0.0f, 100.0f))`. Call `Roll` from `Chance`, `case 504375` (`Proc`), and
`case 704264` (`Check`). The three other raw rolls (Envenomed Weapons, 806603 critical route, and 503799) stay
unchanged.

## Consequences

- Inert in play: no live modifier reaches 504375 or 560988; whole-percent odds are unchanged.
- Regressions: `504375 rotfang_extend` (forced roll 504375, Rotfang duration extended by critical Venom Fang hits) and
  `704264 scarab_melee` (forced roll 560988, melee auto-attacks in Beetle Form summon Scarab 999299).

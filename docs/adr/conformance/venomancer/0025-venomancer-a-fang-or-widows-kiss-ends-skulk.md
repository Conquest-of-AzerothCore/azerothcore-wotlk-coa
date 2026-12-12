# 0025. A Venom Fang or Widow's Kiss ends Skulk

- Status: accepted (owner ruling O-9, card Q-v-3, 2026-12-01)
- Date: 2026-12-01

## Context

Skulk 800843: "While Skulking, your next Venom Fang[ or Widow's Kiss] has no cost and deals
${$800906m1+$800906ppl1}% increased damage". Skulk's Effect[0] (aura 23, every 500 ms) triggers Tunneling 800906,
which carries the cost and damage modifiers; the Venomancer cast hook consumes 800906 after a Fang or a Widow's Kiss.

Venom Fang (800880 chain, 502903) carries SPELL_ATTR1_ALLOW_WHILE_STEALTHED (AttributesEx 544). Spell::prepare removes
the AURA_INTERRUPT_FLAG_CAST auras only for a cast that breaks stealth (Spell.cpp:3758-3773,
SpellInfo::IsBreakingStealth), so Skulk stayed and its 500 ms trigger granted Tunneling again: every Fang while
Skulking was free and boosted. Batch 1 measured it (`free_fang next`: the second Fang 1.6 s later was accepted at 0
Energy, 0 against 85). One live log (2026-06-06-03.39.47, lines 170-174) shows Skulk removed 1 ms after a Venom Fang
cast. The owner chose option (a) of card Q-v-3: the Fang or Widow's Kiss ends Skulk.

## Options

- (a) Remove Skulk in the Venomancer cast hook after a non-triggered Venom Fang or Widow's Kiss. Chosen.
- (b) Keep the stock behaviour (unlimited free boosted Fangs while Skulking). Refused by the owner.
- Clear SPELL_ATTR1_ALLOW_WHILE_STEALTHED on Venom Fang through a SpellInfo correction. Rejected: it changes the
  spell's DBC attribute for every stealth, not only Skulk, while the ruling names Skulk.

Widow's Kiss 504705 has no ALLOW_WHILE_STEALTHED, so the stock Spell::prepare path already removes Skulk when its cast
starts; the hook names it too so that both spells of the ruling end Skulk in one place.

## Decision

`venomancer_spells::OnSpellCast` (`AscensionVenomancerAbilities.cpp`) removes Skulk after a non-triggered cast of a
Venom Fang rank or Widow's Kiss 504705, after `Finish` consumed Tunneling. The hook runs after the launch phase, so the
Fang that ends Skulk keeps its free cost and its Tunneling damage. Skulk carries SPELL_ATTR0_COOLDOWN_ON_EVENT, so its
10 s category cooldown starts on that removal (SpellAuras.cpp), and Bugging 706026's 4 s helper starts as for any
other exit from Skulk.

## Consequences

- Regressions (spell 800843): `free_fang` (its `next` arm: the second Fang is refused at 0 Energy, 85),
  `fang_ends` (Skulk 1 before, 0 after a real Venom Fang 502903) and `kiss_ends` (the same after Widow's Kiss
  504705, with its 807600 and two 807244 stacks as fixtures). Control: Skitter 800848 `skulk_kept`.
- Reruns: every 800843 and 706026 entry (Bugging's warm-up Fang now ends Skulk; its trials set Skulk again).
- Gameplay change: one free boosted Fang or Widow's Kiss per Skulk, then the caster is out of stealth.

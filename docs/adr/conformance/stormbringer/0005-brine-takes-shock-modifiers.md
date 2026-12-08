# 0005. Brine takes the Shock-only modifier talents

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-sb-6 A (2026-12-07)

## Context

Brine's tooltip says it "Scales with modifiers to Shock". Seven talents modify Shock through aura 107 / 108 effects
masked on Shock's family flag only (word 0 0x800): Electric Energy 804278, Shocking 705683, High Voltage 570192,
Invoking Storms 705667 and 707793, Master Elementalist 705662, Titanic Thunderbolt 705653 and 707794, Lightning Cage
560030. Brine (family 22, word 1 0x80) matched none of them, while other modifiers already carry Brine's bit in the DBC
(Studious, Amped Flow, Cloudsurfer).

## Options

- Leave the masks as the DBC has them: the tooltip clause stays unmet for these seven talents.
- Owner choice A: add Brine's bit to every aura 107 / 108 effect of these talents that names Shock.

## Decision

Option A. `AscensionStormbringer::ApplyContracts` (`ShareShockModifiersWithBrine`) ORs word 1 0x80 into each
aura 107 / 108 effect whose word 0 holds 0x800, for the nine records listed above and no other.

## Consequences

- Windpelt 806016 (family 22, flags [0, 128, 16384], Nature damage with one bounce) is the only other spell with
  Brine's bit, so it takes the same seven modifiers, as it already takes the DBC's own Brine masks. It is in no
  Stormbringer claim list.
- Shocking 705683 (Talent.dbc 27137) is not passive (Attributes 384, no stance), so a learn never applies its aura:
  it delivers nothing to Shock or Brine on a plain learn. High Voltage 570192 has no incoming DBC link, so nothing in
  the data applies it. Whether either is obtainable was not verified; the class-file arms set the aura directly to
  test the mask. Both are observations, not claims.
- Scenario `stormbringer-brine-shock-modifier-talents` asserts each talent on Brine, with a Shock control for five of
  them; the class file holds one Brine-with / without entry per talent.

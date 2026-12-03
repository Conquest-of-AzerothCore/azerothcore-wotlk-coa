# 0019. Starfire Shot, Moonblade and Celestial Strike add their flat part after the weapon percent

- Status: accepted (owner ruling Starcaller Q-sc-5, 2026-12-02)
- Date: 2026-12-02

## Context

Three Starcaller strikes pair a NORMALIZED_WEAPON_DMG effect (a flat amount) with a WEAPON_PERCENT_DAMAGE effect:
Starfire Shot (`801978` chain, `804469` at level 60: 200% plus 801977's 128 and 0.09 x maximum mana), Moonblade
`801125` (130% plus Intellect x 1) and Celestial Strike (`800496` chain, `502292` at level 60: 105% plus 152 + 1..23).
Their tooltips show the flat part as a separate amount after the percent. `Spell::EffectWeaponDmg` adds the flat part
to the weapon damage before it applies the percent unless the spell carries `AscensionFlatAfterWeaponPercent`; no DBC
field orders the two, and the archived live logs hold no Starfire Shot event.

ADR [0010](../../0010-argent-blade-flat-bonus-after-weapon-percent.md) asks for evidence per class before the flag is
used; the owner settled the same question for Cultist (ADR cultist 0026), Bloodmage (ADR bloodmage 0033) and Sun
Cleric (ADR sun-cleric 0029).

A lane F pair on the pre-fix build read, in both runs: Starfire Shot 969 and +1840 for +10000 maximum mana (2 x 900);
Moonblade 4085 / 4093 at Intellect 3105 (the Intellect term inside the 130%).

## Options

- Keep the engine order and align the texts to the doubled amounts.
- Add the flat part after the weapon percent (owner card Q-sc-5, option A).

## Decision

The owner chose A on 2026-12-02. `AscensionStarcaller::ApplyContracts` sets `AscensionFlatAfterWeaponPercent` on the
`801978`, `801125` and `800496` families. No shared engine code changes.

## Consequences

- Starfire Shot deals 200% of the weapon plus its Arcane amount once; Moonblade 130% of the weapon plus the Intellect
  amount; Celestial Strike 105% of the weapon plus 153 to 175.
- The Celestial Strike tooltip shows the flat part as `$m2 / ($m1 / 100)` (145.71 at level 60), which equals the
  server value only inside the percent; the text is aligned in a separate client-text change.
- Regression: class-file behaviours `804469 behaviour_metric_delta power1_hit` (+900 for +10000 maximum mana),
  `802680 behaviour_metric_delta moonblade_int` (3159 at Intellect 3105) and `502292 behaviour_hit_ratio
  flat_after_percent` (the Celestial Strike ratio for +1000 weapon damage, with the attack power precondition
  `flat_after_percent_ap`).

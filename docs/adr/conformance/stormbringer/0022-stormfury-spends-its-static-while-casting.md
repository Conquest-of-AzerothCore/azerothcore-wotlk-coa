# 0022. Stormfury spends its Static while another spell is being cast

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-2-4 (F-1), confirmed defect, no owner card

## Context

Stormfury 532751 says "Depletes 50 Static", and the server's own cost table holds the row
`{16, 532751, 532751, 803102, 50, Fixed}` (`AscensionCustomResourceData.h`). Lot M measured Static 100 before and
100 after a real cast, while Body of Lightning and Invigorating Surge lost 25 in the same run.

Stormfury carries `SPELL_ATTR4_ALLOW_CAST_WHILE_CASTING` (AttributesEx4 0x80 in the server Spell.dbc). `Spell::Spell`
adds `TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_CAST_DIRECTLY` to every spell with that attribute, and
`Spell::IsTriggered()` is true for any bit of `TRIGGERED_FULL_MASK`. `AscensionResourceService::OnSpellCast`
(`AscensionCompat.cpp`, a shared CoA file) returned on `IsTriggered()`, so the cost rule never ran for Stormfury.

Reach, read against the DBC: of the class-16 gain and cost rule rows, Stormfury is the only rule spell with the
attribute.

## Options

- Clear the attribute on 532751: the spell would no longer be castable while casting, which its DBC record allows.
- Treat every cast-while-casting spell as untriggered in `OnSpellCast`, for every class: reaches the other classes'
  soul consumption and gain rules in the same function.
- Treat a class-16 player's cast as untriggered when its only triggered bits are the cast-while-casting pair (the
  expression the Necromancer already uses, `AscensionNecromancerAbilities.cpp`).

## Decision

The third option. `IsStormbringerCastWhileCasting(player, spell)` is true for a class-16 player, a spell with
`SPELL_ATTR4_ALLOW_CAST_WHILE_CASTING` and no triggered bit besides that pair; `OnSpellCast` returns on `IsTriggered()`
only when it is false. `OnCheckCast` is unchanged: the DBC caster-aura gate 707050 already refuses Stormfury below
50 Static.

## Consequences

- Stormfury spends 50 Static. Other classes keep their paths in `OnSpellCast` unchanged.
- `AscensionCompat.cpp` is a shared CoA file: the finished-class rerun the source stage prints applies.
- Scenario `stormbringer-stormfury-depletes-static` reads Static 100 -> 50 with the marker 707050, with Body of
  Lightning 100 -> 75 as a control. The class file's `532751 depletes_static` and the spender and generator entries
  of Body of Lightning, Invigorating Surge and Gale prove the same. Commit `ca63f0c457`.

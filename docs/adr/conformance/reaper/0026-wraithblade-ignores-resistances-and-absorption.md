# 0026. Wraithblade ignores resistances and absorption

- Status: accepted (fix lane, mentor decision M-r11-6, 2026-11-30)
- Date: 2026-11-30

## Context

Wraithblade `806823` (claim 348), rank 7 of the chain `805258` -> `806818`..`806824`: "Strike for $s3% Weapon Damage
plus ${$m2+0+$sp*0.625+$ap*0.18} Shadow damage, ignoring resistances, absorption, and invulnerability effects." Every
rank is Shadow, melee damage class, with `SPELL_ATTR0_NO_IMMUNITIES` and `SPELL_ATTR2_NO_SCHOOL_IMMUNITIES` (server
DBC set 4e4ed9); `Unit::IsImmunedToSpell` returns false for such a spell (`Unit.cpp:1126`), so the invulnerability
words already hold. `Unit::CalcAbsorbResist` skips the partial resist and every absorb only for a spell with
`SpellInfo::AscensionIgnoreAbsorbAndResistance` (`Unit.cpp:2723`), which the Reaper contracts did not set: the ADR 0025
arms recorded resisted damage on the level-60 dummy (base 1129 / 1333, ap 8257 / 9254 over 20 hits).

Live Ascension logs (coa-history, 186 logs, raw lines): 578 Wraithblade hits (ranks 806821, 806822, 806823), none
resisted, absorbed or blocked, and no miss event of any kind. Soul Strike `500646`, a Shadow weapon strike of the same
class, was partly resisted on 2 of its 14 hits in the same logs (log 103: 558 with 62 resisted on Pyroguard Emberseer,
545 with 136 resisted on General Drakkisath, two targets Wraithblade hit unresisted in that log). The owner rule of
2026-11-30 puts live logs first.

## Options

- Set `AscensionIgnoreAbsorbAndResistance` on the chain in the Reaper contract, the Templar and Pyromancer shape
  (Felsworn ADR 0017 for the absorb-only flag).
- Set `SPELL_ATTR4_NO_CAST_LOG` (Witch Hunter ADR 0014): skips the resist only, while the tooltip also names
  absorption.
- No change and a text alignment: contradicted by the live hits.

## Decision

`reaper_spell_contracts::OnLoadSpellCustomAttr` sets `AscensionIgnoreAbsorbAndResistance` on every spell whose first
rank is `805258` (`SpellMgr::GetFirstSpellInChain`; spell ranks load before the custom attributes).

## Consequences

- A Wraithblade hit reaches health whole through the target's resistances, school absorbs and mana shields, and the
  shields keep their amount. School immunities were already ignored through the DBC attributes.
- Keyed to the 805258 chain; Soul Strike and every other Reaper spell keep their resists and absorbs. The flag's only
  reader is `Unit::CalcAbsorbResist`; no SQL, DBC or client text change.
- The ADR 0025 arms read 0 resisted damage from now on; their slope is unchanged, since they sum landed plus resisted.
- Regression: catalog scenario `reaper-wraithblade-ignores-mitigation.json`, without the target resistance fixture
  823764 (the dummy's Shadow resist chance reads 12%): 30 Wraithblades with 0 resisted hits and 0 resisted damage
  against 24 of 30 Soul Strikes partly resisted (1057 resisted); Staffguard 706583 fixed at 100000 on the dummy reads
  100000 after each of 10 Wraithblades with 0 absorbed, while 10 Soul Strikes report 2705 absorbed; with Divine Shield
  642 on the dummy, 5 of 5 Wraithblades deal damage and 0 of 5 Soul Strikes (run `20261130-171334`).

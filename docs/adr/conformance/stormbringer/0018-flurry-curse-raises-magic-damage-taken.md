# 0018. The Flurry curse raises Magic damage taken, against its DBC sign

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-sb-12 A (2026-12-08)

## Context

Flurry 707543 says "... and increasing their Magic damage taken by $807464s2%." The curse 807464 (SpellFamilyName 18)
has Effect[1] aura 87 SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, misc 126, BasePoints -3 + DieSides 1 = -2, no per-level
term: the target took 2% less Magic damage (class file `707543 debuff_damage` read -2.01% to -1.97% over 5 runs). The
sibling record Cursed Blood 803722 carries +2. `stormbringer_pet_contracts::OnLoadSpellCustomAttr` already set the
effect to +2, but tested SpellFamilyName 22 and never ran on the family-18 record. Live logs hold no event of 807464
or 807555.

## Options

- Keep the DBC value (the standing live > DBC > text rule), expect 0.98 and reword the text.
- Owner choice A: follow the text, +2%, as for Shocking Aegis (ADR 0007).

## Decision

Option A, an owner exception to the DBC-before-text rule; the PR says so. The override keeps its spell id and aura
87 guards and drops the family test, so it sets Effect[1] to +2 on the record as it is. It writes the same value on a
second pass or on a corrected DBC.

## Consequences

- The class file's `707543 debuff_damage` reads +2% (expected 1.02); no SQL.
- The curse lands with the Flurry DoT 807555, so the DoT ticks rise by 1.02 / 0.98: `707543 dot_sp0` 777 -> 812 and
  `dot_sp20000` 29575 -> 30786, scenario `stormbringer-flurry-dot-level-term` 111 -> 116 a tick and 2219 -> 2310 at
  +1000 spell power (re-banded; ADR 0016 amended).

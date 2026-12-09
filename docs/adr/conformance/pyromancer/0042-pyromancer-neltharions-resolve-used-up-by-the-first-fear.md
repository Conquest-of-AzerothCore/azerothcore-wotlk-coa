# 0042. Pyromancer Neltharion's Resolve is used up by the first fear it stops

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-2f-2 (lane F22)
- Owner answer: Q-py-9 A (owner page answers, 2026-12-07 22:15), one new SQL file authorised if needed

## Context

Neltharion's Resolve 520488 reads "Place Neltharion's resolve on all party members, warding them against fear. The
next fear effect used against the target will fail, using up the ward. Lasts `$d`." (60 s). The DBC gives effect 35
(area aura, party) with aura 77 (mechanic immunity), MiscValue 5 (fear), and no proc flags or charges. Nothing in the
server referred to 520488, so the ward stopped every fear for its whole duration.

Live logs (four logs, 2026-08-02 to 2026-08-30, mentor parse M-2f-2): 169 of 169 fears refused as `IMMUNE` on a ward
holder remove that holder's ward within 100 ms, and at the same instant every ward of the same cast, the caster's
included; the ward does not come back before the next cast; without a fear it lasts 59 to 61.5 s.

## Options

- A `spell_proc` row for 520488 (taken negative spell flags, HitMask 256) and an aura script bound through
  `spell_script_names`: works, but needs a new SQL file and the maintainer's label.
- Generate the proc entry from the DBC by giving 520488 proc flags in the class contract: the engine generates
  entries only for trigger auras (`isTriggerAura`), aura 77 is not one, and a generated entry has HitMask 0, which
  accepts only normal and critical hits on the taken side.
- A class `AllSpellScript` on `OnSpellHitResult`: the hook runs for every target of every spell with its miss result,
  `IMMUNE` included, and needs no row.

## Decision

The third option, so no SQL file is written. `pyromancer_neltharions_resolve` in `AscensionPyromancerAuras.cpp`: when a
negative spell carrying the fear mechanic (on the spell or on one of its effects) misses a target as `IMMUNE` or
`IMMUNE2`, every Neltharion's Resolve applied to that target is removed from its owner with
`AURA_REMOVE_BY_ENEMY_SPELL`, so the area aura leaves every member of that cast.

Regressions:

- `scenarios/pyromancer-neltharions-resolve-used-up.json`: level 60 caster and grouped ally warded; a hostile
  Frostbolt 116 on the ally lands and leaves both wards; a hostile Fear 5782 on the ally is refused and both wards are
  gone; a second Fear 2 s later lands and neither ward is back.
- `scenarios/pyromancer-neltharions-resolve.json` (#3711) keeps its assertions; its contract now cites the text and
  the live reading instead of "the ward is not consumed".

## Consequences

- One stopped fear uses up the ward of the whole cast, as on live.
- A holder immune to fear through another source as well still loses the ward on a refused fear (same as a proc
  entry with HitMask 256 would). A spell with the fear mechanic at spell level is refused whole, damage included. A
  spell whose fear mechanic sits only on one effect, beside effects the holder is not immune to, is not an `IMMUNE`
  miss (`Unit::IsImmunedToSpell`) and leaves the ward; live logs do not show that case (M-2f-2 observation).
- No engine file, no SQL and no other class.

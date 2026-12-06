# 1548. A stat slope can read the done factor on the spell path

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

`hit_ratio` `stat_slope` with `done_factor` (ADR 1504, 1512) scales the stated coefficient by a done-factor probe of
1000: `melee_spell_damage_done_scripted` (`Unit::MeleeDamageBonusDone` and the scripted taken modifiers) for a melee or
ranged spell, `spell_damage_done` (`Unit::SpellDamageBonusDone`) for a magic one. Two Guardian claims showed both probes
wrong for a spell whose damage comes from `SPELL_EFFECT_SCHOOL_DAMAGE`, which `EffectSchoolDMG` sends through
`SpellDamageBonusDone`:

- Shield of Denial 707704 (DmgClass 2, Physical) under Tower Formation 800317 (aura 79, -10% all schools): the melee
  probe skips aura 79 for a Physical school mask ("already factored in base melee damage"), so it read 1000 while the
  hit took 0.9. The verdict measured 0.297 against the tooltip's and `spell_bonus_data`'s 0.33.
- Harrowing Melody 572821 (DmgClass 1, Magic, `spell_bonus_data` ap 0.42): the magic probe at base 1000 adds the
  spell's own attack-power term, so it read 1591 and 2431 in the two arms (1000 + 0.42 x 1408 and 3408) and the
  verdict was `unmeasured`.

## Options

- Keep the default probes and correct the coefficient by hand: hides a done modifier the hit really takes.
- A C++ probe that returns the done factor alone: harness code for a value the existing metric can already give.
- Two `spell_damage_done` reads of the damage effect, at base 1000 and 2000, and their difference over 1000. Chosen.

## Decision

- `stat_slope` accepts `done_effect` (0 to 2, with `done_factor: true` only): the index of the observed spell's
  `SPELL_EFFECT_SCHOOL_DAMAGE` effect. Before every observed cast it reads `spell_damage_done` of that effect at its
  target at base 1000 (`done_probe`) and base 2000 (`done_probe_doubled`); the factor is their difference over 1000.
  `SpellDamageBonusDone` is `(base + flat terms) x percent mods`, so the difference cancels the attack and spell power
  terms and flat modifiers and keeps aura 79, `SPELLMOD_DAMAGE` percent and the CoA victim modifiers.
- Each probe holds one value per arm; the two arms' differences may differ by one point (the result is truncated to a
  whole number), and their mean is used. More is `unmeasured`. The entry is refused when the effect is not
  `SPELL_EFFECT_SCHOOL_DAMAGE`.
- Opt-in: without the key the reads, contract and model are unchanged.

## Consequences

- Every finished class regenerates byte-identical (14, 17, 19, 20, 21, 23, 25, 26, 27, 29, 30, 31, 13, 15).
- Guardian `ap_slope`, counted pairs: Shield of Denial 707704 (Effect[1]) factor 0.9 (2217 - 1317), +542 per hit
  against 0.33 x 2000 x 0.9 x 0.912409 = 541.97, ok x2; Harrowing Melody 572821 (Effect[1]) factor 1 (2591 - 1591 and
  3431 - 2431), +840.5 and +835.4 against 840, ok x2; Spear Throw 572145 and Hammer of the Law 707713 switched to
  Effect[0], still ok x2. Mutants expecting 0.30 and 0.38 alert in both runs.
- Observation: the default probes are wrong for a `SPELL_EFFECT_SCHOOL_DAMAGE` spell under a Physical aura 79, or with
  an attack-power row on the magic route. The finished classes' passing entries hold neither, so they are not rerun.
- Test: `test_hit_ratio_stat_slope.py` (spell path scenario and judge tests).

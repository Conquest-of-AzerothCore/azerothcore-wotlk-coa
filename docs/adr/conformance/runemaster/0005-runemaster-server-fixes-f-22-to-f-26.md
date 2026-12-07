# 0005. Runemaster server fixes F-22 to F-26 and rulings Q-rm-13, Q-rm-14

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: M-16 (F-22 to F-24, cards Q-rm-13 and Q-rm-14), M-17 (claims 283, 124 and 216), M-18-1 to M-18-4,
  M-18-5 (this record)
- Owner answers: Q-rm-14 A (2026-12-07, owner page), Q-rm-13 A (2026-12-07, confirmed in chat)

## Context

[ADR 0004](0004-runemaster-server-fixes-f-1-to-f-21.md) records fixes F-1 to F-21 and stays as written. The last
rounds of the Runemaster (class 32) pass sent five more claims to lane F, the owner answered two more cards, and the
merge of `origin/main` 8c9f01a522 left eleven class scenarios failing. The lane F reports are plan files
(`.agents/plans/runemaster-conformance/c1/lane-f/report.md`, gitignored); the commit named in each row is on this branch
and carries the same facts in its message. "Claim" is the number in the Runemaster ledger
(`classes/runemaster_clauses.json`).

## Options

- Rewrite ADR 0004 to cover F-22 to F-26. Rejected: an accepted ADR is not rewritten.
- One grouped ADR for the remaining fixes and the two rulings, as ADR 0004 does. Chosen (M-18-5).

## Decision

### Owner rulings

| Card | Claim | Question | Answer | Effect |
|---|---|---|---|---|
| Q-rm-13 | 407 | Unleashed Power `807504` "Increases the spell power scaling of your Unleashed Glyphs by $s1%" ($s1 = 10): relative (0.35 x 1.10) or flat as the DBC (`SPELLMOD_BONUS_MULTIPLIER` +10, 0.35 + 0.10)? | A, flat as the DBC | No server change: the server already reads 0.45. Entry `807504 sp_hit_direct` expects (246 + 0.45 x 20000) / (246 + 0.35 x 20000) = 1.276. |
| Q-rm-14 | 171 | Forbidden Engraving `705543` "Increases the effectiveness of your Weapon Engravings by $s1%" ($s1 = 20): whole engraving damage or base points only? | A, whole damage (rule G-14) | Server change F-25. |

### Code fixes (C++)

| Fix | Claim | Cause | Change | Regression | Commit |
|---|---|---|---|---|---|
| F-23 | 402, 403, 404 | Expansive Engraver `807496` had no Ice, Fire or Air term (its Earth leg is F-11, ADR 0004). | `runemaster_expansive_engraver_ice` (`AllSpellScript`, `AscensionRunemasterTalentMechanics.cpp`) adds Effect[2] critical chance to Ice Engraving `653217` and Icebound Momentum `712491` against the caster's Firebranded target (the Icebound Momentum half took effect with [ADR 0006](0006-runemaster-review-follow-up-i-1-to-i-3.md), I-1; the proc check below was deferred there, I-3); the Fire Engraving proc check (`aura_ascension_runemaster_fire_engraving`, `AscensionRunemasterSecondary.cpp`) adds Effect[0] to the roll while the caster holds Air Engraving `653223`; the Air replica (`AscensionRunemasterTalentProcs.cpp`) deals max(own, Effect[1]) percent against a target holding the caster's Icebound Momentum `712490`. | `runemaster-expansive-engraver-fire-chance`; entries `807496 ice_firebrand_crit` (crit_rate, 130 parts), `653211 proc_rate with 807496` (0.5995 and 0.5959 against 0.60), `807496 air_replica` | `77f4da8dec` |
| F-24 | 393 | Granite Shield `520822` absorbed its base value only. | `runemaster_granite_shield_scaling` (`UnitScript`, `AscensionRunemasterRunicTalents.cpp`) adds attack power x 0.10 and spell power x 0.30 to the absorb. | entry `520822 shield_amount` (taken hits: control 0, shield 1283, SP 1301, AP 1313) | `77f4da8dec` |
| F-25 | 171 | Q-rm-14 A: the native Effect[0] of `705543` (`SPELLMOD_ALL_EFFECTS` +20) raised the base points only, so at 20000 spell power the gain was 0.12%. | `ScaleForbiddenEngravingPowerTerms` (`AscensionRunemasterTalents.cpp`, load time) fills the empty Effect[1] and Effect[2] with `ADD_PCT_MODIFIER` `SPELLMOD_SP_COEFFICIENT` and `SPELLMOD_AP_COEFFICIENT`, points copied from Effect[0], mask word 0 `0x20000` (every Weapon Engraving spell). Effect[0] is unchanged, so nothing applies twice. The periodic attack power term of Firebrand `653210` needs a fourth modifier: [ADR 0006](0006-runemaster-review-follow-up-i-1-to-i-3.md), I-2. | `runemaster-audit-2722-forbidden-engraving`; entries `705543 payload_hit` (1.2009) and `payload_hit_ap` (1.2035), expected 1.20 | `9eaf84bc36` |
| F-26 | 293 | The Ley Power strike `803282` is a share of the damage dealt ("$803258s1% of the damage as Arcane damage"), but PvE Power (#9208, #9346) scaled it a second time with the attacker's equipped power: floor(floor(hit x share) x 1.048) with a 96 PvE Power weapon. | `AscensionInheritsPowerScaling = true` on `803282` (`AscensionRunemasterTalentProcs.cpp`), the flag Stormbringer `802750`, Witch Hunter `520793`/`574337` and Chronomancer Protection already use. | `runemaster-ley-power-3194` (Arcanite Reaper `12784`, band 0.29 to 0.3001); entries `801096 arcane_bonus_one`, `arcane_bonus_two` (weapons without power, expectations unchanged) | `b59f28ae8a` |

### Investigated, no server change

- F-22 (claim 15, Bursting Pulses `300584`): already works. The lot E reads held the engraving without the talent, or
  the talent without the engraving. Native chain: `300584` lowers Effect[1] of the per-weapon passive `653221`
  (`SPELLMOD_COOLDOWN` on Primordial Pulse), and passives from two engraved weapons stack: 20000, 16000 and 12000 ms.
  Entry `300584 pulse_cd` (cost_gate) and scenario `runemaster-bursting-pulses-engraved-weapons` (commit `77f4da8dec`).
- 407 (Q-rm-13 A): the server already applies the flat +10. Lot R's ratio 1.636 counted the periodic ticks of `520097`
  with the direct hit; entry `807504 sp_hit_direct` reads the direct hit only (`clear_observed`), 1.276 in two runs.
- Incorrect tests (M-17): 283 (Protective Warding `800756`: the strike was triggered, which the `spell_proc` row does
  not accept, and struck before the Rune of Guarding cast; now Light of the Naaru `41394` cast untriggered, ADR 1536),
  124 (Inscription: Leyline `561263`: the Healing Touch rank 11 `25297` coefficient 1.61 of `spell_bonus_data` was not
  read; +15.3% measured against 15.38%), 216 (Fire Carving `706520`: the 6 s aura lapsed inside a four-minute arm; now
  cast for real before every swing interval, +5.23% and +5.28% against 5.26%).
- M-18-1: nine Palm and engraving scenarios and `runemaster-ley-power-3194` predate main's linear monster resistance
  (#8873, #8888); every failing ratio was the expected ratio x 0.9, 0.8 or 0.7, or a full resist of a binary debuff.
  The scenarios now hold spell penetration `823764` (commit `bffabeda65`). Incorrect (stale) tests.
- M-18-3: `runemaster-specialization-switch-keeps-warp-button-6945` (named `...-clears-warp-button-6945` until
  ADR 0006's round) expected a specialization switch to end a thrown
  Warpdagger; since #14831 (keepSpells) a paid class-tree spell the uploaded build keeps is not unlearned. The scenario
  now checks the Warpdagger half under the new rule (commit `b44c4d559a`). The #6945 half with Echo Rune `500270` could
  not be set up (the harness specialization switch and talent rank steps were refused, cause not traced), so
  `AscensionRemovedSpellActionBars::Reconcile` is no longer under test in this scenario.
- M-18-4: Forbidden Engraving's native Effect[0] also reaches Unleashed Arcane Glyph `520098` and Glyphic Ruin
  Snapshot Arcane `520889` through its DBC class mask (word 1 bit `0x10`). The server follows the DBC; the text gap
  ("Weapon Engravings") is listed in the PR.

### Shared tool limits recorded

- ADR 1613 (`strike.crit`): the assert that every landed strike is critical did not hold live.
- ADR 1611 (`control_wait`): it cannot cancel the caster's own mana regeneration when only the after phase casts.
- ADR 1631 (swing target armor): a harness `set_aura` does not renew the duration of an aura that is still held.

## Consequences

- C++ touches only Runemaster files: `AscensionRunemasterRunicTalents.cpp`, `AscensionRunemasterSecondary.cpp`,
  `AscensionRunemasterTalentMechanics.cpp`, `AscensionRunemasterTalentProcs.cpp`, `AscensionRunemasterTalents.cpp`.
  F-23 and F-24 hooks run for every caster's spells and return at once unless the spell id matches. No SQL.
- Ledger claims 171, 393, 402, 403, 404 and 407 depend on these changes or rulings; a build without them reads the old
  values.
- Open follow-ups, not fixed here: other Runemaster damage copies (Brand, Burned Etching, the Palm Sigil helpers
  `807012` and `807825`, ...) are not measured under a weapon with PvE Power (M-18-2: an owner question for all
  classes); the Forbidden Engraving text gap (M-18-4); since #14831 a thrown Warpdagger survives a specialization
  switch (M-18-3); the #6945 Reconcile half has no scenario.

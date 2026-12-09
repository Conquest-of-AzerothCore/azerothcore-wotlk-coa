# 0044. Paradox Cannon carries Conduction Burst's Shatter Echo bonus

- Status: accepted
- Date: 2026-12-09
- Owner ruling: card Q-ch-15 = A, follow the text (decisions C-165); mentor M-3-4, M-4-4 (F31)
- Claim: rows 284 and 333, behaviour entries `804452 cb_paradox` and `806216 wm_rate_paradox_cb` (regressions)

## Context

Conduction Burst `804452`: "Your Shatter Echo now deals $s1% additional damage while a Continuum spell is active."
Wand Mastery `806216`: "While Paradox Cannon is active, the chance to trigger this effect is increased by
$806203s2%." Server `Spell.dbc` (sha256 `4e4ed9ba...`):

- `804452` effect 0: aura 107 misc 12 (`SPELLMOD_EFFECT2`), +20 on `[0, 0, 0x8]`, the Continuum bit.
- Singularity Core `804438`, Flux Emitter `804435` and Aether Compression `804436` carry at effect 1 aura 108
  `SPELLMOD_DAMAGE` 0 on `[0, 0, 0x10]` (Shatter Echo): Conduction Burst raises it to +20.
- Paradox Cannon `806203` (`[0, 0, 0x88]`) carries at effect 1 its Wand Mastery chance (aura 107 misc 18
  `SPELLMOD_CHANCE_OF_SUCCESS`, 9 + 1 = +10, `[0, 0x800000, 0]`) and has no effect 2. Conduction Burst raised that
  chance to +30: lot V1c read Wand Mastery at 0.5498 / 0.5448 with Paradox Cannon and the talent (text 0.35); lot P1
  read Shatter Echo +0.15 % with Paradox Cannon.
- Mask bit `0x8` is shared by the four Continuum spells (and Decelerate `572636`), and Aether Compression has no
  other bit, so no mask on `804452` can leave Paradox Cannon out. Echo Fragment's duration modifier (`804455` effect 1,
  `SPELLMOD_DURATION` on `0x8`) and Sporadic Incantations (`570061` effect 1, `SPELLMOD_EFFECT1`) reach effects
  through the spell's bits or effect 0, not effect 1 or 2. `AscensionClassMechanics19To25.cpp` checks effect 0 of
  `806203` only. No live event of `804452`.

## Decision

- `ApplyParadoxCannonShatterEchoContract` (called from `ApplyAscensionChronomancerTalentContracts`) checks effect 1
  (aura 107, `SPELLMOD_CHANCE_OF_SUCCESS`, `[0, 0x800000, 0]`) and an empty effect 2, moves the Wand Mastery chance to
  effect 2 unchanged, and gives effect 1 the shape the other three Continuum spells carry: aura 108 `SPELLMOD_DAMAGE`,
  BasePoints -1, DieSides 1 (0 %), `[0, 0, 0x10]`. An unexpected record is logged and left.

## Consequences

- Prove `k1-a` runs 1 and 2 (lane K1): `cb_paradox` 1.2061 / 1.2021, `cb_core` 1.1977 / 1.1978, `cb_flux`
  1.2013 / 1.1995, `cb_aether` 1.1985 / 1.2014, `cb_none` 1.0023 / 0.9996; `wm_rate_paradox` 0.3450 / 0.3488,
  `wm_rate_paradox_cb` 0.3488 / 0.3470 over 25344 trials each; Paradox Cannon's fragment gain, duration per fragment,
  consumption and Continuum exclusivity entries: all ok.
- The aura of Paradox Cannon now has three effects on the server; the client's copy keeps two.

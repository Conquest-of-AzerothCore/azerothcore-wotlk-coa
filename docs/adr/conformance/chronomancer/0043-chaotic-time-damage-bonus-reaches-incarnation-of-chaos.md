# 0043. Chaotic Time's damage bonus reaches Incarnation of Chaos

- Status: accepted
- Date: 2026-12-09
- Owner ruling: card Q-ch-14 = B, follow the text (decisions C-165); mentor M-3-5, M-4-3 (F40)
- Claim: rows 130 and 131, behaviour entries `583245 ct_melt`, `ct_melt_off`, `ct_repl` and `ct_repl_off`
  (regression)

## Context

Chaotic Time `583245`: "While Incarnation of Chaos is active, your Melt Reality deals $s1% increased damage and
replicates an additional $s2%" (30, 20). Server `Spell.dbc` (sha256 `4e4ed9ba...`):

- Effect 0: aura 107 misc 3 (`SPELLMOD_EFFECT1`), BasePoints 29 + 1 = +30, class mask `[0, 0, 0x400000]`. Word 2
  `0x400000` is the replication passive `504727` (effect 0 aura 354, 19 + 1 = 20 %, copy `807570`), which holds the
  bonus permanently.
- Effect 1: aura 107 misc 12 (`SPELLMOD_EFFECT2`), +20 on `[0, 0, 0x2000]` = Incarnation of Chaos `570067`, whose
  effect 1 adds to `504727`'s effect 0 while it is active.
- `570067` effect 0: aura 108 misc 22 (`SPELLMOD_DOT`), BasePoints -1 + 1 = 0, on `[0, 0x200, 0]` = Melt Reality
  `572835`. Nothing raises it: the talent's effect 0 carries the passive's mask where Incarnation's mask gives the
  text.
- A scan of every family 28 record: word 2 `0x2000` is carried by `570067` only; the other effects reaching it are
  Chaotic Time's effect 1 and Chaos Fusion `807578` effect 1 (duration).
- Lot P1 (fn-p1-2, x2): Melt Reality tick 895 with and without the talent during Incarnation, copy 626 / 895 = 0.70.
  Live log 168 (2026-08-15, one caster): copy 0.50 without the Incarnation aura, 0.70 with it, the shipped data.

The owner chose the text over the live behaviour (Q-ch-14 B).

## Decision

- `ApplyChaoticTimeMaskContract` (called from `ApplyAscensionChronomancerTalentContracts`) checks effect 0 (aura 107,
  misc `SPELLMOD_EFFECT1`, mask `[0, 0, 0x400000]`) and moves its mask to Incarnation of Chaos `[0, 0, 0x2000]`. The
  +30 then raises `570067`'s 0 % periodic damage modifier on Melt Reality. An unexpected record is logged and left.
- Effect 1 is unchanged: +20 replication while Incarnation of Chaos is active.

## Consequences

- Prove `k1-a` runs 1 and 2 (lane K1): `ct_melt` 1159.73 / 895 = 1.2958 (both runs), `ct_melt_off` 1.00,
  `ct_repl` 465 / 1164 = 0.40, new `ct_repl_off` 155 / 779 = 0.20 (the shipped data read 0.50): all ok.
- Replication is 20 % outside Incarnation of Chaos and 40 % during it, Melt Reality +30 % during it: stronger on a
  single target, weaker in an area than live was.

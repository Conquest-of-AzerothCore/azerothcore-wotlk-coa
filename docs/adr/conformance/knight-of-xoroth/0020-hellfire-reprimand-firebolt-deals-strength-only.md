# 0020. Hellfire Reprimand Firebolt deals Strength only (owner Q-kx-13 a)

- Status: accepted (owner ruling Q-kx-13 a, 2026-12-03; mentor M-12-A10)
- Date: 2026-12-03

## Context

Claim 185: Hellfire Reprimand `706565`, "Your Hellfire Imps now have a $h% chance on hit to launch a firebolt dealing
${$800444m1*$800444ppl1+$STR*.4} Fire damage". In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Firebolt
`800444` Effect[0] is SCHOOL_DAMAGE with BasePoints 57 + 1 = 58 and no per-level growth, so the tooltip multiplies 58 by
ppl1 = 0 and shows 0.4 x Strength. The class coefficient row (`AscensionXorothData.h`) adds 0.4 x the owner's Strength
in `ModifySpellEffectBaseValue`, so the server dealt 58 + 0.4 x Strength: the value scenario read 109 against the
tooltip's 51.2 at the reference Strength 128, and a plain imp Firebolt hit was 109.

## Options

- Keep 58 + 0.4 x Strength (the DBC base plus the coefficient).
- Follow the tooltip: 0.4 x Strength only.

## Decision

The owner chose the tooltip (Q-kx-13 a). `ModifySpellEffectBaseValue` sets the value of 800444 effect 0 to 0 before the
coefficient term, so the Firebolt deals 0.4 x the owner's Strength before the usual damage modifiers.

## Consequences

- `706565 effect_value 800444e0 #1` reads 51 against 51.2 (Strength 128).
- Regression `706565 behaviour_hit_ratio firebolt_strength`: real imp Firebolt hits at Strength 128 and at Strength 256
  (QA Test +100 Strength 339000 set to +128) read 51 and 102, ratio 2.0; the former formula gives 1.47.

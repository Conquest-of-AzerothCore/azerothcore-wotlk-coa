# 0036. Timewalking's cooldown cut names Waves of Time only

- Status: accepted
- Date: 2026-12-08
- Mentor ruling: M-3-8 (F37 on the alert of the lot K1 control), lot K1 fix note fn-k1-1
- Claim: row 108, behaviour entries `572527 tw_wand_rank1` (regression) and `572527 tw_gate`

## Context

Timewalking `572527`: "Reduces the cooldown of Waves of Time by $/1000;s1 sec." Effect 0 aura 107 misc 11
(`SPELLMOD_COOLDOWN`), BasePoints -4001 + 1 = -4000 ms, class mask `[0x1000, 0x8, 0]` (server `Spell.dbc`, sha256
`4e4ed9ba...`). Waves of Time `801277` carries `[0, 0x8, 0]`. A scan of every family 28 record finds word 0 `0x1000`
only on Wand of Time rank 1 `520175` (`[0x1001000, 0x100000, 0]`), and no other family 28 effect mask reaching word 0
`0x1000` than Timewalking's. Lot K1 read `520175`'s cooldown 2994 ms without the talent and 0 with it (x2).

A character holds rank 1 until level 13 (rank 2 `520702` at 14, `AscensionSpellProgressionData.h`), and
`CharacterAdvancement.dbc` row 9547 (Timewalking) has RequiredLevel 0, no required entry and an ability cost of 1;
the class tree has 1 point at level 10: a level 10 to 13 character can hold rank 1 with the talent.

## Decision

- `ApplyTimewalkingMaskContract` (called from `ApplyAscensionChronomancerTalentContracts`) checks the record (aura
  107, misc 11, mask `[0x1000, 0x8, 0]`) and narrows effect 0's mask to `[0, 0x8, 0]`. An unexpected record is
  logged and left.

## Consequences

- Prove `lf-a` runs 1 and 2: `tw_wand_rank1` 2994 / 2994 ms (was 2994 / 0), ok; `tw_gate` (Waves of Time cut by
  4000 ms: refused at 16500 ms without the talent, through with it, refused at 15500 ms with it), ok.
- The client still applies its own copy of the mask to the cooldown it displays for rank 1; the server's cooldown
  is the one enforced.

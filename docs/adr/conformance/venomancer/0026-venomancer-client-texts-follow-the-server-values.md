# 0026. Venomancer client texts follow the server values

- Status: accepted (owner rulings O-10, O-14 and O-15 of 2026-12-01, cards Q-v-4, Q-v-8 and Q-v-9)
- Date: 2026-12-01

## Context

Four texts printed a value that differs from what the server applies. The owner kept the server in each case and asked
for the client text to follow it now:

- Venoxis Rage 805431 (the Fungarian's buff): "attack speed increased by $s2%" prints 50 (BasePoints 49 + 1). The talent
  text says 30% and `AscensionVenomancerContracts.cpp` sets Effect[1] of 805431 to 30 (O-10).
- Green Salve rank 9 502981: the seek heal prints `$803529m1+$803529ppl1`, the 13 of the spell 803529 (BasePoints 12 + 1,
  no per-level points). Ranks 1 to 8 print `$m2` (their own Effect[1]), and the server casts 803529 with the rank's
  Effect[1] value (188 at rank 9, measured 188 at 0 healing power and 5079 at +20000) (O-14).
- Widowmaker ranks 8 573341 and 9 573342 print the literal 35 in `(35+$sps*0.45)*mult`. Ranks 1 to 7 print their own
  EffectBasePoints[0] (44, 76, 111, 159, 193, 249, 311). The server applies 605 + per-level points + die at rank 9 (O-14).
- Mushroom 504543 prints `$SP*.35`; the server applies .25 (default coefficient, `AscensionVenomancer.h`) and Decay
  800910 already prints .25. Sporelord 804989, From Life Comes Death 504855 and Mycelial Ring 681056 pull this text with
  `@s:504543:0@` (O-15).

## Options

- Follow the texts: move the server to the printed values (13, 35, 50% and .35). Rejected by the owner: Green Salve rank 9
  would heal less than rank 1, Widowmaker rank 9 less than rank 1, and Venoxis Rage would disagree with its talent.
- Keep the texts. Rejected by the owner (O-14 and O-15: fix the texts now; O-10: restate the buff text).
- Stream corrected texts through `coa_client_spell_description` (chosen). No game change.

## Decision

`rev_20261201_40_venomancer_client_texts.sql` streams five rows, each the Spell.dbc string with only the ruled value
changed:

| Spell | Field | Old | New |
|---|---|---|---|
| 805431 Venoxis Rage | Description and ToolTip | `$s2%` and `${$w2}%` (50) | `30%` |
| 502981 Green Salve rank 9 | Description | `${$803529m1+$803529ppl1+$BH*0.244572}` | `${$m2+$BH*0.244572}` |
| 573341 Widowmaker rank 8 | Description | `(35+$sps*0.45)` x 5 | `(379+$sps*0.45)` |
| 573342 Widowmaker rank 9 | Description | `(35+$sps*0.45)` x 5 | `(605+$sps*0.45)` |
| 504543 Mushroom | Description | `$SP*.35` | `$SP*.25` |

The Widowmaker figures are the ranks' own EffectBasePoints[0], as for ranks 1 to 7, so the text still omits the
per-level points and the die: the server value stays above the printed one (the Q-v-1 pattern, ruling O-7).

## Consequences

- The class file and ledger read the streamed words: the quotes and expected values of Green Salve `seek_base` and
  `seek_bh` (188, 5079), Widowmaker `marks_1` to `marks_5` (605 x the Mark multiplier, 5% window) and Sporelord
  `dmg_sp20000` (.25: 3 x 5000) follow the new text; the ledger rows of 502981 and 573342 carry `text_source` with the
  `dbc_clause` of the changed clauses.
- Not rendered in the game client: the lab client was not driven for this change. The streamed rows replace the client
  Spell.dbc strings (`AscensionCompat.cpp`), and the `@s:504543:0@` pulls are expected to read the replaced row; both
  need a render check.
- Not touched, observations only: the other Mushroom texts printing .35 that no Venomancer code path casts (504546 and
  the six "Mycelial Ring Mushroom Explosion" spells 293550 to 293555), and Widow's Kiss 807600 and Pinch 704235 (ruling
  O-7: texts later).
- The Widowmaker marks entries are not re-measured: older reads (786 to 822 at 1 Mark up to 2187 to 2303 at 5)
  reach above the 5% window of the new text (the server adds about 6% of per-level points and die to the printed 605);
  the difference is the ruled one (O-14, server value stands).

# 0048. Chronomancer client texts follow what the server does

- Status: accepted
- Date: 2026-12-09
- Owner ruling: cards Q-ch-19 = A (17 texts), Q-ch-13 = B, Q-ch-18 = A and Q-ch-23 = C (value 0.19), answered
  2026-12-09 (decisions C-165); mentor records M-4-14, M-5-6, M-5-7, M-8
- Engine impact: none. One `pending_db_world` file of `coa_client_spell_description` rows; no gameplay change.

## Context

Each text below states a value or a name the server does not deliver, while the server value is settled by an owner
answer, by the live logs or by the server data. Spell.dbc is the server set (`/srv/coa/server-data/dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`). The lab client read the same Spell.dbc records as
the server for the spells it rendered (lane LR, decisions C-145).

## Decision

`rev_20261209_05_chronomancer_client_spell_descriptions.sql` streams each text as the Spell.dbc string with only the
words below changed (`ToolTip` NULL keeps the client's own):

- T1 Decomposition 802597 (ADR 0021): "$s1 ... in each of 10 instances over $d (more with haste)", description and aura.
- T2 Flux Emitter 804435, Singularity Core 804438: "for 5 sec plus ..." (DurationIndex 28).
- T3 Aeon of Protection 806292: the shield adds the level term of Protection 560374, `${$560374ppl1}` (59 at 60),
  description and aura.
- T4 Aeon of Renewal 806290 (ADR 0017): "an additional $s1% of the amount healed every sec for $560355d", description
  and aura.
- T5 Null Orbs 572723 (ADR 0022): critical damage grows by a percentage equal to the spell critical chance, up to 100%.
- T6 Infinite Shield 520457 carries the class factor `*((100+$887010ppl3)/100)` like the other heal texts; the two
  texts of 520458 say 0.25 (they said 0.28 and 0.34).
- T7 Rapid Acceleration 570149 (ADR 0034): 12% (15% x the class factor), written as a number.
- T9 Gravity Bomb 801281: the Dark Star sentence ($s2 is 0) is removed; its class entry `darkstar_ratio` and its
  ledger row go with it.
- T10 Frayed 510237: the silence lasts `$d` (4 sec).
- T11 Infinite Keeper 806312: `${$806313m1+$806313ppl1+$SP*0.12}`.
- T12 Arc Collision 524853 aura: Arcane Damage. T13 Crystal Cannon 560134 aura: 2 wand attacks.
- T14 Hasten 801304, The Bieko Effect 707312: Dimensional Divergence, Temporal Anomaly, and Temporal Focus (the wording
  of talent 706099); the two color codes of 707312 that read `|cfffffff` followed by the name get eight digits.
- T15 Mass Babify 520855: "Transform", not "Instantly transform" (1 sec cast).
- T16 Slipstream 707565-707567: within 20 yds. T18 Rippling Oblivion 560386: `$560387a` (20 yds) in place of
  `$560388a` (40).
- Q-ch-13 B Wonders of Time 560541: "all direct healing done".
- Q-ch-18 A Discovery 704197: the bonus hit adds `$806201ppl1` and names the weapon damage it carries.
- Q-ch-23 C Timerend 801291, 501831-501835, 572578 (ADR 0041): `${($d*1000/$t1)*($m1+0+$SP*0.19)}`.

T8 (Erode Armaments 520386) is withdrawn: the lab client renders 208 for its formula (lane LR, C-145).

T17 (Shimmering Shard 806302, "4 % damage and 2 % healing") is withdrawn: the raw Spell.dbc Effect[1] of 806303 holds
+2 %, but the class contract copies Effect[0]'s points onto it (`AscensionChronomancerTalents.cpp:813-815`, Effect[1].BasePoints =
Effect[0].BasePoints), so the server delivers 4 % healing: the value scenario reads 806303 Effect[1] = 4 and
`806302 shimmer_heal` reads 1.04 (ok x2, tooltip first, then effective data). The text "increased damage and healing" is
right and stays.

The class file quotes follow the new words; the Discovery effect override and the `value_overrides` of `disc_base`
go, because the description now states the per-level points the override added.

## Consequences

- The ledger rows of these texts carry `text_source` with basis `owner_ruling`; a changed clause whose words moved is
  judged on the new words (`dbc_clause` keeps the client DBC's).
- Lower ranks keep their Spell.dbc text: Decomposition 800856, 801028-801033 and Gravity Bomb 501820-501824 are not
  in the approved list.
- Reversible by deleting the file; the class file and the ledger follow.

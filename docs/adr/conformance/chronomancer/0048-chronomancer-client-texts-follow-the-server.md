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
  texts of 520458 say 0.25 (they said 0.28 and 0.34) and carry the same factor (amended by lane D3F, see below).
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
- Q-ch-18 A Discovery 704197: `${$806201m1+$spa*0.212+$SPI*0.25+$RAP*0.1}` and the weapon damage the hit carries
  (amended by lane FX, see below).
- Q-ch-23 C Timerend 801291, 501831-501835, 572578 (ADR 0041): `${($d*1000/$t1)*($m1+0+$SP*0.19)}`.

T8 (Erode Armaments 520386) is withdrawn: the lab client renders 208 for its formula (lane LR, C-145).

T17 (Shimmering Shard 806302, "4 % damage and 2 % healing") is withdrawn: the raw Spell.dbc Effect[1] of 806303 holds
+2 %, but the class contract copies Effect[0]'s points onto it (`AscensionChronomancerTalents.cpp:813-815`), so the
server delivers 4 % healing: the value scenario reads 806303 Effect[1] = 4 and `806302 shimmer_heal` reads 1.04 (ok x2,
tooltip first, then effective data). The text "increased damage and healing" is right and stays.

The class file quotes follow the new words.

### Amendment: Discovery 704197 (lane FX, 2026-12-09)

The first version of the Discovery text added `$806201ppl1` to `$806201m1`. The lab client rendered it as 162 at
level 60 (Spirit 135, ranged attack power 25, no spell power), and Divine Spirit (Spirit 135 to 218) left the number
unchanged (lane RL). The client decompilation explains both:

- `$806201m1` already carries the level points. 806201 asks for a wand (EquippedItemClass 2, subclass mask
  0x80000), so `CGPlayer_C::SpellUsesWeaponSkill` finds the equipped wand and `Spell_C_GetSpellLevel` takes the Wands
  skill rank (300 / 5 = level 60); `Spell_C_GetMinMaxPoints` then gives 0 + 1 + 1.25 x 50 = 63.5, floored to 63 for
  a weapon-damage effect. `$806201ppl1` adds the 62.5 again (the client reads `ppl` as the per-level points times the
  levels above BaseLevel, as Infinite Shield's `$887010ppl3` = -20 shows).
- Lowercase `$spi` is the base Spirit (stat minus positive and negative buffs), uppercase `$SPI` the effective Spirit
  (`MathState::GetVariableValue`). The server reads the effective Spirit (`Player::GetStat`, through
  `chronomancer_weapon_power_terms`).

So 63 + 62.5 + 135 x 0.25 + 25 x 0.1 = 161.75, shown as 162. The text now reads
`${$806201m1+$spa*0.212+$SPI*0.25+$RAP*0.1}`: 63 + 33.75 + 2.5 = 99.25 at the same stats, the value the server deals
(`500116 effect_value 806201e0 #2` reads 99, the int32 truncation of 99.25). This also corrects the premise of card
Q-ch-18, which took base 1 from the conformance tool: the client shows 63 whenever a wand is equipped, and the Discovery
hit only follows a wand cast. The conformance tool ranks 806201 with the class file weapon (the staff) only and reads
`$806201m1` as 1, so the class file keeps the effect override of 806201 (base points 62) and `disc_base` keeps
`value_overrides`. Evidence: lane FX report, `disc1`, `disc2` and the `fx-disc` pair, ok in both runs.
Client check (lab client on a slot running this change, level 60, effective Spirit 135, RAP 25, no spell power): the
tooltip reads 99; with Divine Spirit (effective Spirit 218) it reads 120 (63 + 54.5 + 2.5). The old text read 162
with and without Divine Spirit (lane RL).

### Amendment: Discovery buff tooltip and Infinite Shield heal (lane D3F, 2026-12-09)

- Discovery 704197 is the buff the player carries (`AscensionChronomancerTalents.cpp` casts it on the player), so its
  buff icon shows the ToolTip column, not the Description. The ToolTip was left NULL, which keeps the Spell.dbc
  string `${$806201m1+$806201ppl1+$spa*0.212+$spi*0.25+$RAP*0.1}`: the formula the amendment above replaced in the
  Description. Moreover, `GameTooltip:SetUnitBuff` multiplies `$806201m1` (63 at level 60) by the buff's live stack
  count (`63 x 3 = 189`, rendering `225` at Spirit 135 and `246` under Divine Spirit `48073` at 3 stacks), whereas `$ppl1`
  is never stack-scaled. With `EffectBasePoints[0] = 0`, `EffectDieSides[0] = 1`, `EffectRealPointsPerLevel[0] = 1.25`
  and `BaseLevel = SpellLevel = 10` (`MaxLevel = 0`) on `806201`, `1+$floor($806201ppl1)` matches
  `SpellEffectInfo::CalcValue` (`1 + int32((level - 10) * 1.25)` = 63 at level 60) at every stack count `1..4`
  (same `$floor` pattern as Pyromancer `704275`). The ToolTip now uses
  `${1+$floor($806201ppl1)+$spa*0.212+$SPI*0.25+$RAP*0.1}`, so the buff reads the server value at 1 and 3 stacks
  (card Q-ch-18 names the buff tooltip).
- Infinite Shield 520458 is the heal the shield casts. Its two texts said 0.25 but left out the class factor, so they
  showed 190 at level 60 with no spell power while the server heals 152 ((190 + 0.25 x SP) x 0.8, card Q-ch-19 T6).
  Both texts now end with `*((100+$887010ppl3)/100)`, like the Description of 520457.
- The ToolTip of 520457 (the ally's buff, originally `${($520458m1+$BH*0.25)/20} of your maximum health`) was aligned on
  owner go of 2026-12-09 to match the 520458 server formula (`You will heal for ${($520458m1+$520458ppl1+$SP*.25)*((100+$887010ppl3)/100)} health when you take damage.`); this final `ToolTip` line edit was SQL-checked only and not re-deployed to a client lab slot.
- Lab check (slot 3, C-145 identity hold `diff=0` and all checked `Spell.dbc` records equal, level 60 Human
  Chronomancer with aura `887010` and wand): `Discovery 704197` Description renders `99` and its buff `ToolTip` renders
  `99` at 1 stack and `99` at 3 stacks at base stats (`SPIeff=135, RAP=25, spa=0`), rising to `120` at 3 stacks under
  Divine Spirit `48073` (`SPIeff=218`); `Infinite Shield 520458` renders `152`; prior to the 2026-12-09 alignment, `520457` buff `ToolTip` rendered `"10 of your maximum health"`.

## Consequences

- The ledger rows of these texts carry `text_source` with basis `owner_ruling`; a changed clause whose words moved is
  judged on the new words (`dbc_clause` keeps the client DBC's).
- Lower ranks keep their Spell.dbc text: Decomposition 800856, 801028-801033 and Gravity Bomb 501820-501824 are not
  in the approved list.
- Reversible by deleting the file; the class file and the ledger follow.

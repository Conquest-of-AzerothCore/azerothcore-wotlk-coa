# Tooltip reading

The rules follow the stock 3.3.5a client parser (wowdecomp `WoW/Source/Ui/QuestTextParser.cpp` and `MathState.cpp`,
evidence rather than authority). Each value is `Displayed(text, value, effect_index, kind, spell_id)`: `text` is the
token as written in the DBC, `value` the number before any player modifier.

| Token | Value | Kind |
|---|---|---|
| `$sN`, `$<id>sN`, `$SN` | `EffectBasePoints + 1`, unsigned, only if `EffectDieSides` is 1 | `percent` before `%`, or `flat` |
| `$mN`, `$MN` (with `<id>`) | `EffectBasePoints + 1`, `EffectBasePoints + EffectDieSides`, unsigned | as `$sN` |
| `$/N;` then `$sN`/`$SN`/`$mN`/`$MN` | divided by N; `$/1000;` followed by `sec` stays in ms | `duration_ms` or as `$sN` |
| `$d`, `$<id>d` | `SpellDuration` `Duration`, capped by `MaxDuration` | `duration_ms` |
| `$tN`, `$TN`, `$<id>tN` | the period of effect N (below), in ms; the client shows seconds | `amplitude_ms` |
| `$h`, `$<id>h` | `ProcChance` | `chance_pct` |
| `$u`, `$i` (with `<id>`) | `StackAmount`, `MaxAffectedTargets` | `count` |
| `$aN` (with `<id>`) | `SpellRadius` radius of effect N | `radius_yards` |
| `$oN`, `$ON` (with `<id>`) | `abs(EffectBasePoints + 1)` of effect N scaled by `duration / period` (`+ period` when `AttributesEx5 & 0x200`; period is `EffectAmplitude[N-1]`, or 5000 ms when that is 0 or unreadable; `QuestTextParser.cpp:830-900`, same case as `$sN`/`$mN`) | as `$sN`, routed through the periodic-total detection below like any other `EFFECT_KINDS` token |
| `${...}` | `+ - * /`, parentheses and the variables below | as `$sN` |
| `$<name>` | a `SpellDescriptionVariables` formula of the spell it is scoped to (below) | as `$sN` |
| `$pplN`, `$<id>pplN` (inside `${...}` only) | `EffectRealPointsPerLevel[N-1] × max(0, caster level − BaseLevel)` | as `$mN` |
| `$xN`, `$<id>xN` (inside `${...}` only, ADR 0726) | `EffectChainTarget[N-1]` | as `$sN`, with no `effect_index` |
| `$cond(a, b, c)`, `$gt(a, b)` (inside `${...}`, ADR 0727) | `b` when `a` is not 0, else `c`; 1 when `a > b`, else 0 | as `$sN` |

Inside `${...}`: `$mN`/`$MN` (signed), `$h $u $i`, `$d` in seconds, `$aN`, `$xN`, `$tN`/`$TN` the period in ms, each with
an optional spell id; `$pplN`/`$<id>pplN` (below); `$AP`, `$RAP`, `$PL`; `$SP` is the lowest spell power of schools
1 to 6, `$sph $spfi $spn $spfr $sps $spa` one school each; `$STR $AGI $STA $INT $SPI` the effective stats 0 to 4, and
`$spi` Spirit like `$SPI` (ADR 1653; other lower-case stat names stay unreadable);
`$POWER1` the caster's maximum mana (ADR 1442, provisional; uppercase only): a value scenario with such a token reads
`max_power` (power 0) into the `max_power 0` label next to its base stats, and other scenarios leave it unreadable;
`$<name>` a variable defined earlier.
Two readers are opt-in per class file (ADR 1443, provisional), so a class that does not list them generates
unchanged. `tooltip_readers` (`[{"token": "BH", "school": <1-6>, "reason": ...}, {"token": "f", "reason": ...}]`):
`BH` resolves `$BH`/`$bh` to the healing power of that school (`Unit::SpellBaseHealingBonusDone`); a value scenario
whose readable tokens use it reads the `healing_power` metric into the `healing_power <school>` label next to its
base stats, and compare takes the caster's bonus healing from that label. Hit and periodic-total scenarios size
their heal from `reference_stats`: only when the class file's `reference_stats` holds that `healing_power <school>`
label (measured by the naked run, which reads it for a listed `BH` reader, [scaffolding](scaffolding.md)) is a
`$BH` heal modelled there, and its scenario reads the label after the learn so compare rebuilds the model from the
run (ADR 1688; Chronomancer `healing_power 2` 0.0). Without it the hit stays `unmodelled` (`effect <n> has no
readable tooltip value`), as on Pyromancer, Starcaller and Tinker. `f` resolves `$fN`/`$<id>fN` (inside
`${...}` only) to `EffectDamageMultiplier[N-1]`, a DBC constant with no `effect_index`. Only the Starcaller lists
them (`BH` with school 6, Arcane, the school its server contract uses).
One unmatched `)` as the last character before the closing `}` is dropped (ADR 0994): Shadow Rage 680275 states
`${$m3+$AP*0.15)}` and the running client renders it as a number. Any other unbalanced parenthesis is unreadable.
`$<name>` resolves against the `SpellDescriptionVariables` formula of the spell most recently named by a `$mN`/
`$MN`/`$sN`/`$SN`/`$aN`/`$tN`/`$TN`/`$<id>...` token earlier in the *same* `${...}` expression, or the described
spell when the expression has not named one yet (`Tooltip.variable`'s `context_spell_id`, cached per spell id in
`Tooltip.variable_cache` so a formula is compiled once even when several tokens reference it). Argent Blade/
Scourgebane 807268's `${$801832m1*$<scalingbp>+$sph*0.25+$AP*0.25}` names 801832 first, so `$<scalingbp>` resolves
801832's own `$scalingbp=${...}` formula (`SpellDescriptionVariableID` 182 on 801832, 0 on every Argent Blade rank
itself) instead of being unreadable for lack of a variable on the described rank.
`effect_index` is the effect of the first `$sN`/`$mN`/`$MN`/`$tN`/`$TN`/`$aN` of the spell itself in the token (for
`$<name>`, in its formula), otherwise `None`. `spell_id` is the spell of the first `$sN`/`$mN`/`$MN`/`$tN`/`$TN`/`$aN`
of the token, the described spell or another one, and `None` for a token without one (`$h`, `$d`, `$u`, `$i`). The
client reads `$D $H $U $I $AN $SN` as their lowercase forms (`$S` as `$s`: `QuestTextParser.cpp:829-834`), and so does
the reader.
In an expression the reader takes `$ap` as `$AP`, as it already takes `$sp`, `$bh`, `$pl` and the lowercase school
powers (Wraithblade 806823 `${$m2+0+$sp*0.625+$ap*0.18}`, ADR 1416, provisional).
The period of effect N is `EffectAmplitude[N-1]`, or 5000 ms when `ProcFlags & 1` (`QuestTextParser.cpp:977-1001`
for the text, `MathState.cpp:594-615` for expressions; the field is `m_effectAuraPeriod`, `SpellRec.h:78`). It is
unreadable in the text form when `AttributesEx5 & 0x2000` and not `AttributesEx3 & 0x20000000`: the client hastes
that shown period by the player's cast speed, which no metric reads; the expression form is never hasted
(`MathState.cpp`). A period of 0 is unreadable (`EffectAmplitude[N] 0 of spell S`). The client also applies the
player's period modifiers (`Spell_C_ModifySpellValue(..., 19)`); the reader gives the value before them. The
standalone `$tN`/`$TN` text form keeps its own effect's `effect_index`/`spell_id` (the periodic-total detection
below only applies to `EFFECT_KINDS` tokens, never to the period token itself); inside an expression it still
resolves through `math_variable` with both `None`, exactly like `$aN` there. Righteous Tempest 807274 reads `$t1` as
1000 ms, measured after a cast against the live `aura_amplitude_ms`; inside Blade of Faith 803880's
`${($d*1000/$T1)*(...)}`, `$T1` is 3000 and carries no `effect_index`/`spell_id`.
A standalone `$aN`/`$<id>aN` radius token keeps its own effect's `effect_index`/`spell_id` the same way, read
no-combat against `spell_effect_radius` (`SpellEffectInfo::CalcRadius`, no cast needed, unlike the period token).
A class file's `disabled_foreign_effects` list (`[{"spell": <id>, "effect": <n>, "reason": "..."}]`) names a
foreign effect that a class script zeroes at `SpellInfo` load time (`info->Effects[N].Effect = 0`), so raw DBC
alone cannot tell it apart from a live one; `foreign_radius` treats a listed pair as
`unmeasurable: effect <n> of spell <id> is disabled by a server correction` instead of generating a step that
would fail against the live server. Templar: Testament of Hope 1397742's `$704409a1` names effect 0 of 704409,
which `AscensionTemplarContracts.cpp:211` disables (effect 1, the one still applying the aura, carries the
identical `EffectRadiusIndex`). An effect that exists but whose amount an aura script's CalcAmount hook sets later is
not listed here: its read is generated and `compare` reports it `not_measured` from the harness hook count
([value scenarios](value-scenarios.md), ADR 0118).
Color codes `|c........` and `|r` are removed, in either case.
A trailing digit on `$h`, `$d`, `$u`, `$i` (`$h1`, `$d1`, `$u1`, `$i1`) is accepted and ignored: in
`QuestTextParser.cpp`'s token switch, `case 'H'/'h'` (`:804-805`), `case 'D'/'d'` (`:743-744`), `case 'U'/'u'`
(`:1012-1013`) and `case 'I'/'i'` (`:814-815`) never read the digit that follows the letter, so it is a harmless
no-op the client silently consumes. Lightkeeper 560835's `$561277i1` reads `MaxAffectedTargets` of 561277 exactly
like `$561277i` would.

`$?s<id>[<true>][<false>]` and `$?S<id>[<true>][<false>]` evaluate the single `s<id>`/`S<id>` atom against
`CasterStats.known_spells` (empty by default, so every existing scenario reads the false branch exactly as before
this was added) and recurse into the chosen branch's text with the same `Tooltip` instance, so a `$` token inside it
still attributes to the described spell like any other in-line token. An empty chosen branch adds nothing. Any
other `$?` shape — a boolean operator (`!`/`&`/`|`/`(`), an `a<id>`/`A<id>` aura-known atom, or a chained conditional
(`...]?s<id2>[...][...]`, the client's own nested-ternary shape) — stays one `unreadable` entry naming the unhandled
operator or the chain, never guessed. The grammar is `QuestTextParser.cpp`'s `SpellParserConditional` (evidence, not
authority). Eternal Blessing 705300's `$?s573452[...$/1000;806106s1 sec.][]` reads 806106's own effect 0 once
573452 is known; Chastise 803157 and Righteous Tempest 805409's conditionals name their own gating spell's own
effect, static regardless of caster state; Libram of Tenacity 801461's `$?s707385[...$s1%...][]` names its *own*
effect 0, which a live `SPELLMOD_EFFECT1` from 707385 changes at runtime — a value this DBC-only reader cannot
predict, so no check is generated for that one token (its row simply stops being `unreadable` once the false
branch, empty, is read instead; see
[ADR 0039](../../../docs/adr/0039-conditional-tooltip-reads-the-chosen-branch.md)).

`@s:<id>:<flags>@` with `flags` 0 or more expands to the tooltip of spell `<id>`, read by a nested reader of that spell
([ADR 0013](../../../docs/adr/0013-conformance-expands-spell-markup.md)). The header line the client draws before it
(icon and spell name) holds no number. The expanded tokens join `values` at the markup's place, with their own
`text`, `effect_index` `None` and `spell_id` the spell they read: the referenced spell for its own tokens and for
`$d $h $u $i $aN` without an id, the named spell otherwise. Zealotry 92108 thus shows `$s2` 80 of 801450. The mark of
a multi-rank talent replacement's first rank reads the rank reached at the caster level instead
(`CasterStats.replacement_ranks`, [ADR 1500](../../../docs/adr/1500-talent-replacement-ranks-are-chains-in-the-conformance-tool.md)):
Warbringer 570727 shows `${$m1+0}` 83 of 802586 at level 60. A class file's `code_rank_chains` adds the same reading
for ranks that only server code groups ([ADR 1653](../../../docs/adr/1653-code-chained-rank-groups-and-lower-case-spirit-in-the-conformance-tool.md)):
Echo of Nozdormu 520937 reads 567590 at level 60. Their
unreadable parts join `unreadable`. A markup stays unreadable, with its reason, when its flags are negative (the
shift-reveal and partial renderings), when the spell is missing from the DBC set, when it closes a cycle, and when
the nesting is deeper than `MAX_EXPANSION_DEPTH` (3) expansions. A referenced tooltip without a token adds nothing:
Sacred Oath 712346 is then a tooltip without value.

Everything else goes to `unreadable` verbatim and is never guessed: a `$?` conditional with an unhandled operator
or a chained conditional (above), other `@...@` markup, other `|` escapes, other tokens (`$x`, `$l`, `$g`...),
expression functions and variables such as `$BH` or `$fN` for a class without the opt-in, durations that scale
with level (`DurationPerLevel` not zero), points that scale with level when the skill rank cannot be read (see below), spread
values (`EffectDieSides` not 1 for `$sN`), missing records, non-positive durations, a `$<name>` whose spell (the
one it is scoped to, above) has no `SpellDescriptionVariables` formula of that name, and a stat or school missing
from `CasterStats`. A tooltip with no `$`/`@` token at all, or a `readout.unreadable` entry that is only a client
`@ext:...:ext@` note, is `generic: ` instead (never a number either way, so never guessed; see "No-combat scenario
of a rank" below).

### Client token reads a class opts into (`token_reads`, ADR 1472)

A class file's `token_reads` list switches on reads of tokens the client prints but the reader leaves unreadable by
default, so finished classes keep their scenarios. `profile.character_of` copies the list into
`CasterStats.token_reads`; an unknown name is an error.

| Name | Token | Value | Kind |
|---|---|---|---|
| `misc_value` | `$qN`, `$<id>qN`, and `$qN` inside `${...}` | `EffectMiscValue[N-1]` (`QuestTextParser.cpp` case `Q`) | `misc_value`, no `effect_index` |
| `first_effect` | `$a`, `$x`, `$q` (with or without an id) without a digit | effect 1, as the client when no digit follows | as the token with `1` |
| `chain_targets` | standalone `$xN`, `$<id>xN` | `EffectChainTarget[N-1]` (ADR 1330 switch) | `count` |
| `proc_charges` | `$n`, `$<id>n`, and `$n` inside `${...}` | `ProcCharges` | `count` |
| `numberless_conditionals` | `$?...[A][B]` whose branches read no value and no unreadable entry | nothing | none |
| `bonus_healing` | `$bh`, `$BH` | `healing_power` read for schools 1 to 6, used when all six are equal | as `$SP` |
| `per_level_max_level` | `$pplN`, `$<id>pplN` | the level stops at the spell's `MaxLevel` when it is above 0 and below the caster level, as the server (ADR 1478) | as `$mN` |
| `known_aura_factors` | `$<id>pplN` of a spell the class file lists in `known_auras` | 0: the known aura's per-level modifier is folded once by the hit model, never by the reader (ADR 1687) | as `$mN` |

A `misc_value` token is never compared with `CalcValue` (a resurrection's `$q1` mana is not its health effect): the
value scenario reports it `unmodelled`, and a behaviour label (`peaceful_resurrect`, `cast_combat` with
`resurrect_amounts`) measures it. `bonus_healing` adds six `healing_power` reads to the class's value scenarios
(`profile.healing_power_steps`); `caster_stats_from` sets `bonus_healing` from them, `structure_stats` sets the 1.0
placeholder, so the generated and compared token lists agree. The client field is
`SpellBaseHealingBonusDone(SPELL_SCHOOL_MASK_ALL)` (`StatSystem.cpp:288`); six equal one-school reads stand for it.
Values stay before player modifiers. Still unreadable: `$oN` of a rolled effect (the client prints a spread), a
hasted `$tN`, `$b`, and `$<name>` without a variable record.

### Level-scaled points

Points with a non-zero `EffectRealPointsPerLevel` read `EffectBasePoints + 1 + EffectRealPointsPerLevel ×
max(0, level − BaseLevel)` (`BaseLevel` subtracted only when positive), as the CoA client binaries compute them
([ADR 0014](../../../docs/adr/0014-level-scaled-tooltip-values-use-the-skill-rank.md), superseding ruling R6 of
ADR 0011). The level is not the character level. `client_spell_level(records, spell_id, caster)` is the skill rank
divided by 5 (integer), and the rank is computed as follows:

- `rank_spell`: a spell with `EquippedItemClass` 2 takes its rank from the weapon-skill spell of the equipped
  weapon (`CasterStats.weapon_subclass`), when the subclass is in its mask and `Targets & 0x10`,
  `AttributesEx2 & 0x8000000` and `Effect[0]` 25 do not exclude it. `weapon_skill_spells(records)` is the client's
  subclass → spell table (Staves: 10 → 227).
- `ability_line`: the `SkillLineAbility` line of that spell for the character's `race` and `class_id`. A row
  counts when `CharBaseInfo` holds the pair, a `SkillRaceClassInfo` row of its line allows it, and the row's
  `RaceMask`/`ClassMask` (inverted by `ExcludeRace`/`ExcludeClass`) allow it. Without a row the rank is 0. Staves
  227 allows only classes 10, 25, 26 and 29, so a Templar's staff spells (Reckoning) read rank 0.
- the rank is `CasterStats.skills[line]`, capped at 5 × `MaxLevel` of the spell it comes from.

Each point is read at the level of the spell it belongs to: the CoA `Extensions.dll` sets the described spell's
level to 0. Staffguard 705295 thus shows `$706583m1` at the rank of 706583, which has no ability row: 125. The
exception is a `$<id>sN` text token whose spell has `AttributesEx2 & 0x1000000`: it uses the character level,
capped at a positive `MaxLevel`.

The entry stays unreadable and names its field and the cause in three cases: the skill line is not measured
(`${$m3+0+$SP*1+$AP*.55} [EffectRealPointsPerLevel[2] of spell 807805: skill 72 is not measured]`), the race or
class is unknown, or several ability lines match. The client adds a temporary skill bonus to the rank;
`skill_value` reads the pure value, and no metric reads that bonus.

### Per-level points (`$pplN`)

`$pplN`/`$<id>pplN` is only ever found inside a `${...}` expression (never as a standalone text token) and reads
`Tooltip.per_level_points`: `EffectRealPointsPerLevel[N-1] × max(0, caster.level − BaseLevel)`, `0` when
`EffectRealPointsPerLevel` is `0`. Unlike `$mN`/`$sN` above, the level it scales by is the **caster's actual
level** (`CasterStats.level`), not `client_spell_level`'s skill-rank-derived level
([ADR 0031](../../../docs/adr/0031-ppl-tokens-scale-by-actual-level-not-skill-rank.md), which does not reopen
[ADR 0014](../../../docs/adr/0014-level-scaled-tooltip-values-use-the-skill-rank.md): `$mN`/`$sN` keep reading the
skill rank). This followed from evidence, not from the token's name alone: none of the custom Templar spells that
carry a `ppl` token have a `SkillLineAbility` row, so `client_spell_level` always resolves to 0 for them and the
skill-rank reading would make every `$pplN` term 0 regardless of `EffectRealPointsPerLevel`. Two of the
2026-11-07 player tooltip readings (Libram of Consecration 801441/803890-803893 and Eternal Blessing 705300) carry
no `$AP`/`$sph` term, so their reported number is a direct check of `$pplN` alone at AP/SP-independent faces;
Libram's reported 188 matches `EffectRealPointsPerLevel × (60 − BaseLevel)` exactly (`4.0 × (60 − 18) = 168`, `+20
= 188`) and would not match a skill-rank reading (which gives 0). `player_tooltip_readings` (below) carries this
citation.
A class whose `token_reads` lists `per_level_max_level` stops that level at the spell's `MaxLevel` when it is above
0, as `SpellEffectInfo::CalcValue` does (ADR 1478); the Libram and Eternal Blessing formula spells have `MaxLevel` 0.
A class whose `token_reads` lists `known_aura_factors` reads `$<id>pplN` as 0 when `<id>` is one of its
`known_auras` (`CasterStats.known_auras`, which `profile.character_of` fills only under the switch). Chronomancer heals print
`${($m1+0+$SP*0.5)*((100+$887010ppl3)/100)}`: the class aura 887010 effect 2 (aura 136, -20 % healing done at level
60) is already in the text. `SpellEffectInfo::CalcValue` does not carry it, so an `effect_value` read compares the
bare formula, and the hit model folds the known aura's aura 136 once, so a `hit_mean` heal carries the factor once.
Without the switch the token reads its per-level points: the `effect_value` expectation carries a factor
`CalcValue` lacks, and a `hit_mean` heal carries it twice (ADR 1687).

### `$<name>` resolved against the spell it names

`$<name>` used to resolve only against the *described* spell's own `SpellDescriptionVariables` formula, so
Argent Blade/Scourgebane's `${$801832m1*$<scalingbp>+$sph*0.25+$AP*0.25}` stayed unreadable: `scalingbp` is
defined on 801832 (`SpellDescriptionVariableID` 182), not on the described rank (0 on every Argent Blade rank).
The formula text itself already names 801832 first (`$801832m1`), so `ExpressionParser` now tracks the most
recently named spell within the expression and resolves `$<name>` against *that* spell's formulas instead,
falling back to the described spell when none has been named yet (see the token table above).

Streamed texts: the server streams a spell's `Description`, and its `ToolTip` when non-empty, from
`coa_client_spell_description` in place of the client DBC's (`AscensionCompat.cpp`, `BuildSpellPatchRows`), so the
player reads the streamed text. `streamed.py` replays the table's `DELETE` and `INSERT` statements from
`data/sql/updates/db_world` and `pending_db_world` in file order, and `Records.field` returns the streamed
`Description[enUS]` (an empty one blanks the text) or non-empty `ToolTip[enUS]` of a spell with a row; `dbc_field`
keeps the DBC value. Untainted 705298 thus reads `${-$705299m1+$STA*0.1}`, the DBC `${$705299m1+$STA*0.1}`
([ADR 0192](../../../../docs/adr/0192-the-tooltip-reader-prefers-the-streamed-client-text.md)). A class script can
similarly correct a live `SpellInfo` effect without changing `Spell.dbc` at all: Upheave! 520442 effect 0 is
`EffectMiscValue[0]` 7 in the client DBC, but `AscensionTemplarContracts.cpp:130` rewrites it to 15 at load time;
the class file's `effect_overrides` entry (see "Effect overrides" below) makes the reader classify the effective
op instead of the raw DBC one.

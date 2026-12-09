# Value scenarios (no-combat)

## No-combat scenario of a rank

`value_scenario` returns a schema 1 scenario of one rank and its `Expectation(label, check, spell_id, rank_id,
effect_index, displayed, rule)` list. `label` is also the label of the measurement step, and is unique in the scenario.
`displayed` is the token as written in the DBC: the comparison reads the tooltip again with the measured caster
stats, since the value depends on them. The scenario learns the rank, then measures (assertions with extreme bounds):

| `check` | Measurement | Expected from |
|---|---|---|
| `effect_value` | `spell_effect_value` of the token's effect | the tooltip token (`rule` `read <kind>`) |
| `effect_value` of another spell | `spell_effect_value` of the effect of the token's first `$<id>sN`/`$<id>mN`, `model` `{'effect_spell': id, 'effect': n}` | the tooltip token, label `<rank> effect_value <id>e<n> #<ordinal>` |
| `max_stacks` | `spell_max_stacks` of spell `<id>` of a `$<id>u` token, `model` `{'effect_spell': id}` | `StackAmount` of that spell, compared exactly |
| `spell_duration` | `spell_duration_ms` of spell `<id>` of a `$<id>d` token, `model` `{'effect_spell': id}`, label `<rank> spell_duration <id> #<ordinal>` | the token: `Duration` of that spell, capped by `MaxDuration` |
| `power_cost` | `spell_power_cost` (`SpellInfo::CalcPowerCost`, before any cast; not power actually spent in a cast) | `ManaCost` (or, under `"base_mana_power_cost": true`, ADR 1318, `ManaCost + floor(base_mana.value * ManaCostPercentage / 100)` for `PowerType == 0` and `ManaCost + floor(base_health.value * ManaCostPercentage / 100)` for `PowerType == 4294967294` `POWER_HEALTH` when `base_health` is set, where `base_mana`/`base_health` is the server's create mana/health from `player_class_stats`; for `PowerType == 3` Energy, `ManaCost + floor(base_energy.value * ManaCostPercentage / 100)` whenever the class file states `base_energy`, with or without `base_mana_power_cost` (ADR 1635; `SpellInfo::CalcPowerCost` reads `GetCreatePowers(POWER_ENERGY)`) — proving that `ManaCostPercentage` is applied in `CalcPowerCost`, not that the base mana/health table value itself is right) divided by the client display divisor of the power type (1, 10 rage and runic power, 1000 happiness) |
| `cooldown_ms` | `cooldown_ms` right after the cast | `max(RecoveryTime, CategoryRecoveryTime)`, as the client tooltip |
| `aura_amount` | `aura_amount` of the effect after the cast | the same tooltip token as `effect_value`, for an effect that applies an aura; for `SPELL_AURA_PERIODIC_DAMAGE` (3) or `SPELL_AURA_PERIODIC_LEECH` (53), times the damage modifiers of the known auras of its school measured on the character, which `SpellDamageBonusDone` applies to the amount at apply (ADR 1388) |
| `aura_duration_ms` | `aura_duration_ms` after the cast | the `$d` token of the rank, for an instant spell that applies an aura |
| `known_aura` | `aura` before any learn | the class file; the aura's own tooltip gives its modifier |

A rolled effect (`EffectDieSides` neither 0 nor 1) of an own or foreign `effect_value` is read k times: the step
`<label>` and its copies `<label> sample <n>` for n = 1 .. k - 1, each one `CalcValue` roll. k is the hit-mean count
`ceil((Z x sigma / (1% x |mean|))^2)`, Z 2.576, with the mean and the population sigma of the token read once per
roll (`ForcedPoints`) at the structure stats, and is kept as `model['samples']`. The copies must fit in what the
other steps leave of the harness's 10000-step limit (`MAX_SCENARIO_STEPS`, `run.py` `validate`) and in 1800 reads
(`READ_BUDGET_MS` 45 s, half the 90 s default `timeout_ms`, at `READ_STEP_MS` 25 ms, the largest step of the
simulated clock; the harness runs one step per world update); otherwise the effect is read once and its verdict is
`measured`. Templar: 51 rolled tokens, 2 to 1716 reads (Vindication 501589 102, Reckoning 572741 366).

When a rolled token, or a fixed one (`DieSides` 0 or 1, the single read of an `effect_value`; Ranger Viper's Bite
803106 in 803104's tooltip, ADR 1349), carries a power term (`$AP`, `$RAP`, `$SP`, `$sp<school>`) and the effect
owner has a `spell_bonus_data` row with terms (its own row, or for a rank without one the row of the first rank of its
`SpellRank.dbc` chain, as `SpellMgr::GetSpellBonusData` resolves it; ADR 0688), the reads are modelled before the
judgement (ADR 0679): a direct damage effect
(`SCHOOL_DAMAGE`, `HEALTH_LEECH`) adds `ap_bonus` x AP (RAP for a ranged weapon spell outside the melee class) and
`direct_bonus` x the school's spell power, the terms `Unit::SpellDamageBonusDone` adds after `CalcValue`; the verdict
names the row and its SQL source in `detail['bonus_data']`. The case is `not_measured` when the row cannot be
modelled from the recorded stats (a periodic term, another effect type, a level penalty or a family coefficient
modifier on a non-zero stat, no single school) or when `bonus_data.py` cannot read the table.

A token without an id names the spell whose tooltip holds it: for a token of an expanded `@s:` tooltip that is the
referenced spell, so its `$sN`, `$u` and `$d` are checked as tokens of another spell (Zealotry 92108 `$s2` is
`effect_value` of 801450 effect 1; Glory 801481 checks its own `$d` as `aura_duration_ms` and the `$d` of Downfall
801482 and Redemption 801483 as `spell_duration`). The sign of an unsigned expanded token comes from the referenced
spell's points.

`generate` writes a value scenario for every rank of a spell's progression chain. When the class file sets
`"skip_ranks_above_level": true`, the ranks whose progression `required_level` exceeds the class file's `level` are
skipped (`classes.ranks_above_level`, ADR 1344): a level-60 player never learns them (rulings G-32, G-33), and the
engine downranks an aura cast at a level-60 target (`SpellInfo::GetAuraRankForLevel`). The first rank always stays.

The cast, when a cooldown or an aura is measured, targets the fixture creature `dummy` (entry 36) when an active
effect has an enemy target (implicit targets 2, 6, 15, 16, 24) — placed at `values.cast_distance`, which defaults to
3 yd for non-ranged ranges (`SpellRange.Flags != 2`) and uses `(RangeMin[0] + RangeMax[0]) / 2` when `RangeMin[0] > 0`
and the class file sets `"honour_min_range": true` (ADR 1316) — a fixture ally player `ally` when an active effect
is a resurrection (`SPELL_EFFECT_RESURRECT` 18 or `SPELL_EFFECT_RESURRECT_NEW` 113, `targets_resurrect`) — the ally
is killed with a `die` step right before the cast, since `TARGET_FLAG_CORPSE_ALLY` needs a dead friendly unit, not
a living one (Templar: Spiritual Ascension 500688/500757/500758/500759/500760) — or when the rank is listed in
`value_ally_casts` (ADR 1232, grouping `caster` and `ally` when an active effect uses `TARGET_UNIT_TARGET_RAID` 57,
and reading ally/raid-targeted aura metrics on `ally`), and the caster otherwise; an aura
whose target is the caster is read on the caster. A cost in a power other than mana is set to its cost before the
cast. A cost paid from health (PowerType -2, read as 4294967294) writes no `set_power`: a `SETUP:` assertion checks
that the caster's health is above the cost instead, since the server refuses the cast at health equal to or below it
(`Spell.cpp` `CheckPower`), and every generator that pays a cost goes through `values.pay_power_steps` (ADR 1246).
A rank whose
record names a `CasterAuraSpell` gets that aura as a one-stack fixture (`set_aura`) right before the cast: without it
the server refuses the cast with `SPELL_FAILED_CASTER_AURASTATE` (22, `Spell.cpp:5930`). Templar: Oath Chain 704576
for Righteous Upheaval, Blade of Faith, Righteous Tempest and Reckoning; Recently Parried or Dodged 681170, a dummy
aura, for Sacred Swing. A class file's `cast_auras` (`{spell, auras, reason}`) sets additional precondition auras on
the caster right before each cast in both value and hit scenarios; each element of `auras` is either a positive spell
id (1 stack) or a `[spell, stacks]` pair for stack-counted backing resources (ADR 1319). Two diagnostic measurements
ride along without an `Expectation`: `<rank> cast_failure` and `<rank> aura_present`.
The remaining aura duration is read in the cast step's own tick: measured 12 to 15 ms below the record on instants.
`cooldown_ms` is the remaining cooldown, measured 6 ms below the record right after the cast.
A rank with `SPELL_ATTR0_COOLDOWN_ON_EVENT` (0x02000000) that applies an aura to the caster holds a placeholder
cooldown while that aura is up; the engine starts the real cooldown when the aura is removed (`Aura::_UnapplyForTarget`
calls `Player::SendCooldownEvent`). Its `cooldown_ms` is read last, after a `cancel_aura` of the rank on the caster
(Ranger Elude 801345; ADR 1346). The category flag `SPELL_CATEGORY_FLAG_COOLDOWN_STARTS_ON_EVENT` is not read.
A hostile missile (`Speed` > 0) cast from a ranged distance is waited for before the aura reads (`missile travel`,
ADR 0680). At the 3 yd melee distance it is waited for only when the class file sets
`"missile_wait_at_melee_distance": true`: the engine still delays the hit by `floor(max(dist, 5) / Speed x 1000)` ms
(`Spell.cpp` `AddUnitTarget`), so Ranger Crippling Shot 804725 (Speed 55) waits 591 ms (ADR 1345).
A persistent area aura (`SPELL_EFFECT_PERSISTENT_AREA_AURA` 27) cast with `Speed` 0 has no missile to wait for: the
dynamic object applies its aura on the aura's first update in a later map update (`m_updateTargetMapInterval`
starts at 0, then refreshes every `UPDATE_TARGET_MAP_INTERVAL` 500 ms, `SpellAuras.cpp`), after the reads that follow
the cast. A `value_reagents` entry may then set `"settle_ms"` (whole ms
in [0, 5000], default 0 = no step), which adds a `wait` labelled `area aura settle` after the cast (and any cast time
or missile wait) and before the `cast_failure` and aura reads; the duration judge counts that wait in its elapsed
window. The key is refused on a rank without effect 27, with `Speed` > 0, or without a generated cast (ADR 1433).
An entry may also set `"cast_time_ms"` (whole ms in (0, 30000]) to override the DBC cast time used for the `cast time`
wait when a baseline passive (such as Auto Shot 75 +33% ranged haste) shortens the server cast time below the DBC
base so `cooldown_ms` and aura metrics are read right after the real cast completes; refused when the spell has no DBC
cast time or no generated cast.
Reaper: Harvesting Grounds 705413 (`TARGET_DEST_DYNOBJ_ENEMY`) takes
`{"spell": 705413, "destination_unit": "dummy", "settle_ms": 1000}`, so the aura is read on the dummy inside the ground.
A rank whose record names a `TargetAuraState` gets a health fixture on its hostile target before the cast
(`required_target_health_steps`, `values.py`): `AURA_STATE_HEALTHLESS_35_PERCENT` (13) sets the target to 30% of its
max health, strictly below the 35% gate and above any lower-threshold check that might also apply, then waits 1000
ms for `Unit::Update` to recompute the derived aura state flag. Without the wait the cast can still see the stale
flag and fail `SPELL_FAILED_TARGET_AURASTATE` (111). An unmapped `TargetAuraState` is `unmodelled: target aura state
<n> has no scenario fixture`, never silently skipped. Templar: Titanstrike 806521/806834/806835.
`AURA_STATE_HEALTHLESS_20_PERCENT` (2) sets the target to 15% the same way. `AURA_STATE_FROZEN` (4) is not a health
flag: `SpellInfo::GetAuraState` derives it from a Frost-school stun or root aura, so the fixture is a harness
`set_aura` of Frost Nova 122 (Frost, root) on the target, a precondition fixture in the sense of rule 4 point 6.
Necromancer: Glacial Impact 704355 (frozen), Death's Due 808016 (below 20%).

A value that cannot be compared is never dropped; its `rule` starts with a stable prefix:
`unreadable: <entry>` for a part the reader could not evaluate (the scenario measures the spell's first active effect
beside it, which is not the token's own effect),
`unreadable: ManaCostPercentage ...` (when `PowerType` has no recorded base power: neither mana or `POWER_HEALTH` with `base_health` under `base_mana_power_cost`, nor Energy with `base_energy`) or
`unreadable: ManaCostPerlevel ...` for a cost the DBC alone does not give,
`generic: tooltip has no $ token to check (prose-only effect; see README "Tooltip reading")` for an empty readout
(an `unreadable: tooltip without value` row before this item; never a number either way, so classified `unmodelled`
rather than left for the reader to keep re-investigating),
`generic: client extension note, never a number: <entry>` for a `readout.unreadable` entry that is only a client
`@ext:...:ext@` note, and
`unmeasurable: <reason>` for a readable token with no no-combat metric (a periodic total or `mixed` token left to
the hit scenario, a chance token, an aura of a passive or cast-time spell, a foreign amplitude or an amplitude of a
passive effect, another spell's effect or radius that `Spell.dbc` does not define or that `disabled_foreign_effects`
names, which `spell_effect_value`/`spell_effect_radius` refuse). A class file's `removed_own_effects` (ADR 0364) keeps an effect a class contract removes from being the
rank's first effect for its unreadable tokens (Runic Harvest 562210-562213, effect 0); since ADR 1140 an own
`$aN` of such an effect is `unmeasurable` and an own `$d` skips it when it picks the aura (Voodoo Cauldron 804684,
effect 2); since ADR 1501 an own value token (`$sN`/`$mN`, also an aura amount) of such an effect is `unmeasurable:
value of an effect a class contract removes (removed_own_effects)` (Chop Shop 704953 and Darkrider 704980, effect 1);
since ADR 1654 another spell's value or radius token of such an effect is `unmeasurable` in the same words, under its
foreign label (`520937 effect_value 802804e0 #1`, `802780 effect_value 807402e1 #4`).
Only `unmeasurable` expectations may lack a
measurement step. The rank's own radius (`$aN`), own period (`$tN`/`$TN` after an instant cast) and own stack count
(`$u`) are measured, through `spell_effect_radius`, `aura_amplitude_ms` and `spell_max_stacks`; `$i`
(`MaxAffectedTargets`) still has no no-combat metric.
`$<id>h` stays `unmeasurable: chance_pct token ...`: `spell_proc_chance` needs a `spell_proc` row of that spell, so
no step reads it. A `$/1000;sN sec` token (own or of another spell) is an `effect_value` in ms: Liberty 705266
`$/1000;s1` expects −30000. A `$<id>d` token of another spell is a `spell_duration`, read without a cast: Keeping
the Oath 92109 `$803237d` expects 8000. The reader leaves a token of a spell missing from the DBC set unreadable,
so a step names only spells of that set; a spell the server's store lacks still fails its scenario (`Unknown
spell in metric`). `spell_duration_ms` is the base duration after the player's spell modifiers, before script
hooks: every `spell_duration` verdict carries that limit in `detail['scope']`.
Known limit: a duration that a `ScriptMgr::OnCalcMaxDuration` script changes (`Aura::CalcMaxDuration`,
`SpellAuras.cpp:815`) is not covered, so such a spell needs a cast-based `aura_duration_ms` check instead. A
`spell_duration` check also never proves the foreign spell is actually granted by casting the rank, only that its
computed duration matches the token; a class file's `foreign_aura_grants` (`{spell, target, reason}`, the `reason`
citing the DBC trigger effect or the script that applies it) lists the pairs this has been confirmed for, and
`value_scenario` adds a live `aura_duration_ms` check on top for each one, on the caster or on a dedicated `ally`
test player reached by its own reset-cooldown-and-recast sequence, chosen by whether the rank's own effects target
`TARGET_UNIT_TARGET_ALLY` (`targets_ally`). Only the listed pairs get this extra check, so an uninvestigated
`foreign_duration` match elsewhere in the class is unaffected (ADR 0051).
A foreign effect token that totals a periodic effect over its ticks (the periodic probe of
[tooltip-reading.md](tooltip-reading.md) re-reads the rank's whole tooltip at the token's ordinal, so a token of an
`@s:` expansion keeps its expansion's `$d`, `$T1` and `$m1`) goes to the hit scenario as a periodic total; any other
non-empty probe reason on a foreign token makes it `unmeasurable`, never one tick compared with the total. A class
file's `per_tick_foreign_totals` (`{spell, effect, reason}`, ADR 1248) keeps a listed total as a no-combat
`effect_value` instead: the step reads `spell_effect_value` (one tick), the model carries `ticks` (duration over
amplitude) and `compare` expects the token divided by it, with the total's flat band divided by it too, so
one point off per tick alerts. A listed effect whose points roll, or whose token is not a
total over its ticks, stops generation. Felsworn lists Felstrike 802678 effect 0: Malice of Gul'dan 800214 and Fel
Apprentice 92088 show `${($d*1000/$T1)*($m1+0+$SP*.05)}`, 54 over six ticks at SP 0, judged as 9 per tick.
A class file's `per_tick_literal_totals` (`{spell, effect, reason}`, ADR 1658) does the same for an own
effect of the rank `spell` whose text writes the tick count as a literal (`${$m1*7+$spfi*0.09*7}`): the period probe
sees no total there. The `effect_value` and `aura_amount` reads keep their labels and steps, their model carries
`ticks` and `compare` expects the token divided by it. Generation stops on a malformed, duplicated or unreasoned
entry, an effect that is no ticking aura with an integer tick count of at least 2, an effect no token of the rank
shows, a token with its own periodic route, or a token that is not its per-tick text times that literal (the text
without its `*<ticks>` factors must read the token's value divided by `ticks`).
A class file's `per_tick_count_products` (`{spell, effect, ticks_spell, ticks_effect, reason}`, ADR 1664,
provisional) lists a foreign effect whose token multiplies its points by the tick count of another spell's periodic
effect, `${($<ticks_spell>d*1000/$<ticks_spell>T<n>)*($<spell>m<n>)}`: the step reads `spell_effect_value` of the
listed effect once, the model carries `ticks` (duration over amplitude of `ticks_spell` effect `ticks_effect`) and
`compare` expects the token divided by it, as for a listed per-tick total. A token that does not name the duration,
the amplitude and the points, a periodic probe reason, or a listing given twice stops generation. Stormbringer lists
707058 effect 0 with the Shock DoT 560336 effect 0: Shock 504634 shows 2 ticks x 10 = 20, judged as 10.
A class file's `value_read_effects` (`{spell, token: [spell, effect], read: [spell, effect], reason}`, ADR 1445,
provisional) moves the read of one token of the rank `spell` to the effect a server contract adds the coefficients
to: the token is the effect the reader resolved (own `$mN`/`$sN` or `$<id>mN`), `read` the effect `spell_effect_value`
reads instead. The label becomes `<rank> effect_value <read spell>e<read effect> #<ordinal>` (ordinal unchanged), the
model carries `effect_spell`/`effect` of the read and `token_effect`, and compare judges the read against the token's
total. Generation stops when the token text has no coefficient term (`$POWER1`, `$BH`, `$SP`, `$AP`, ...), when no
token of the rank resolves to the listed effect, when `read` names an effect `Spell.dbc` does not define or the token
itself, or when a token is listed twice. A class without the key generates unchanged.
An aura that `SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS` (190) applies reaches the caster's summons only, never the
caster. A class file's `summon_aura_carriers` (`{spell, entry, summon, learn, reason}`, ADR 0697) names a summon for
such a rank: `value_scenario` learns `learn` and `summon`, casts `summon` (at the dummy when it is hostile), requires
one owned `entry` creature, then casts the rank and reads the aura on that creature: presence as
`owned_creature_count` with the spell, the duration as `owned_creature_aura_max_duration_ms`; an amount or amplitude
has no owned-creature metric and is unmeasurable. A rank without an entry keeps the caster read.
`spell_effect_value` is `SpellEffectInfo::CalcValue`, before aura scripts: every `effect_value` verdict carries
`detail['scope']` "CalcValue before aura scripts (CalcAmount hooks not covered)". Each judged `effect_value` read
(`read <kind>` rule, own or foreign effect) is followed by `<label> calc_amount_hooks`, the harness metric
`spell_calc_amount_hooks` of the same spell and effect: the number of `DoEffectCalcAmount` handlers of the aura scripts
bound to that spell that apply to that effect. Above 0, the verdict is `not_measured` whatever CalcValue reads
(`detail` `calc_amount_hooks` and `calc_value_status`, the status the read alone would have had); 0 judges the read as
before; a scenario without the reading gives `unmeasured` (regenerate it). An `aura_amount` check on a present aura
is the remedy. Staffguard 706583 and Untainted 705299: `AscensionTemplarAuras.cpp:60-67`
(`aura_ascension_templar_lifecycle::Calculate`) sets the applied amounts to 125 + 0.3 × Stamina + 0.25 × (dodge +
parry rating) and -10 - 0.1 × Stamina, while CalcValue gives 305 and -41 at level 60. The Templar class file still
lists both as `disabled_foreign_effects`, so their reads are not generated; without those rows they would read
`not_measured` (ADR 0118). The count covers aura scripts bound through `spell_script_names`, not global
`OnAfterAuraEffectCalculateAmount` hooks.

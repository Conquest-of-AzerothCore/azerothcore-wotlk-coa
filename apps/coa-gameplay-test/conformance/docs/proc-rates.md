# Proc rates

A `procs` entry of the class file describes one proc aura:

| Field | Content |
|---|---|
| `aura`, `name` | the proc aura and its `SpellName[enUS]` |
| `tooltip` | its `Description[enUS]`, copied verbatim from the client DBC |
| `chance_token` | the `$h` or `$<id>h` token of the tooltip that shows the chance, or the literal `<n>%` a tooltip |
| | prints before ` chance` in its place (a streamed text that states a ruled chance, ADR 1706): `<n>` is then the |
| | expected chance |
| `trigger` | `{"action": "attack", "spell": 0}` for auto attacks, `{"action": "cast", "spell": <rank>}` for a cast at |
| | `dummy`, with `"target": "ally"` for a cast at a second player, with `"target": "self"` for a self cast (no explicit |
| | target; the spell must name no enemy or ally target, and the trials are its completed casts `trial_casts` or the |
| | landed hits of `trigger_lands_no_hit`, ADR 1425), or `{"action": "taken_hit", "spell": <id>, |
| | "striker_entry": <entry>}`: a stationary striker casts `spell` at the caster (full health before every strike) and |
| | each damage event of it on the caster is a trial; `baseline` runs the strikes before the learn (ADR 0710); |
| | with `"block": true` (ADR 1525, provisional) the caster's dodge and parry are set to 0 and its block chance to |
| | 100 before every strike, the trials are the striker's logs of `spell` at the caster (`spell_log_count`: a full |
| | block logs no damage event), and the part is `unmeasured` unless the striker's unblocked damage events of `spell` |
| | (`spell_damage_count`, `blocked: false`), its melee swings at the caster and its Fierce Blow 975011 logs all |
| | read 0; the label gains `blocked`; refused with `false`, off `taken_hit` and `avoided`, with stack events or an |
| | absorb among the caster fixtures |
| | or `{"action": "avoided", "striker_entry", "swing_ms", "dodge", "parry", "strikers", "striker_auras"}`: dodged and |
| | parried melee swings of aggressive strikers are the trials (see "Avoided-swing trials" below, ADR 0900) |
| `trigger_text` | the words of the tooltip that name the trigger |
| `proc_spell`, `proc_spell_source` | the spell each proc casts, and where that id comes from |
| `event_metric` | `spell_cast_count`, `spell_damage_count` or `spell_energize_count` (a proc that only energizes, ADR 0497), the metric of `proc_spell`; `melee_attack_count` (a `cast` |
| | trigger only) for the main-hand auto attacks of an extra-attack proc (Paladin Training 504808); `spell_charges` when a proc |
| | refreshes a charge of the trigger rank (`proc_spell`) instead of casting a spell |
| `extra_event_terms` | further `{"metric", "spell"}` counts added to the events |
| `events_exclude_trigger_casts` | the events count the trigger's own casts, so the completed player casts are removed |
| | (the part's attempts less the trigger's refused casts); this holds when `proc_spell` is another spell that every |
| | completed trigger cast casts once, and refused casts of `proc_spell` change nothing (ADR 1420) |
| `events_per_proc` | the events in one proc |
| `trial_readings` | readings of the trials, `{"name", "meaning", "adds", "minus_events", "trials_metric"}`, if the |
| | text allows several; `"trials_metric": "spell_cast_count"` counts the completed trigger casts as the trials |
| `trigger_spells` | a `cast` trigger whose cast lands more than one rolling hit: the trigger spell first, then the |
| | other spells; a trial is one landed hit (`spell_damage_count` on the dummy) of any listed spell, the baseline |
| | hits of each taken out; needs `trigger_spells_source` (which strikes roll the proc, and the residual failure |
| | probability), written into the scenario contract, and no `trial_readings` (ADR 0684) |
| `trigger_lands_no_hit` | with `trigger_spells`, for a trigger that deals no damage of its own (a periodic aura whose |
| | ticks are another spell): the trials are the landed hits of the added spells, any landed hit of the trigger |
| | alerts, and a baseline arm without a landed hit is not judged. The text must cite the code line (`File.cpp:N`) |
| | where the handler rolls once per landed hit of the added spell; a handler that rolls per cast or per aura |
| | application must not use it (ADR 1185) |
| `critical_trials` | `{"rating", "source"}` (rating `melee` or `spell`) for a `cast` trigger whose proc rolls only on a critical |
| | hit: the trials count the critical landed hits only (`critical: true`), the rating fixture forces crits, and a |
| | control arm in part 1, with the passive learned, casts the trigger under 34640 (crit chance effects 0 and 1 set |
| | to -100000) until a crit-blind roll would show with under 0.05% probability: no critical hit and enough |
| | non-critical hits (else `unmeasured`), no event (else `alert`). `source` cites the crit condition (ADR 1250); |
| | an optional `exclude_spells` list removes the echo casts of the trigger from the trials (ADR 1616, below) |
| `readings_question` | the log evidence that tells the readings apart without counting, for `questions.md` |
| `handler` | the code that rolls a proc without a `spell_proc` or `spell_script_names` row |
| `dbc` | `ProcChance`, `ProcFlags`, `ProcCharges` of the aura and of the spell of the chance token |
| `spell_proc` | the `spell_proc` row of each spell, `{}` without one |
| `internal_cooldown_ms` | the `spell_proc` `Cooldown`, the internal cooldown between procs |
| `volley_icd` | optional, `taken_hit` only (ADR 1531, provisional): `{"strikes": k, "volleys": V, "inside_ms"?}` |
| | replaces the rate with an internal cooldown judge: V volleys of k strikes, every strike of a volley inside |
| | `internal_cooldown_ms` (first to last strike planned at 25 ms per step), each volley followed by the |
| | `taken_hit` interval beyond it and its events and trials read; every volley must log k trials (else |
| | `unmeasured`), give at most 1 event, and one volley must give 1, sized so that |
| | q^V < 0.001 with q = (1-p)^k + k p (1-p)^(k-1) and (1-p)^(kV) < 0.001; `inside_ms` adds a second volley that |
| | many ms after each one, still inside the cooldown, which must give 0 events after an event; the label gains |
| | `volley`; refused with `baseline`, a chance reduction or modifiers, per-stack chance, `applied_by`, stack or |
| | charge events, several event terms, streams, a per-trigger limit or a target state; `"logged_trials": true` |
| | (ADR 1532, provisional) judges each volley on the trials it logged instead of requiring k: a count outside 0..k |
| | is `unmeasured`, and both odds are recomputed as prod_v [(1-p)^n_v + n_v p (1-p)^(n_v-1)] and |
| | prod_v (1-p)^n_v over every volley, each under 0.001 or `unmeasured` with both figures |
| `restore_charges` | `true` restores the native charges of a `cast` trigger before every cast of it (baseline, critical control and trials), so a charged trigger is not refused `SPELL_FAILED_NOT_READY` once its charges are spent; refused unless a boolean, off a `cast` trigger, or on a `spell_charges` entry, which restores them already (ADR 1615, provisional) |
| `suppressed_rolls` | a non-empty list of spell ids, once each, other than the proc aura, for a `cast` trigger without `volley_icd` in one stream: each gets a `spell_mod_mutant` SPELLMOD_CHANCE_OF_SUCCESS -100% (`Aura::CalcProcChance` applies it to the aura's own id) right after the settle steps, so its own native roll never succeeds, and the mutants are removed (`set_aura` of the owner aura 100523 to 0) and read gone by a `SETUP: suppressed rolls released` assert at the end; for a proc that casts what a held engraving's own roll casts too (Decoder 706523 and the Fire engraving 653211); the baseline arm then holds the engraving without the proc and must read 0 events; refused unless a list of other positive ids, or off a `cast` trigger, or with `volley_icd` or streams (ADR 1625, provisional) |
| `base_mana_per_attempt` | `true` sets the caster's mana to the class file's `base_mana` before every attempt of a `cast` trigger that costs a percentage of base mana (`hits.base_mana_steps`), the baseline casts included; refused for a trigger without such a cost (ADR 0700) |
| `trial` | `"effective_heal"` for a `cast` trigger at the ally whose handler rolls on an effective heal: the trials are the trigger's heals on the ally (`spell_heal_count`, target ally), the ally set to 1 health of a 2000000000 maximum before every cast and the caster left at full health; an overheal on the ally or an effective heal of the caster by the trigger, read at the end of each part, makes the rate unmeasured; a chain heal trigger is accepted only with it (ADR 1192) |
| `control_weapon` | the name of a class-file weapon set with a one-handed main hand, for an `attack` trigger whose own |
| | set wields a two-handed one: part 1 first swings that main hand with the aura learned, then re-equips the own |
| | weapon; any event in the control hits alerts, fewer landed hits than the baseline attempts are not judged (ADR 0751) |
| `dummy_distance` | yd, 0 < d <= 100: the dummy's placement, for a ranged trigger that the melee default refuses as too close (ADR 0700); absent, the default |
| `target_state_before_trials` | `{"wait_ms": 1000-5000}` for a `cast` trigger at the dummy in one stream |
| | whose rank has a health `TargetAuraState` (2 below 20%, 13 below 35%): each part sets the dummy once to |
| | `values.TARGET_HEALTH_FIXTURES` (15% or 30%) before its first trigger cast, baseline included, waits |
| | `wait_ms` for `Unit::Update` to set the state (Unit.cpp:843-844), and reads `has_aura_state` on the dummy |
| | then and after the last attempt; absent or unread at either read, the rate is `unmeasured`. The chance is |
| | not forced. Refused for another trigger, a stream count above 1 or another state (ADR 1415, provisional) |
| `status`, `reason` | `ambiguous_tooltip` or `unmodelled` for an entry without a scenario, and why |
| `attempt_auras` | `{"spell", "stacks", "source"}` set before every cast of a `cast` trigger, for a fixture that keeps another |
| | roll out of the trials (Blade Sermon 572548: Oath Chain at its cap, so Vindication grants no Oath: Vindication) |
| | or, with `"target": "dummy"`, a state the trigger needs on the dummy (Soulfreeze 572023: Ice Lock 22856, a |
| | Frost stun without interrupt flags, keeps the dummy Frozen through the damage, ADR 0491) |
| | or, for an `avoided` trigger (ADR 1261, provisional), set on the caster before every swing interval and every |
| | engage, for a condition the handler needs while strikers swing (Demonic Fortitude 805245: Demonic Will 800209) |
| | or, for a `taken_hit` trigger (ADR 1279 with `aura_stacks` events, ADR 1517 with any other event metric, both |
| | provisional), set on the caster before every strike of both arms (Demonic Fortitude 805245 damage taken: |
| | Felfury 800058 at 0, Demonic Will 800209 held; Bloodrider 704964: Path of Hellfire 804787 at 1, Losing |
| | Momentum 805746 at 0, its `spell_cast_count` the event; Regenerative Properties 803210 with |
| | `spell_cast_count`: shattered state 803211 cleared to 0 so every strike rolls independently) |
| `applied_by` | `{"spell", "source"}`: the aura is not learned but granted by a cast of `spell` (an Oath), so the |
| | scenario sets it (`set_aura`, 1 stack) instead of learning it, and the chance is the aura's own `$<aura>s1` |
| | percent token in the tooltip of `spell`, which `tooltip` then copies (ADR 0151), or the aura's own proc chance |
| | `$<aura>h` there (ADR 1557, provisional; Guardian Jagged Reinforcement 653279, equip aura 653281) |
| `chance_reduction` | `true` for a `taken_hit` entry whose `chance_token` is the aura's own percent token that |
| | reduces the chance of an event every trial gives without the aura (Bloodrider 704964 `$s1` = -25: Losing |
| | Momentum 805746 on every strike): the expected event rate is 100 - \|value\| (75%), sized and judged like any |
| | rate; `baseline: true` is required and its arm must read exactly one event per trial (an empty arm is |
| | `unmeasured`, another count alerts); refused with `applied_by`, `chance_modifiers`, stack events or more |
| | than one event per proc (ADR 1518, provisional) |
| `per_stack_chance` | `{"token", "aura", "added", "source"}` for a chance that rises by a percent token per stack |
| | of an aura the caster holds at the roll (Brimstone Splinters 805703: `$h` 30 plus `$707630s2` 5 per Demonfire |
| | 500906): the expected chance is the chance token plus the token's value x (the stacks of `aura` held by its |
| | `attempt_auras` fixture + `added`, the whole stacks the trigger itself adds before the roll, with its `source`), |
| | the stack count capped at the aura's `StackAmount`, the chance at 100; sizing and the band use it. The token is |
| | read from the tooltip that shows the chance. The label gains `held <n>`, so entries at two held counts are |
| | separate rolls. Refused without a `source`, without one caster `attempt_auras` fixture of `aura`, with a token |
| | the tooltip does not show or with `chance_reduction`; `unmodelled` when a caster fixture spell modifies |
| | `SPELLMOD_MAX_AURA_STACKS` (ADR 1527, provisional) |
| | With `"mode": "percent_of_base"` the object is `{"mode", "aura", "effect", "added", "source"}`: `effect` is |
| | the index of a percent `SPELLMOD_CHANCE_OF_SUCCESS` modifier of `aura` (aura 108, misc 18, no dice or level |
| | term, its class mask meeting the proc aura's family flags in the same family) and the expected chance is the |
| | chance token x (1 + its DBC points x stacks / 100), capped at 100, the stacks counted as above; `compare` |
| | re-reads the effect's aura, modifier and points (Stormbringer Static 803102 Effect[1], 5 per stack: |
| | Electrocutioner 92096 5% -> 17.5% at 50 Static, 30% at 100; owner ruling Q-sb-7 A; ADR 1665, provisional) |
| `question` | the log query of an `ambiguous_tooltip` entry ([questions](generate-and-compare.md#open-conformance-checks)) |

The trigger comes from the tooltip text only. When the text does not say what triggers the proc, the entry is
`ambiguous_tooltip` and never gets a chosen trigger. An entry whose observable the harness cannot separate is
`unmodelled` with its reason. Both have no scenario and are never `ok`.

An aura with two independent chance rolls on the same trigger (two `EffectTriggerSpell` entries, each its own
`proc_spell`) gets two `procs` entries sharing one `aura`: one per `proc_spell`, each with the full tooltip and its
own half's `chance_token`, `trigger_text`, `trial_readings` and `dbc`. `proc_label`/`scenario_key` disambiguate by
`(aura, proc_spell)` only when `shares_aura` finds more than one entry for that aura, so a single-`proc_spell` aura's
label and scenario keys are unchanged. `extra_event_terms` is for a trigger that fires more than one countable event
per proc of the *same* roll; it never folds two independently-chanced effects into one entry.

A tooltip phrase that reads broader than the aura's own `ProcFlags` (for example "physical damage dealt", not
"melee attacks") gets a second `procs` entry sharing both `aura` and `proc_spell` with the first: the first entry
keeps the narrow trigger the DBC's `ProcFlags` already covers (`{"action": "attack", "spell": 0}`), the second
drives the same roll through a trigger the tooltip's wording covers but the current `ProcFlags` does not (a `cast`
of a spell dealing the broader kind of damage). `shares_proc_spell` detects this case and `trigger_key` (the
trigger's action, or its spell id for a `cast` trigger) becomes the extra disambiguator in `proc_label`/
`scenario_key`, so neither collides with the first entry's. `proc_scenario` arms the caster with `armed_for` for a
`cast` trigger, the same equip-requirement check `triggers.py` already applies, so a trigger spell that needs a
different weapon than the class's reference weapon still casts.

When the text leaves open which events are trials, `trial_readings` lists each reading: the triggering hits plus the
counts in `adds`, less the events when `minus_events` is true. `"minus_events": "extra_attacks"` (ADR 1544,
provisional) subtracts k trials per event instead, k being the extra attacks of `proc_spell` read from its only
`SPELL_EFFECT_ADD_EXTRA_ATTACKS` effect (BasePoints + DieSides, DieSides 0 or 1, no per-level points), never typed;
it needs one event per proc. Upper Hand 802295 judges its 20% on the primary swings this way (2 per proc).
No reading is chosen: the comparison judges each one,
gives their common verdict when they agree and `ambiguous_tooltip` with every reading's numbers when they do not, so
that the owner can rule. "Direct damage dealt" (Scourgebane) is settled by the owner ruling of 2026-11-11 (ADR 0130):
the chance applies to weapon hits, 20% per hit, and a Scourgebane strike 801832 never triggers another one, so its
entry has no `trial_readings` and counts strikes per landed swing instead (below).

An `attack` entry with `most_procs_per_trigger` (a positive whole number, with its citation in
`most_procs_per_trigger_source`, refused without one, with `trial_readings` or with a `cast` trigger) makes every
auto attack its own trigger: the part reads the main-hand hits and the event counts once, then for each trigger
attacks `dummy`, waits one weapon swing, stops and reads them again (`trigger_boundaries` in the model, one reading
of each count per boundary, 25 ms per step budgeted beside the swing). The comparison keeps the triggers with
exactly one landed main-hand hit, states how many it left out and gives the histogram of procs per one-hit
trigger. A trigger with more procs than the limit is an `alert` whatever the rate: under a chain a proc's own event
rolls again, so some swings give two or more procs (the prototype's chaining server: 77 of 1540 one-hit swings),
which a summed rate cannot see. Otherwise the rate is the one-hit triggers with a proc over the one-hit triggers,
judged like any other rate. With `events_per_proc` above 1, a one-hit trigger whose events are not a whole multiple
of it (one strike of Retribution's two) is an `alert` too, so the entry proves the stated number of events per proc
and not only their mean (ADR 0180).

`trials_needed(p)` is `ceil(2.576^2 x p (1 - p) / 0.025^2)`, the trials that put the half width of the 99% interval
of the rate at 2.5 points: 1699 for 20%, 956 for 10%. The scenario performs `ceil(1.5 x trials_needed)` attempts
(ruling R9), refuses fewer attempts than `trials_needed`, and splits them over parts whose wait fits the 600 s
scenario limit with the 60 s margin of the hit scenarios. Each part learns the aura, then:

- for `attack`: attacks `dummy` for its attempts times the weapon speed; a trial is a main-hand melee hit that deals
  damage (`melee_damage_count` with `hand` 0, `melee_attack_count` beside it). A miss, dodge or parry deals none and
  is not a trial. An internal cooldown makes the entry `unmodelled`: auto attacks cannot be spaced beyond it.
- for `cast`: learns the trigger rank and casts it at `dummy` as the hit scenarios do, one cast every
  `max(StartRecoveryTime, cast time, internal_cooldown_ms) + 500 ms`; a trial is a damage event of the trigger rank
  on `dummy` (`spell_damage_count`, `spell_cast_count` beside it), so a failed cast is no trial (ADR 0011 R11). A
  trigger with periodic damage (aura 3) is cast at most every two ticks (`2 x EffectAmplitude + 500 ms`): a recast
  restarts its tick timer (Blade of Faith, stamp `20261106-130708`: 2058 ticks for 2044 casts 3.5 s apart), so
  only a spacing beyond one tick lets a reading that counts ticks and one that counts casts tell their trials apart.
- for a `cast` at `ally`: the scenario adds a second player `ally` and no creature; a trial is a completed cast
  (`spell_cast_count`). If the trigger rank's own effects close the distance to its target
  (`values.closes_distance`), the caster is also moved 10 yards away with `relocate` before each cast, since a
  charge ends next to its target and Temple Guardian needs 5 to 30 yards; a stationary ally heal such as Testament
  of Faith has no such effect and leaves the caster in place.
- for `spell_charges`: the part restores the charges of the trigger rank and measures the pool, restores them
  again before each cast and measures the charges left after it. A cast leaves the pool less one, or the whole pool
  when it refreshed a charge, and a failed cast leaves the whole pool, so the procs of a part are the summed charges
  plus the completed casts less the pool times the casts.
  With `charge_spend` (`{"spell": id}`, the `proc_spell`, other than the trigger; ADR 1570, provisional) the pool is
  another spell's: the part learns it, and each attempt restores its charges, casts it once with no target (its base
  mana set first) and waits its interval before the trigger cast; the charges read are that spell's, and its
  completed casts (`<aura> proc charge spends`) replace the trigger casts in the sum.

Each part then measures the event counts, the counts its readings add, and the aura on the character. The `proc_rate`
expectation of every part has the same label, `<aura> proc_rate`; the comparison sums the trials and the events of the
parts whose run measured the aura, removes from the events the player casts that completed (`part_attempts` less the
failed casts of the trigger) when they include them, and divides the events by `events_per_proc`. The chance is the
tooltip token read again with the measured stats. Fewer trials than `trials_needed` are `insufficient_trials`, even at
the exact rate; no usable trial (failed casts, aura absent) is `unmeasured`; otherwise the verdict is `ok` when the
chance lies in the Wilson interval (z = 2.576) of procs over trials, and `alert` outside it, with more procs than
trials, or with fewer events than the player casts. The trial count is the operative condition: an `ok` may carry a half
width above 2.5 points when the measured rate is closer to one half than the chance.

The Templar entries cite the client DBC and the `spell_proc` and `spell_script_names` rows of `acore_world` in the
in-RAM test database, read on 2026-11-05 (`SELECT * FROM spell_proc WHERE SpellId IN (...)`):

| Aura | Chance | Trigger | Proc spell | Entry |
|---|---|---|---|---|
| Scourgebane 92111 | `$520007h` 20% | attack ("Direct damage dealt") | 801832, tooltip `$801832s2` | scenario |
| Warrior of Dawn 560648 | `$h` 10% | attack ("Melee damage dealt") | 561156, tooltip `$561156s1` | scenario |
| Retribution 707391 | `$h` 20% | attack ("Melee damage dealt") | 525028 (2 per proc), `EffectTriggerSpell` | scenario |
| Light's Echo 520017, 520883 | `$h` 10%, 20% | cast of Argent Blade 807268 | 804929 or 807268 casts | 2 readings |
| Paladin Training 504808 | `$h` 8% | "Triggering Zealotry" | | `ambiguous_tooltip` |
| Blade Sermon 572548, 572554 | `$h` 5%, 10% | Zealotry | | `ambiguous_tooltip` |
| Condemnation 706325 | `$h` 15% | cast of Blade of Faith 803880 | 801450, `@s:801450:0@` | scenario |
| Transcendent Guardian 804571 | `$h` 40% | Temple Guardian 803792 at an ally | its refreshed charge | scenario |
| Lightkeeper (parry) 560835 | `$h` 15% | periodic damage of Condemn 804906 | 561016, `EffectTriggerSpell[0]` | scenario |
| Lightkeeper (burst) 560835 | `$h` 15% | periodic damage of Condemn 804906 | 561277 (damage), `EffectTriggerSpell[1]` | scenario |
| Pulverizing 524620 | `$h` 15% | cast of Condemn 804906 (damage dealt) | 524619, tooltip `$524619m1` | scenario |

`spell_proc` has rows for 92111 (Chance 100), 520007, 560648 and 707391 (Chance 0, so the DBC `ProcChance`), all
with `ProcFlags` 1048575 and `Cooldown` 0, and none for the other auras; the four are scripted by
`aura_ascension_templar_event`, whose checks for them (`AscensionTemplarEvents.cpp:58-73`) keep no cooldown of
their own, so no entry with a scenario has an internal cooldown. The Light's Echo, Paladin Training, Blade Sermon
and Transcendent Guardian auras have neither a `spell_proc` nor a `spell_script_names` row, yet the code rolls each
of them (`handler`), so none is known to stay at 0%. Condemnation 706325 has a `spell_proc` row (Chance 0, so the
DBC `ProcChance` 15) and the same script, read on 2026-11-06; its check (`AscensionTemplarEvents.cpp:81-83`) accepts
damage of Condemn, Holy Cleave or Blade of Faith within melee range, periodic damage included, and casts Zealotry
801450 (`AscensionTemplarEvents.cpp:121-123`). Only Blade of Faith is in the class set; its damage is periodic only,
so Condemnation has a single reading, each damage tick (settled from the Ascension logs below; its own `Check()`
does not gate on the periodic flag, but Blade of Faith's only damage-dealing effect is its DoT tick, so every
damage event the check sees is in practice a tick). Pulverizing 524620 has its own `spell_proc` row too (`Chance`
0, read on 2026-11-08), from the same native re-insert as the four `aura_ascension_templar_event` auras above, with
its `Chance` zeroed by `rev_20260919_20_coa_proc_chance_parity.sql`; the DBC `ProcChance` 15% fallback
(`SpellMgr.cpp:2371-2372`) is a plain `EffectTriggerSpell` roll on each damaging Condemn cast, with no scripted
override and a single reading (damage is the only trigger named by the tooltip), like Lightkeeper's two entries
below.
Transcendent Guardian refreshes the charge of the cast rank on
40% of the casts at another unit (`AscensionTemplarAbilities.cpp:220-224`) and casts nothing; owner ruling 3 of
ADR 0011 (any target other than the caster) stays open, since the scenario casts at an ally only. Temple Guardian is
outside the CharacterAdvancement class set and is cast by live Templars (owner answer Q3); the scenario learns
803792 directly. Light's Echo recasts the rank cast, triggered, after a damaging
hit (`AscensionTemplarAbilities.cpp:296-300`), while its aura's `EffectTriggerSpell[0]` is the first rank 804929:
the events are the casts of both ranks less the completed player casts, which counts the extra strike whichever rank
it uses. Its readings are the player casts only, or every Argent Blade strike, extra strikes included.

Measured on 2026-11-05 (stamp `20261105-201416`, simulated clock, gameplay stage 35.7 s for 26 parts, no failed
cast):

| Aura | Parts | Reading | Procs in trials | Wilson 99% | Reading verdict | Verdict |
|---|---|---|---|---|---|---|
| Light's Echo 520017 | 5 | player casts only | 173 in 1435 | 0.100 to 0.145 | `alert` | `ambiguous_tooltip` |
| | | every Argent Blade strike | 173 in 1608 | 0.089 to 0.129 | `ok` | |
| Light's Echo 520883 | 8 | player casts only | 519 in 2552 | 0.184 to 0.225 | `ok` | `ambiguous_tooltip` |
| | | every Argent Blade strike | 519 in 3071 | 0.152 to 0.187 | `alert` | |

Light's Echo parts made 287 and 319 player casts. Every extra Argent Blade strike was a cast of 807268; 804929
was never cast. A Light's Echo part takes 443 to 491 s of game time in 3.2 to 4.3 s of real time. Scourgebane
92111 was also measured this round with the same two readings (13 parts, 196 or 197 swings each, 525 in 2554
auto attacks only, 525 in 3079 every direct damage event); round 4's Ascension-log pass (below) read its own
strikes as triggering further strikes and kept the second reading only; the owner ruling of 2026-11-11 withdrew
that reading (a strike never triggers another one) and the entry now counts strikes per landed swing.

Measured on 2026-11-06 (stamps `20261106-130841`, 26 Condemnation parts in 36.2 s, and `20261106-130708`, 11
Transcendent Guardian parts, simulated clock, no failed cast):

| Aura | Parts | Reading | Procs in trials | Wilson 99% | Reading verdict | Verdict |
|---|---|---|---|---|---|---|
| Transcendent Guardian 804571 | 11 | casts at the ally | 1509 in 3828 | 0.374 to 0.415 | `ok` | `ok` |

Condemnation 706325 was measured the same session with the same two readings this round settled (622 in 2054 each
cast, `alert`; 622 in 4134 each damage tick, `ok`); see the single-reading measurement below.

Lightkeeper 560835 is absent from both `TemplarEvents` and `TemplarCastDrivers` (grepped `src/server/coa/*.cpp` for
`560835`): it is one of two Templar proc entries of the nine that are plain, native `ProcFlags`/`ProcChance`/
`EffectTriggerSpell` procs with no scripted override, the other being Pulverizing 524620 below. Its two
`EffectTriggerSpell` slots each roll their own 15% independently on the same periodic tick of Condemn 804906; no
`spell_proc` row exists for it, so `spell_proc` is `{}` for both entries, like the other auras with no row.

Pulverizing has a single reading (damaging Condemn casts), so it needs no `trial_readings` split. Measured on
2026-11-08 (`report.json` `.cache/verify-all/20261108-125057/report.json`, simulated clock, 26 of 26 parts, no
failed cast):

| Aura | Reading | Procs in trials | Wilson 99% | Verdict |
|---|---|---|---|---|
| Pulverizing 524620 | damage events of Condemn 804906 on the target | 622 in 4472 | 0.126 to 0.153 | `ok` |

### Two-reading tooltips settled from the Ascension logs (round 4)

Round 4's owner ruling (2026-11-08) settles an ambiguous tooltip from the Ascension logs
(`~/Projects/coa-log-history`, May-Aug 2026) before asking a player. Three entries above (Lightkeeper's two
`trial_readings` entries and Condemnation's) carried an "each cast" reading alongside "each damage tick"; the
logs settle all three as "each damage tick" only, and Scourgebane's own two readings settle as "every direct
damage event, Scourgebane strikes included" only (dropping "auto attacks only"), so `trial_readings` for all
four now held a single entry and no `ambiguous_tooltip` verdict remained for any of them. The Scourgebane part of
this ruling is withdrawn by the owner ruling of 2026-11-11 (ADR 0130); the bullet below records what round 4 and
round 10 read and why it did not hold:

- **Lightkeeper 560835 (561016, 561277) and Condemnation 706325 — "each cast" is mechanically impossible, not
  just disfavoured.** Lightkeeper's own `ProcFlags` is `262144`, exactly `PROC_FLAG_DONE_PERIODIC`
  (`src/server/game/Spells/SpellMgr.h:140`): the engine only rolls `EffectTriggerSpell[0]`/`[1]` on a periodic
  tick, so a plain Condemn cast never reaches the check. Condemnation 706325 is scripted
  (`AscensionTemplarEvents.cpp:81`) and does not itself gate on the periodic flag, but Condemn/Blade of Faith's
  only damage-dealing effect is their DoT tick, so every damage event the check sees is in practice a tick too.
  Log corroboration: one Zealotry-bearing log gives 2259 periodic ticks of Condemn against 250 casts (about 9
  ticks per cast); archive-wide, Zealotry 801450's dominant triggers are periodic Condemn/Blade of Faith damage
  (9712 and 6164 of about 48000 hits), an order of magnitude ahead of any cast-shaped trigger. Citation:
  `2026-11-08, Condemn 567539 periodic-tick/cast ratio ~9:1, Ascension combat log, private archive`.
- **Scourgebane 92111 — settled in round 4 as "every direct damage event, Scourgebane strikes included",
  withdrawn on 2026-11-11.** `Check()`'s case
  `92111`/`520007` (`AscensionTemplarEvents.cpp:58`) excludes only Light's Echo's extra Argent Blade strike
  (804929) from re-triggering Scourgebane; it does not exclude Scourgebane's own strike (801832). Across the 13
  archive logs containing Scourgebane (18476 hits), 982 pairs of consecutive Scourgebane hits from the same
  source land on the same target at the exact same millisecond with no other event between them — one
  Scourgebane strike's own damage re-rolling the 20% chance and landing a second strike inside one server tick;
  this is a lower bound (same-target-same-millisecond only). Citation: `2026-11-08, Scourgebane 801832
  same-target same-ms chains 982 of 18476 hits (13 logs), Ascension combat log, private archive`. This drops the
  verdict from `ambiguous_tooltip` to a reported `alert`, not `ok`: the single surviving reading is the
  tooltip-correct one, and the measured rate undershoots 20% once self-chains are counted — a real finding for
  an implementer to trace (root cause not established by this pass), not a fix proposed here.
  Round 10 then added the chain to the server (`822b1f5a74`) so that this reading would pass, and capped it at 8
  strikes (`59cac10ecd`). The prototype's K4 diagnosis (2026-11-10) showed both were wrong: the same-millisecond
  grouping does not separate a chain from other same-millisecond strikes, and after 1229 isolated melee swings in
  the same 13 logs, 263 gave a strike on the swing's target within 200 ms and 1 a second one, where a chain gives
  about 64; the summed rate of this reading gives 0.20 for a 20% chain and for a 25% server without one alike.
  Owner ruling 2026-11-11: a Scourgebane strike never triggers another one. The chain and its cap are removed
  (`AscensionTemplarEvents.cpp` is back to the reentrancy guard and the `Derived()` exclusion that refuse 801832),
  the entry counts strikes per landed swing (`most_procs_per_trigger` 1), and catalog scenario
  `templar-scourgebane-strike-never-retriggers` forces the chance to 100% and reads exactly 1 strike per landed
  swing, where the chaining server read 8.

Measured on 2026-11-09, before the chain was added (gameplay stage, `.cache/verify-all/20261109-093335/report.json`,
simulated clock, no failed cast, exploratory-only selection, 91 of 91 parts passed natively; `conformance.py compare`
against that stamp, `.cache/conformance/r4-log-checks/verdicts.json`):

| Aura | Parts | Reading | Procs in trials | Wilson 99% | Verdict |
|---|---|---|---|---|---|
| Scourgebane 92111 | 13 | every direct damage event, Scourgebane strikes included | 523 in 3084 | 0.1529 to 0.1877 | `alert` |
| Condemnation 706325 | 26 | each damage tick | 627 in 4134 | 0.1379 to 0.1666 | `ok` |
| Lightkeeper (parry) 560835 | 26 | each damage tick | 689 in 4472 | 0.1407 to 0.1685 | `ok` |
| Lightkeeper (burst) 560835 | 26 | each damage tick | 659 in 4472 | 0.1342 to 0.1615 | `ok` |

`questions.md` from this run lists no open check for any of the four: Lightkeeper and Condemnation are `ok` and
Scourgebane's `alert` is a server finding for an implementer, not a player question (its tooltip reading is
already settled; no reading disagreement remains to ask about). `report.md` cross-checks the player reports on
file: the 2026-11-07 report "Zealotry can proc back to back on each damage tick of Blade of Faith" corroborates
Condemnation's settled reading (`ok`); the 2026-11-07 report "Scourgebane does not proc off itself" is
contradicted by the settled reading (`alert`) and is set aside per the owner's ruling that the logs decide. The
isolated-swing log count and the owner ruling of 2026-11-11 later agreed with that report; the Scourgebane row's
`alert` was the round 4 reading's own blindness (523 strikes in 2561 swings is 0.204 per swing).

Measured on 2026-11-11 with one strike per landed swing at most (`most_procs_per_trigger` 1, server without the
chain, `.cache/verify-all/20261111-033743` and `20261111-033923`, simulated clock, 13 of 13 parts each):

| Aura | Run | Procs per one-hit swing (0 / 1) | Swings with a strike | Wilson 99% | Verdict |
|---|---|---|---|---|---|
| Scourgebane 92111 | 1 | 2060 / 488 | 488 in 2548 | 0.1723 to 0.2124 | `ok` |
| Scourgebane 92111 | 2 | 2029 / 519 | 519 in 2548 | 0.1839 to 0.2250 | `ok` |

Zealotry 801450 itself has three independently-coded trigger paths, found while tracing Condemnation's trigger
for this pass: the already-modelled 706325 periodic-tick path and 92108 off-hand-swing path, plus an
Oath: Vindication (805332) ability-cast roll (`AscensionTemplarAbilities.cpp:297`) outside both auras, confirmed
by 1021 archive instances of a logged Vindication cast immediately preceding a Zealotry hit. This third path
already has its own code and is not itself a `procs`/`triggers` entry in this class file; no entry or check is
added for it here. Citation: `2026-11-08, Zealotry 801450 trigger attribution across 16 logs (48473 hits),
Ascension combat log, private archive`.

Two further two-reading disagreements named by this round could not be settled from the archive and stay open in
`owner-decisions.md` instead: Blade Sermon 572548/572554's double-hit rate (`grep` for its name or either spell
id returns zero files across all 186 logs) and Light's Echo 520017/520883's self-chain question and real-play
mismatch (neither rank is ever applied anywhere in the archive). Both entries are unchanged by this pass.

### Nested proc rate (round 6, Blade Sermon)

Owner ruling 2026-11-09 settles Blade Sermon 572548/572554 (`$h` chance to trigger Zealotry 801450 twice): the
chance applies to all three Zealotry sources (periodic tick 706325, off-hand swing 92108, Oath: Vindication
805332), which already reach a single shared helper (`AscensionTemplar.cpp:212-220` `Zealotry()`) with the
reroll unconditional for every caller. No `procs`/`triggers` entry kind in this file can measure this directly:
the reroll's own cast (801450) is the *same spell id* as the hit that triggered it, so no existing metric tells
a first hit from its repeat apart within one sample. A `kind: "proc_rate_delta"` entry (`procs.py`) adds a
with/without-the-aura delta inside one scenario instead of a direct rate:

| Field (beyond the plain `procs` fields above) | Content |
|---|---|
| `kind` | `"proc_rate_delta"` |
| `baseline_co_learn` | the spell(s) that must be learned so the `trigger` produces the `proc_spell` at all, *without* this entry's own `aura` (for Blade Sermon: `[706325]`, Condemnation, the periodic-tick Zealotry source) |
| `delta_attempts` | attempts scheduled per phase; defaults to `trials_needed(chance/100)` (no safety margin), but a delta needs far more than a single-rate `procs` entry at the same chance (see below) and is usually set explicitly |

Each part of the scenario runs two phases over the identical `trigger`/`proc_spell`: a baseline phase with only
`baseline_co_learn` known, then a phase with the entry's own `aura` additionally learned. Both phases measure
the same way a plain `procs` CAST-trigger entry does (`trials_step`, `spell_count_step`); because the main
phase's counters are cumulative since the scenario (not the phase) began, its own trials/events are the
cumulative reading at the end less the baseline phase's own cumulative reading, not the raw end value.

`judge_proc_delta` (`compare.py`) computes `p_baseline = baseline_events / baseline_trials` and `p_main =
events / trials` (after that subtraction) and a two-proportion z: `(p_main - p_baseline) / sqrt(p_main(1 -
p_main)/trials + p_baseline(1 - p_baseline)/baseline_trials)`. The verdict is `ok` when `z >= 2.576` (one-sided
99%, i.e. the with-aura rate is above the baseline rate, not by chance) **and** the measured chance (`p_main /
p_baseline - 1`) lands between 0 and 3x the tooltip chance (a loose sanity envelope, not a precision target).
This is a weaker standard than the `WILSON_RULE` a plain `procs` entry holds itself to: it proves the chance is
positive and roughly the right order of magnitude, not that it sits within +-2.5 points of the tooltip value.
Reaching that tighter standard with this with/without design needs, by the delta method's own variance
(`Var(chance_hat) ~= (Var(p_main)/p_baseline^2 + Var(p_baseline) x (p_main/p_baseline^2)^2)`, both terms O(1/n)),
roughly two orders of magnitude more trials than a direct `procs` rate at the same chance (about 130000 for
Blade Sermon's 10% rank from its ~15% baseline) - out of proportion with a single round, so this kind does not
attempt it.

The z-statistic's own sampling variance is always ~1 regardless of trial count (only its mean shifts with more
trials), so a trial count picked to put the *expected* z just over 2.576 gives a check that is `ok` about half
the time and `alert` the other half - flaky, not wrong. `delta_attempts` should be sized so the expected z clears
the 99% threshold with margin (empirically, 2031 attempts/phase gave z between 1.67 and 3.08 across repeated
runs of Blade Sermon 572554's 10% rank against its ~15% Condemnation baseline; 12000 attempts/phase gave z 5.00
and 5.90 across two repeated runs, reliably `ok`).

Blade Sermon 572554 (10%) carried this check (`baseline_co_learn: [706325]`, `delta_attempts: 12000`, 300 parts)
until claim 135 (2026-11-14): five runs of 24300 ticks per phase read +0.1303, +0.0808, +0.1682, +0.0495 and
+0.0836, each with a standard error of about 0.023 because the measured chance divides by a noisy 15% baseline, so
the z flipped around 2.576. Both ranks are now plain proc entries on the Vindication route (trigger 573324, the
801450 casts less the Vindication casts, one roll per trial), and 572554 is a `band: true` entry (ADR 0646) that
needs `band_trials_needed(0.10)` = 5973 trials, scheduled as 8960 attempts in 30 parts. The kind stays available
for a nested chance with no direct trial.
The off-hand-swing (92108) and Oath: Vindication (805332) sources named by the same ruling are not independently
measurable by this harness for reasons already on their own entries (92108: no `CanDualWield` path for Templar;
805332/504107: no fixture to co-learn the Oath aura before a roll that depends on it) - not a gap this round
introduces, and out of scope for a `baseline_co_learn` fixture to close.

### Minion procs (ADR 0340, ADR 0343)

A `procs` entry may take the minion trigger action of
[trigger entries](trigger-entries.md#minion-trigger-entries-adr-0340-adr-0342-adr-0343) with a `trial_metric` of
`pet_melee_crits` or `owned_creature_damage_count`; the minion is raised before the passive is learned. `event_actor: "minion"` reads the proc spell cast by the minion; `aura_on_minion` reads a summons-only
passive on the minion. `presence_read: {"entry", "spell"}` (ADR 1520, provisional) replaces that read, with
`aura_on_minion` on a minion trigger only, by `owned_creature_count` of `entry` holding `spell` cast by the caster at
the end of each part: the minion aura that runs the proc when the passive itself never reaches a summon outside
`m_Controlled` (Hellfire Reprimand 706565: Hellfire Imp 50301 holding 800443); a part without it is not counted.
`baseline: true` swings the minion before the learn for `max(20, ceil(log 0.01 / log(1 -
p)))` attempts at the stated chance `p` (90 at 5%, 44 at 10%, 21 at 20%): any event there is an alert, and those
trials and events are left out of the rate. Minion entries are keyed by their summon spell, so two rigs of one aura
keep separate labels (`<aura> proc_rate <proc spell> <summon>`). `extra_dummies` places more dummies at the given
distances from the caster and reads the proc spell on every dummy, with `events_per_proc` the targets per proc.

Minion rig options of the proc_rate kind only (ADR 1563-1566, provisional numbers; the trigger kinds refuse them):

- `caster_auras` (`[{"spell", "stacks", "source"}]`, with `minion_aura_refresh_ms`) sets each aura on the caster by
  harness `set_aura` at that stack count before the attack and again before every refresh window, in the baseline
  and the measured arm, for a roll the server gates on the owner's own state (Combat Crafter 807499: Mechsuit 801384
  and Scrap 801816 at 100, refreshed every 10 s against the suit's drain).
- `minion_lifetime_ms` (with `minion_lifetime_source`) sizes the parts so that the baseline arm, the attempts, the
  drain and the reads end 5000 ms before the summoned minion expires (Sentry Turret 50046: 300000 ms), where a part
  of the full budget would lose the minion before its reads.
- `event_metric: "owned_creature_total_cast_count"` with `event_actor: "minion"` reads the proc spell's casts by
  every owned creature of the entry, cumulative and triggered casts included: for a triggered proc spell without a
  `SpellVisual`, which sends no `SMSG_SPELL_GO` and so never reaches `spell_go_count` (`Spell::IsNeedSendToClient`;
  I'm The Creator Now 503549, Graftbolts 808008).
- `event_minion` (`{"spell", "entry", "source", "learn" (optional)}`) on a `cast` trigger with `event_actor:
  "minion"`: the owned creature `entry` is raised once by `spell` before the baseline arm and the learn (the minion
  trigger's setup steps and `SETUP` assert), and the events are read on that creature while the caster's casts stay
  the trials (Graftbolts 560785: effective Repair Shot heals on the ally, Graftbolts 808008 cast by ZIGGI-6K 500481).

`energize_amounts` (`{"power", "expected" or "percent_of_max", "source"}`) adds a `proc_energize_amount <power>`
expectation per power: the summed `spell_energize_total` of the proc spell must equal its count times the stated
amount, or times `floor(max_power x percent_of_max / 100)` read in the same part (Overwhelming Force 531128: 20
Runic Power and 2% of maximum mana). `"recipient": "pet"` (ADR 1600, provisional) reads the energize logs whose caster
is the current pet (`pet: true`) and its maximum as `pet_max_power` (Graftbolts 560785: ZIGGI-6K casts 808008 on
itself, 15% of its maximum mana).

`band: true` (ADR 0346) sizes the trials so the 99% half-width is half the G-19 band (the larger of 5% of the chance
and 2 points) and judges the Wilson interval inside the band: `ok` inside, `alert` when it excludes the chance,
`measured` (effect present, interval stated, not final) otherwise. A minion proc may count the proc spell's casts
(`event_metric: "spell_go_count"`, `event_actor: "minion"`) when a hit can be fully resisted, and
`trial_excluded_spells` (with `trial_excluded_reason`) removes the minion's hits of those spells from the trials,
for hits the event script cannot roll on (Plague Horde's Zombie Plague 504022, cast inside its own handler).

`residual_target` (a per-pair false-alert probability, with `min_detectable` in percentage points, on a `band` entry;
ADR 0781) judges each run's pooled Wilson interval at confidence `1 - residual_target / 2` instead of 99% and the
between-part interval. It needs `band + 2 x half-width <= min_detectable` at that confidence, so a server off the
chance by `min_detectable` cannot pass; `min_detectable` lies at or beyond the band (D-198). Generate fails when the
scheduled attempts are short ("under-sized: needs N attempts"; raise `min_parts`), and the judge refuses fewer trials
than the sizing needs. The verdict row states the confidence, the trials and "a deviation of D points from the chance
rejected with probability >= X", with X and the per-pair false alert computed by the tool from the normal
approximation at the measured trials. Wilson coverage is nominal, not exact: the stated probabilities are
approximate (close at the thousands of trials these entries use). Shadow Rage 804192: 0.001 per pair, 5 points,
110 parts.

`sized_attempts` (ADR 1254) writes the attempts a `residual_target` needs when they exceed the band sizing; it is
refused below that default or without `residual_target`. The parts come from the scenario budget as usual. Chaotic
681376: 13377 attempts for `min_detectable` 4.

### Aura stack events (ADR 1254)

`event_metric: "aura_stacks"` on a cast trigger counts changes of a stack aura (`stack_aura`) that no spell cast marks.
`attempt_auras` sets it to `stack_set` before each cast (a precondition fixture, named in its `source`);
`stack_per_cast` is the signed change a completed cast makes without a proc, from the server's resource rules. The
stacks are read after each cast and after the drain (reset before it); events = sum of the reads - `stack_set` x
windows - `stack_per_cast` x completed casts, `events_per_proc` per proc. The `baseline` arm is required and must read
no event. Azzinoth's Battery 705137 (2, -2, 2 per proc), Illidari Magi 560639 (1, +1, 1 per proc).

On an `avoided` trigger (ADR 1261, provisional) `stack_per_cast` must be 0 and `stack_cap` names the aura's stack cap
(its `StackAmount`): `attempt_auras` sets the aura before every swing interval, the stacks are read after every
interval and after the drain, and the baseline swing intervals read the same way. A read at `stack_cap` makes the part
`unmeasured` (a capped gain is not read); it never passes. Demonic Fortitude 805245 (0, 0, cap 6, 1 per proc, Demonic
Will 800209 held as its condition).

On a `taken_hit` trigger (ADR 1279, provisional) the same constraints hold (`stack_per_cast` 0, a whole `stack_cap`
above `stack_set`): `attempt_auras` sets the aura before every strike of the striker, the stacks are read after every
strike interval and after the drain, the baseline strikes before the passive is learned read the same way, and the
trials stay the striker's landed hits on the caster. A read at `stack_cap` voids the part. Demonic Fortitude 805245
damage taken leg (0, 0, cap 6, 1 per proc, Light of the Naaru 41394 from creature 36, Demonic Will 800209 held).

### Summon procs (ADR 0351)

A proc whose event is a creature the code spawns directly (no spell event; Unrelenting Army 705747/707880, Muck
Summoner 806086) counts it with `event_metric: "owned_creature_summon_count"` and `event_entry`, the creature entry:
the harness's running count of creatures of that entry that entered the world with the player as owner, summoner or
creator. It takes a `cast` or `attack` trigger (with no `event_actor` or `extra_event_terms`); `events_per_proc` is
the creatures per proc (2 Rotlings, 1 Scarab on Spider Lord 704264 melee auto attacks). `baseline: true` on a cast
trigger casts the trigger `max(20, ceil(log 0.01 / log(1 - p)))` times before the passive is learned (part 1 only):
any summon there is an alert. `trials_per_attempt` divides the scheduled casts when each cast yields several trials
(Harvest Plague's leech ticks: two per attempt, since aura 53 now counts in the tick spacing like aura 3).
`min_parts` splits a proc into at least that many parts of the same attempts per part, adding attempts (the
between-part t interval needs 10 parts, ADR 0647).

When the trigger spell summons the same creature by itself (Unleash the Hounds 807933 summons two Lesser Shadow
Hounds 50224; Kennel Master 706365/707891 adds a third at its chance), `events_baseline_per_attempt: N` (ADR 0960,
provisional) subtracts N per completed cast from every part's events. It needs `baseline: true` and
`trial_casts: true`, and no `trial_readings` or `events_exclude_trigger_casts`; such an entry may use a non-hostile
cast trigger (cast with the dummy selected). The baseline arm must read exactly N per completed cast: a missing or
empty arm is `unmeasured`, another count is an alert, and a part with fewer than N per cast after the learn alerts.

### Chance modifiers learned with the aura (ADR 0586)

`chance_modifiers` lists `[spell, token]` pairs of spells that raise the aura's roll: each spell is learned right
after the aura (never in the baseline), and the expected chance is the aura's own chance plus the modifier's tooltip
percent `token`. The token must be a flat `SPELLMOD_CHANCE_OF_SUCCESS` modifier (aura 107, MiscValue 18) in the
server DBC set, or generation refuses the entry. The label and the scenario keys gain ` with <spell>` per modifier, so
the plain entry of the same aura keeps its label; `compare` reads the modifier's token again from the tooltip and adds
it to the chance it judges. Necromancer: Refreshing Chill 300940 ($h = 20) with Frigid Winds 504357 ($s1 = 5),
judged at 25% in the 23-27% band (claim 83.0, pooled like 92122).

A modifier whose own tooltip shows no such token (an empty Description) may name a reference token
`$<modifier>s<n>` that the aura's own tooltip shows (ADR 0715): the points are read there, the effect is `<n> - 1` of the
modifier spell (still a flat `SPELLMOD_CHANCE_OF_SUCCESS`), and the model's `chance_modifier_tooltips` maps the
modifier to the aura, so `compare` reads the token again from the aura's tooltip. A modifier that is an aura held
while active (not a learned passive) also needs `attempt_auras`. Witch Hunter: Flames of the Sinned 560207 with
Flames of Sin 803422 (`$803422s3` = 10, judged at 35%, claim 97.0; 803422 set before every Smite Evil cast).

A modifier may instead be a triple `[spell, points_spell, effect]` (ADR 1612, provisional) when no tooltip token
states its points: the points are Effect[`effect`] of `points_spell` in the server DBC set (BasePoints + DieSides,
refused with per-level points or dice), which must be a flat `SPELLMOD_CHANCE_OF_SUCCESS` modifier. `spell` is held
when a caster `attempt_auras` fixture sets it (no learn step; the points count once per held stack, 1 to the spell's
StackAmount) and learned with the aura otherwise. The model lists the triples under `chance_modifier_points` (spell,
points spell, effect, stacks, held, points); `compare` reads the effect's points again from the DBC and alerts when
the effect is no longer a chance modifier. Pairs and triples may be mixed; an entry with pairs only is unchanged.
Runemaster: Fire Engraving 653211 with Burned Etching 500476 learned and 500475 Effect[1] (+5): 30 -> 35; Earth
Engraving 653219 with Earthen Fists 806982 held at one stack and its Effect[1] (+10): 15 -> 25.

A dummy effect read while another aura is held is the object `{"spell", "points_spell", "effect", "while_held"}`
(ADR 1630, provisional): the points are Effect[`effect`] of `points_spell` as for a triple, but that effect must be
aura 4 (SPELL_AURA_DUMMY, a script reads it), and `while_held` must be held by a caster `attempt_auras` fixture. The
model item gains `while_held`; `compare` alerts when the effect is no longer aura 4. Runemaster: Fire Engraving
653211 with Air Engraving 653223 held and Expansive Engraver 807496 Effect[0] (+30): 30 -> 60 (claim 403).

The aura chance plus the modifiers is capped at 100 (ADR 1629, provisional), in `proc_chance` and in `compare`, as
the per-stack form already did. A 100% chance is sized so that an all-fired run's Wilson interval clears the band edge
(`certain_trials`: 127 trials at the 99% z, 231 at the residual z of target 0.001); the band then judges it as any
banded rate (an interval inside 95-105% is `ok`).
Runemaster: Fire Engraving 653211 with Zenith 712389 held (Effect[0] +100): 30 -> 100 (claim 81).

### A chance modifier cast for real (ADR 1486, provisional)

`modifier_casts` (`{"spell", "power", "source"}`, a `cast` trigger without `critical_trials`) names one of the
entry's `chance_modifiers` that is an active spell with a duration, held while active: harness `set_aura` of it would
set the subject itself (guide 3.4). The modifier is still learned with the aura (never in the baseline); before the
first attempt of every part and again before each block of attempts its duration covers (duration less 1500 ms less
its cast wait, divided by the attempt spacing) it is cast for real at the caster: cooldown reset, `power` of its own
power type, its CasterAuraSpell set as for any cast. After every block an assert reads its aura on the caster
(`aura_stacks` at least 1), so a modifier that drops before the block ends fails the run. The plan budgets the casts.
Venomancer: Blight Venom 805776 with Noxious Empowerment 804964 (`$s1` = 50, flat SPELLMOD_CHANCE_OF_SUCCESS on
SpellFamilyFlags[2] of the Venoms, judged at 30 + 50 = 80%; claim 436.0).

### A held cast and crit-free swings of an attack proc (ADR 1485, provisional)

`held_casts` (a list of `{"spell", "power", "source"}`, `attack` trigger only, never the proc aura) learns each spell
and casts it for real at the caster before the swings of every part, before the baseline swings in part 1, so the
baseline (the proc aura unlearned) and the treatment both hold the condition the tooltip names ("While Blight Venom is
active"). With it an attack trigger may run the attack baseline without `cast_self_buff`. After every swing block an
assert reads each held aura on the caster (`aura_stacks` at least 1).

`uncritical_swings` (`{"source"}`, `attack` trigger without `most_procs_per_trigger`) sets 34640 with effects 0 and 1
at -100000 (the `critical_trials` suppression) before the swings and again every 6000 ms of swinging (34640 lasts
8000 ms), and asserts after every swing block that no landed swing was critical (`melee_damage_count`, `critical`
true, at most 0), for a handler whose critical branch skips the roll. The source cites that branch.

Venomancer: Vulnerability 574354 (`$h` = 10, both daggers, Blight Venom 805776 held, crits removed: a critical
auto attack applies 805896 without the roll, AscensionVenomancerEvents.cpp:85-86, 195-196; claim 132.0).

### Off-hand trials of an attack proc (ADR 0718)

`trial_hand: 1` on an `attack` proc without `most_procs_per_trigger` counts the trials and attempts on the off hand
(`melee_damage_count` and `melee_attack_count` hand 1) and spaces the swings by the off-hand weapon's speed, read from
the entry's weapon set (an off hand is required). Main-hand swings still happen but are not trials, so the proc's
handler must accept off-hand swings only. Absent or `0`, the main hand stays the trial hand. Witch Hunter: Brushin'
Off The Dusk 681329 (10%) and 681488 (20%), each proc counted by its single Replenishment 1257670 cast (claims 214.0,
228.0).

### Both-hand trials of an attack proc (ADR 1197)

`trial_hand: "both"` on an `attack` proc without `most_procs_per_trigger` counts the trials and attempts of both hands
together (`melee_damage_count` and `melee_attack_count` with no hand, the harness's sum of both) and spaces the plan
by the combined swing rate, `main * off // (main + off)`, the off hand read from the entry's weapon set (required). It
is the trial for a handler that rolls on every auto attack, either hand: Sun Cleric Sunsworn 802935 with two
2529 swords.

### Avoided-swing trials (ADR 0900)

`{"action": "avoided", "striker_entry": <entry>, "swing_ms": <ms>, "dodge": <pct>, "parry": <pct>, "strikers": <n>}`
(opt-in; `strikers` 1 to 10, default 1; `dodge + parry` must be 100; `"striker_auras": [<spell>, ...]` optional).
`strikers` aggressive stationary creatures (`striker`, `striker_2`, ...) melee the caster, each given the
`striker_auras` first (harness `set_aura` on the striker): `stationary` alone did not keep several strikers in front
of the caster, where a player cannot dodge or parry, so the Witch Hunter entries root them with Self Root Forever (No
Visual) 42716 and hasten them with Molten 62531 and Enrage 2116852 (Templar ADR 0161 fixtures), with a 500 ms
`swing_ms`. Each striker is engaged once by a caster auto attack, then
`stop_attack`, all before the aura is learned, so a proc that also rolls on the caster's own auto attacks never
rolls on them with the aura. Before every engage and every `swing_ms` attempt the caster's health is set to full and
its dodge and parry to the stated percentages (`set_combat_avoidance`), so no swing lands. The dodged
(`melee_attacks_taken` victim state 2) and parried (state 3) swings are summed into one reading; the swings up to
the learn are a held baseline in every part (no event allowed), and with `baseline` part 1 also runs baseline swing
intervals before the learn. After the window the caster's own auto attacks and the landed (state 1) or fully
blocked (state 5) swings since the engage must be 0: these asserts come before the reads, so a second trigger
source fails the part instead of being judged. Trials per attempt are the striker count; `trials_per_attempt`,
`trial_readings` and an internal cooldown are refused. The label is `<aura> proc_rate avoided` and the key ends in
`avoided`; an avoided entry does not rename a sibling entry of the same aura.

`count_misses: true` in the trigger (ADR 1210, provisional; mentor D-175) adds the swings that missed the caster (`melee_missed_taken`, read beside the dodged and parried swings and held in the baseline) to the trials, for a handler that rolls on a miss as well. Each counted part must then read as many attacks taken (`melee_attacks_taken`) as dodged, parried and missed swings, the guards having ruled out landed and blocked ones; otherwise the rate is `unmeasured` (void). Absent, the trials are the dodged and parried swings only.

`block: true` in the trigger (ADR 1510, provisional) makes blocked swings the trials, for a handler that rolls on a block. `dodge` and `parry` must be 0; `count_misses` and `miss_exclusion` are refused. Before every engage and swing interval `set_combat_avoidance` also sets the caster's block chance to 100%, so every swing that does not miss is blocked. The trials are `melee_blocks_taken_count` with `block_kind` `all`: full blocks (victim state 5) and partial blocks (a landed swing with a blocked amount) alike. The guards hold the dodged (state 2) and parried (state 3) swings and the caster's own auto attacks at 0 since the engage; the missed swings are read for an attack balance only (attacks taken must equal blocked plus missed swings, otherwise the part is `unmeasured`). The label ends in `avoided blocked` (`92104 proc_rate avoided blocked`), so a dodge and parry entry of the same aura keeps its label. An internal cooldown stays refused, as for every avoided trigger. Absent, nothing changes.

`striker_spell_trials: {"spell": <spell>, "source": "..."}` on an avoided entry (ADR 1519, provisional; mentor M-8-D2) adds every striker's hits of `spell` at the caster to the trials, for a striker spell that rolls the same handler outside the swing packets (Fierce Blow 975011, `CoA.FierceBlow`, which replaces a striker swing every 6-9.5 s and cannot be dodged or parried). Each striker's `spell_log_count` of the spell at the caster is read after the held baseline (before the learn) and at the end of the part, added to the reading's trials and its baseline subtracted like the swings. With `block: true` no added hit may deal unblocked damage (ADR 1524, provisional; mentor M-9-A1, superseding ADR 1519's guard): `spell_damage_count` of the spell from the strikers' entry (`caster_entry`) with `blocked: false` must read 0, otherwise the rate is `unmeasured`. A full block logs no damage event and a partial block a damage event with `blocked` set; both are successful blocks and count as trials. The key is refused on a block entry whose caster fixtures (the aura, `attempt_auras`, the trigger's `learn`, `chance_modifiers`) hold an absorb aura (69 or 97), since a fully absorbed unblocked hit would also log no damage. Without `block` every log is a trial (a "when attacked" handler that rolls on a landed hit). Refused off an avoided trigger, with stack events or without a `source`. The internal cooldown stays refused, so an ICD entry gets no added trials. Absent, nothing changes.

`learn: [<spell>, ...]` in the trigger (ADR 1261, provisional) lists precondition spells the caster learns before the engage in every part, for an avoidance the reference character lacks (Vengeance Is Mine 804822: Nether Disciple 560576 lets the caster parry, so a parry 100 entry reads the parry leg). The spells must be distinct positive ids other than the passive. An entry with a learn list is its own roll: its label ends in `learn <spell>` (`804822 proc_rate avoided learn 560576`) and it does not rename the entry without one. Absent, nothing changes.

`miss_exclusion: {"min_share": s}` (ADR 1229, provisional; mentor D-252, D-253) needs `count_misses`. It reads the miss share m of the counted parts: under `s` the rate is `unmeasured`, otherwise expected x (1 - m), the rate of a server that ignores misses, must lie below the Wilson interval or the verdict is `alert`. Absent, nothing changes.

`pause_before_reads: true` in the trigger (ADR 1315, provisional) pauses every striker with Stun aura `56` (3000 ms, same pattern as ADR 1303) before reading baseline counters, keeps strikers paused across learning the passive, unpauses (`stacks: 0`) at the start of the main swing window, and pauses them again after the final drain before guard, trial, attempt and event reads. Because the harness runs one step per world tick, pausing freezes all melee counters so `melee_attacks_taken` matches `dodged + parried + missed` atomically without weakening the ADR 1210 attack-balance void rule. The option requires instant/synchronous procs (pausing runs after `drain`, leaving no post-pause drain for missile or delayed procs) and is rejected at generate time when combined with `event_metric: "aura_stacks"` (`counts_stacks`, whose drain reads run before the pause). Absent or `false`, nothing changes.

### Caster streams (ADR 1048, provisional)

A cast-trigger entry at the dummy may set `streams` (default 1) with an `isolation` (`reach_yd`, `source`, optional
`wards`), as the chance rate kinds do (`docs/kinds/flat_chance_rate.md`): stream k is `casterk` and `dummyk` on one
flat 100 yd line at the Shimmering Flats, every step of the part copied per stream and every read suffixed with its
stream (` s0` to ` sN-1`). The plan, its parts and `scheduled_attempts` are unchanged; each stream makes ceil(attempts
per part / streams) attempts and ceil(baseline attempts / streams) baseline attempts, and the model's `part_attempts`
and baseline `attempts` count all streams. The judge is unchanged: it first reads the isolation bounds (a cross-stream
damage read alerts, a placement breach is `unmeasured`), then sums every listed read over the streams per part
(`summed_labels`, `compare.stream_summed`). An entry with charges, extra dummies, minion events, excluded trial spells
or another trigger is refused with streams.

### Echo casts left out of the critical trials (ADR 1616, provisional)

`critical_trials` may add `exclude_spells`, a non-empty list of spells other than the trigger, each named once, whose
casts cast the trigger again (Primordial Echoes 705572: each proc casts 547525, whose delayed trigger effect casts
Primordial Blast 502827 500 ms later as a triggered cast). Such an echo is a critical landed hit of the trigger that
the harness cannot tell from a direct one, and it is not a trial. Every part then reads `spell_cast_count` of each
listed spell (`<aura> proc critical excluded casts <spell>`), and the model's `critical_exclusions` holds the casts
label of the trigger (the attempts read), the number of direct cast steps of the trigger in the part (baseline and
control casts included) and the excluded labels. The judge takes the echoes as the trigger casts less the completed
direct casts (the direct cast steps less the refused casts the run reports, as `exclude_trigger_casts` does) and
subtracts them from the part's trials; a part whose echoes are negative or exceed the casts of the listed spells is
not counted (`the extra casts are not the excluded echoes`). The explanation states the echo casts removed. Refused
with streams; without the list nothing changes.

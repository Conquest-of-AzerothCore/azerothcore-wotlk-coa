# Aura keep rate (`behaviour_metric_delta`, `kind: "aura_keep_rate"`, ADR 0672, provisional)

The chance that a consumable aura survives the cast that consumes it. `aura` is set on the caster by harness
`set_aura` (a precondition fixture) before every cast and read on the caster after it (`aura`), with the cast's
`cast_failure` beside it; a failed cast is no trial. Control: `control_trials` casts of `control_spell`, outside the
consumer's class mask, with `control_auras` set before each (a cost fixture), must keep the aura every time.
Treatment: `trials` casts of `consumer` keep it with `chance_pct`. `learn` spells are learned first; `off_hand_item`
(an entry of the class file's `off_hand_weapons`) is equipped for a consumer that needs an off-hand weapon. `parts`
copies are pooled; the kept share is judged as a proc rate (Wilson 99% interval inside the G-20 band of
`chance_pct`), below `procs.band_trials_needed` as G-20 step 1 (`insufficient_trials`, interval stated). The contract
states the casts, the band's need and, when sized, the residual failure probability of a conformant server per run.

`aura_stacks` (default 1, ADR 1278) sets `aura` at that many stacks before every cast of both arms, for a consumer
that costs more than one stack (a consumer's `CasterAuraSpell` is already set by its cast step). Felsworn: Infernal
Doom 804219 "Ruin now has a $s1% chance not to consume Felfury" (Felfury 800058 at 2 stacks before every Ruin 501298,
control Twin Slice 801901).

`treatment_setup_casts` (distinct spell ids, ADR 1412, provisional) is a condition the treatment needs on the caster,
cast for real and never set by a fixture. The spells are learned; the treatment arm casts them at the caster (cooldown
reset by the harness first, then the global cooldown waited) before its first trial and again before any trial that
would end later than 500 ms before the shortest of their DBC durations. Each treatment trial reads them on the caster
right before its own `aura` fixture (`<prefix> treatment <n> setup <spell>`); a trial without one is no trial (counted
as `setup_absent`). The control is then the consumer itself without them (`control_spell` must equal `consumer`) and
must keep the aura in no cast (any kept control cast alerts); without the field the control rule above is unchanged.
Reaper: Harvest Time 803995 "gives your spells that require Soul Infusion a $s2% to not consume the effect" (claim
299, mentor M-r6-9 b): Soul Infusion 803031 is the fixture aura, Doomrend 567532 (`CasterAuraSpell` 803031) the
consumer, the roll `abs(803995 Effect[1])` = 50% (`HarvestTimePreserves`, AscensionCompat.cpp:3920-3931).

`taken_hit_consumer` (`{"striker_entry", "spell", "interval_ms"}`, interval at least 500 ms, ADR 1418, provisional)
makes the consuming event a hit taken: a stationary passive `striker` creature of that entry casts `spell` at the caster
in every trial, after the caster's health fixture (full, 10000) and the aura refill (one stack: `aura_stacks` must be
1, so a consumed stack reads the aura absent). The refill removes the aura and sets it again (ADR 1422), so every trial
starts the aura's full duration and no read falls on its expiry (a running 20 s Tormented Souls expired at every 20th
1000 ms trial). `striker_untriggered: true` (ADR 1422, opt-in) casts every strike with `"triggered": false`
(TRIGGERED_NONE): the default triggered strike carries TRIGGERED_DISALLOW_PROC_EVENTS, and Aura::GetProcEffectMask
refuses a proc from a triggered spell unless the aura has SPELL_ATTR3_CAN_PROC_FROM_PROCS or `spell_proc`
PROC_ATTR_TRIGGERED_CAN_PROC (SpellAuras.cpp:2250-2256), which Tormented Souls 500481 lacks. `aura` is read `interval_ms` later beside the cumulative landed hits of
`spell` on the caster from the striker (`<prefix> <arm> <n> landed`, with a `0` read before each arm); a trial whose
strike did not land exactly once is no trial (counted as failed). `consumer` and `control_spell` both name the strike.
The control arm strikes before `spell` (the entry's passive) is learned, so `learn` must not list it; the passive is
learned between the arms, and no control trial may keep the aura (any kept control trial alerts). Refused with
`treatment_setup_casts` or `off_hand_item`. Reaper: Harnessed Life 705406 "$s1% chance to not consume a stack from
damage taken" (claim 192, mentor M-r9-5b): Tormented Souls 500481's taken-damage proc both heals (500482) and removes a
stack (AscensionReaperTormentedSouls.cpp:86-94); 705406's SPELLMOD_CHANCE_OF_SUCCESS -25 leaves that proc at 75%.

No server mutant reaches the rate: the roll is a script constant (`roll_chance_i`), which no spell modifier changes;
the seeded tests alert on a consumed control and on a rate far off the band.

Witch Hunter: Lightbringer 680538 "This effect has a 25% chance to not be consumed by Purifier's Edge" (680539,
Purifier's Edge 802434, control Fiery Judgement 803369).

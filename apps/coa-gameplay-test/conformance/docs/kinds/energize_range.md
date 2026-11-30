# Energize range (`behaviour_metric_delta`, `kind: "energize_range"`, ADR 0549)

`cast_spell` is cast `casts` times at the dummy (`caster_auras` and `target_auras` set before each cast, Runic Power set
to 0); the cumulative `energize_spell` energize total and count are read every 250 ms (`polls_per_cast` reads per
cast). An interval whose count rose by exactly one gives that event's amount; at least `minimum_events` such amounts
must be read, all inside `low`..`high`, with both ends seen. Soulfreeze 801724: 800344 rolls 30..80 per tick, 160 casts,
384 events.

`learn` (optional, a list of spells) is learned right after `cast_spell`, before the start read (Necromancer ADR
0057). Swarmer 704528: the same Crypt Swarm 501886 casts read 50..100 with the talent (`energize_range`) and 30..80
without it (`energize_control`), 80 casts, 384 events.

`bound` (optional, ADR 1396) judges one end only, for a claim whose shifted roll overlaps the unshifted one:
`"low"` states `low` alone (no `high`) and every single-event amount must be at least `low`; `"high"` states `high`
alone and every amount must be at most `high`. No end of the roll needs to be seen; any amount beyond the bound
alerts, fewer than `minimum_events` amounts leave it unmeasured. Choose `minimum_events` from the share `p` of the
other arm's roll that also meets the bound: `p^minimum_events` <= 0.001. Backswing 706790 (+50 on Energize Runic
Power 355461, rolls 70..130): a treatment entry with `learn` and `bound: "low"`, `low` 120, and a control entry
without it, `bound: "high"`, `high` 130; each roll meets the other's bound on 11 of 61 values, so 5 events leave
(11/61)^5 < 0.001.

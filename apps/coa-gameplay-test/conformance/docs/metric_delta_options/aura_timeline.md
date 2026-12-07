# Aura timeline (`metric_delta` `aura_timeline`, ADR 1580, provisional)

`aura_timeline` is `{"aura": spell, "holder": unit, "judge": "cap" | "expiry" | "gain", "source": text}` with
`"cap": N` (at least 2) for the cap judge, `"window": [low, high]` (ms) and an optional `"stop_aura": spell` for the
expiry judge, or `"amount": N` (positive) and an optional `"ignore_steps": [step, ...]` (distinct, non-zero, without
the amount) for the gain judge (ADR 1605, provisional). The holder is the measured unit, the caster, the dummy or
the entry's `bind_owned` creature (ADR 1581); the entry keeps the dummy's entry (no `target_entry`) and opens no other
timeline (`game_time`, `apply_stamp`).

At the start of the after phase, after its phase auras, the harness `encounter_start` step opens an encounter
timeline on the dummy entry, or on the `bind_owned` creature's entry when the entry has no dummy (ADR 1581). It records every application of the aura (`aura_applied`, each new aura, added stack and
refresh, with the stack count) and every removal (`aura_removed`, with the native `AuraRemoveMode`) on the holder, in
game time; `compare` reads the run's recorded timeline (`result.json` `timeline`).

- `cap`: the recorded stack counts stay at or below N (above alerts), reach N, and at least one application at N
  follows another at N without a removal between, so a further application left the stacks at N. Otherwise the
  reading is `unmeasured`.
- `expiry`: each removal by expiry (`AURA_REMOVE_BY_EXPIRE`, 4) lies `low..high` ms after the last application before
  it (one outside alerts). No expiry is `unmeasured`. `stop_aura` is set on the holder right after the after phase's
  trigger (the harness `set_aura` step, caster the player), so a summon that would keep applying the aura stops (a
  pacify aura on a turret) and its last application expires inside the reading's wait.
- `gain`: the timeline's `aura_stack` events (each change of the stack count through `Aura::SetStackAmount`, with the
  count before and after; core hook `OnAuraStackAmountChange`, ADR 1605) give the steps of the aura on the holder.
  Every step that is not in `ignore_steps` equals `amount` (one other alerts). No judged step is `unmeasured`.
  Applications and removals are not steps, so the fixture that sets the stacks before the opening is not judged.

The option keeps an `alert` or `unmeasured` base verdict. The timeline is process global, so the scenario runs
exclusive in a batch. Rolls it cannot force are driven to a stated residual: the entry's `source` states the chance
that the window holds no qualifying event.

Named points: `phase_steps` and `attack_phase_steps` (the opening), `after_trigger_steps` (the stop aura), `fixtures`
(the contract), `model`, `verdict`.

Tinker: Turret Upgrade Z-15 524979 `z15_cap` (573269 on the bound Sentry Turret, cap 5, with Molten Grenade Turret
706692 set so that each shot rolls four times) and `z15_lasts` (573269, 8000 ms after its last application, the turret
pacified by Pacified 7056 after the swings).

Combat Crafter 807499 `scrap_grant` (ADR 1605): Scrap 801816 on the caster, each step other than the Mechsuit
drain's -1 is +5 (the grant 707579, MiscValue 5); Scrap starts at 80 in the suit with Molten Grenade Turret 706692 on
the bound Sentry Turret.

Graftbolts 808008 `graftbolts_cap` (ADR 1581): 808008 on the bound ZIGGI-6K, cap 3, with 18 Med Packs on six injured
allies (108 periodic heals, each a 25% roll); the timeline opens on ZIGGI's entry.

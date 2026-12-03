# ADR 1519 — An avoided proc can count a striker spell as trials

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-8-D2 / M-8-F1 item 2 (tool item T7); shared tool change under O-12
- **Extends:** ADR 0900 (avoided-swing trials), ADR 1510 (`block: true`)

## Context

- `CoA.FierceBlow.Enable = 1` gives every hostile creature fighting a player Fierce Blow 975011 every 6-9.5 s, in
  place of its next swing (`CoAFierceBlow.cpp`). It cannot be dodged or parried and sends no
  `SMSG_ATTACKERSTATEUPDATE`, so the avoided trials (swing packets) never count it.
- With block 100% a Fierce Blow is fully blocked (spell damage 0) and rolls a block handler. Lot D4 measured 801065
  "blocked swings" at 0.32 for 0.30; the extra events scale with striker-seconds, 77 casts of 975011 in 200 s for 3
  strikers, and Demon King 560546 (100%) reads +9-10% casts over the blocked swing packets.
- M-8-D2: a blocked Fierce Blow is a successful block by the tooltip's words, so the server is right to roll on it and
  the tool undercounts trials. Turning Fierce Blow off for proves (option A) is rejected: it changes every class's
  world and the measured trials would differ from play.

## Considered options

1. `CoA.FierceBlow.Enable = 0` in the prove configuration (rejected by M-8-D2).
2. An opt-in entry key that adds the strikers' hits of a named spell to the trials, with a full-block guard on block
   entries. Chosen.

## Decision

- `striker_spell_trials: {"spell", "source"}` on an avoided entry reads each striker's `spell_log_count` of the spell
  at the caster after the held baseline and at the end of the part. The final logs join the trials of the reading;
  the held logs are subtracted like the held swings.
- With `block: true` every added hit must be a fully blocked damage event: `spell_damage_count` of the spell from the
  strikers' entry equals the logs and `spell_damage_max` is 0. Otherwise the rate is `unmeasured`, so an unblocked or
  partly blocked hit never counts as a block trial.
- Without `block` every log is a trial ("when attacked" handlers that roll on a landed hit, claim 89).
- Refused off an avoided trigger, with stack events, or without a `source`.
- Internal cooldown entries stay refused on the avoided trigger (`attempt_interval` raises `Unmodelled`): that model
  has no time for the Fierce Blow attempts, so 4 / 5 (92104, 3 s) and 135 / 136 (704971, 5 s) get no added trials and
  are not sized or judged with an inflated count (M-8-D2 stop rule).

## Consequences

- Lot E5a can prove 263 (801065 block part) and 89 (573034) with the key. The 4 / 5 and 135 / 136 interval entries
  wait on an internal cooldown model for avoided triggers.
- Entries without the key generate and judge as before; no finished class sets it, so finished classes regenerate
  byte-identical (snapshot suites). Their block or "when attacked" entries may carry the same inflation (observation,
  M-8-D2, not changed).
- Tests: `test_striker_spell_trials.py` (logs per striker in both arms, the guard reads on block entries only, no read
  without the key, refusals; an ok verdict with the blocked hits added, the same run without the key alerts at the
  inflated rate, a mutant that procs more often alerts, an unblocked or damaging hit leaves the rate `unmeasured`).

# ADR 1531 — A taken-hit proc can judge its internal cooldown by volleys

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor rulings M-10-B3 and M-10-C3 item 3 (tool item T9-3); shared tool change
  under O-12
- **Extends:** ADR 0710 (`taken_hit` trigger), ADR 1525 (`taken_hit` `block: true`)

## Context

- Claims 5 ("Can only occur once every 3 sec", Defiance 92104) and 136 ("... 5 sec", 704971) need the internal
  cooldown itself. The block entries of lot E6c space every strike beyond the cooldown, so they prove the chance but
  never meet the timer (Q-e6c-1).
- `Chance(player, id, cooldown)` checks the script's timer, rolls `ProcChance`, and schedules the timer only on a
  success (`AscensionXoroth.cpp:155-164`), so strikes that land together after an event are refused at once. The
  existing cooldown kinds force the roll with a spell modifier mutant, which this roll does not read (ADR 0588).

## Considered options

1. Three strikes at gaps inside and beyond the cooldown with the chance forced: nothing forces this roll.
2. Volleys of strikes that land together, spaced beyond the cooldown, judged by the count of events per volley
   (M-10-B3). Chosen.

## Decision

- A `taken_hit` proc entry's `volley_icd` (`strikes` k >= 2, `volleys` V >= 1, optional `inside_ms`) replaces the
  rate scenario. Each volley sets the entry's `attempt_auras` and (with `block: true`) the avoidance once, then
  k strikes of the trigger spell, each after the caster's full-health fixture, with no wait between them. The volley
  is followed by the `taken_hit` interval (`internal_cooldown_ms` + 500 ms) and a read of the event count and the
  striker's trials. A read before the first volley is the zero mark.
- The strikes of a volley, planned at 25 ms per non-wait step from the first to the last, must fit inside
  `internal_cooldown_ms`. With `inside_ms`, each volley is followed after that wait by its events read and a second
  volley of k strikes, and both volleys must fit inside the cooldown.
- Sizing at generation, from the tooltip chance p: q = (1-p)^k + k p (1-p)^(k-1) is the chance that a volley gives at
  most 1 event without a cooldown; q^V and (1-p)^(kV) (no event at all) must both be under 0.001. The rule prints the
  three numbers. Parts split the volleys when one scenario cannot hold them.
- Judge: unmeasured when a part is missing, a read is missing, a block guard (ADR 1525) is not 0, the aura is absent
  or a volley logged other than k trials. Alert when a volley gives more than 1 event, when no volley gives 1, or when
  a second volley inside the cooldown gives an event after its first volley gave one. Otherwise ok, measured 1.
- The label gains `volley`, a volley entry is its own roll, and the scenario key carries `volley`.
- Refused: off `taken_hit`, without a positive `internal_cooldown_ms`, with `baseline`, a chance reduction or
  modifiers, a per-stack chance, `applied_by`, stack or charge events, several event terms, streams, a per-trigger
  limit or a target state, and when the sizing or the volley window fails.
- The entry author cites that the event does not consume what a second roll needs (for 92104 and 704971 `Chance` and
  `Unleash` only read auras, `AscensionXoroth.cpp:155-164, 278-313`), since such a consumption would also give at most
  one event per volley.

## Consequences

- Lot E7b can write the 5 and 136 entries (Bark of Doom 2816 striker, `block: true`, as in e6c-05 / e6c-06).
  Examples: 92104 at 30%, k 10, V 5: q^V 7.3e-5; 704971 at 5%, k 20, V 23 or more (V 22 gives 1.2e-3).
- The window's length is bounded below by the inside volleys (when used) and above by the volley spacing; without
  `inside_ms` the count rule proves "once per window" and the length comes from the entry's `internal_cooldown_ms`
  source (M-10-B3).
- Entries without the key are unchanged; no finished class sets it, so finished classes regenerate byte-identical.
- Tests: `test_taken_hit_volley.py` (strikes without waits inside a volley, the wait beyond the cooldown, the reads,
  the inside volleys, the labels, the sizing formula and its refusal, the shape refusals; seeded volleys of at most
  one event are ok, a mutant server without the cooldown alerts, a server that never procs alerts, an inside event
  after an event alerts, a short volley or an unblocked hit is unmeasured).

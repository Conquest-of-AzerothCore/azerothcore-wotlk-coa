# 1384. A server packet float read is an event

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0120](0120-two-proof-statuses-computed-by-clause-coverage.md) (the closed evidence tables)

## Context

Ranger Backstep 800685 (claim 315, "Leap backwards up to $a1 yds.") orders a leap with SMSG_MOVE_KNOCK_BACK. The
harness session is socketless with a packet observer and stores the packet (`CoAGameplayTest.cpp`, `extensionPackets`).
The metric `server_packets` counts the packets of an opcode and `server_packet_float` reads one float of the last
packet's payload (`opcode`, `from_end`, `index`): for opcode 239 the direction cosine and sine and the horizontal and
vertical speeds (`Unit.cpp` `KnockbackFrom`). `server_packets` and `server_packet_u32` had rows in
`coverage.METRIC_EVIDENCE`, `server_packet_float` had none, so a prove with an entry reading it would abort with
`metric 'server_packet_float' has no evidence class` (`coverage.metric_class`).

## Decision

- `coverage.METRIC_EVIDENCE['server_packet_float'] = EVENT`, like the two other packet reads: a packet the server
  sent in the run is an event, not a stored stat.
- No `STATE_PROMISES` or `EVENT_PROMISES` row: an event read needs no clause word, and the packet reads have none.
  The clause words "leap" and "backwards" are carried by the claim's own verdicts, not by a promise table.

## Consequences

- A generation does not read the evidence tables except for the `setup_only_after` contrast of a state metric, and no
  finished class reads `server_packet_float`: the finished classes regenerate byte-identically.
- Tests (`test_coverage.py`): the three packet reads are `EVENT`; a learned `server_packet_float` read is behaviour
  for "Leap backwards up to $a1 yds."; mutant: without the row the coverage run fails with the `EvidenceError` a prove
  would meet.
- The player's displacement stays status 4 for Backstep: the harness session has no client to answer the knockback
  acknowledgement, so only the packet is observable.

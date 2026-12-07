# ADR 1597 — Packet reads in the ally_interact vehicle form

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m8 D-66b, lane T5 item T5-n (claim 66); shared tool change under O-12
- **Extends:** ADR 1585 (`ally_interact` vehicle form)

## Context

- Claim 66: Battle Turret X-13 504680 "Allies can enter the turret giving them access to unique abilities and the
  turret's health pool for the duration." ADR 1585 proves the enter half (`vehicle_base_entry`). Lane T4 found no read
  of the abilities without a C++ metric.
- A seated passenger receives Player::VehicleSpellInitialize's SMSG_PET_SPELLS (0x179, Player.cpp:10393-10438), and the
  harness already records it per actor (`CoAGameplayTest.cpp` packet capture list) with the `server_packets` and
  `server_packet_u32` metrics (events in `coverage.py`). The vehicle form only accepted `vehicle_base_entry`.

## Considered options

1. A C++ metric of the passenger's vehicle spells: needs an owner go (G-39).
2. Let the vehicle form read `server_packets {opcode}` or `server_packet_u32 {opcode, offset}` on the ally. Chosen: no
   C++, the existing native packet.

## Decision

- The vehicle form accepts, besides `vehicle_base_entry` without fields, `server_packets` with exactly `{"opcode"}`
  and `server_packet_u32` with `{"opcode", "offset"}`; the contract names the packet read.

## Consequences

- Claim 66 gets `turret_abilities_sent` (0 ungrouped, 1 SMSG_PET_SPELLS once seated) and `turret_ability_1..4`
  (slots at offsets 18, 22, 26, 30: -1 ungrouped; 503600, 503604, 503606, 503602 with slot bytes 8..11 once seated),
  prove n1, ok in both runs. The health-pool half stays open (lot L-END3, designs-m8).
- Entries without these metrics generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_ally_interact.py` (VehicleTests).

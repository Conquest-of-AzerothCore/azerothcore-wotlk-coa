# 1399. A charge recharge can prepare and clear its caster

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor batch M-r3 tool task T2 (Reaper lot B gaps G-4 and G-5); shared tool change
  under O-12
- Extends: `charge_recharge` (`apps/coa-gameplay-test/conformance/docs/behaviour-scenarios.md`, charge-recharge
  scenarios) and ADR 0733 (`dummy_distance`)

## Context

Two Reaper charge claims cannot spend their charges in a plain `charge_recharge` scenario:

- Ghostly Weapon 803997 "2 Charges, 40 sec recharge" (claims 300, 301; `SpellChargesCategory` 32: 2, 40000 ms) has
  `ExcludeCasterAuraSpell` 803997, so its second cast is refused while the first cast's aura is up (lot B G-4).
- Haunt 573425 "3 Charges, 30 sec recharge" (claims 162, 163) has `SPELL_ATTR0_ONLY_STEALTHED` and `Stances` forms 28
  and 30; lot B prove-05 read 3 charges after every cast because no cast went through (lot B G-5). A real Underwalk
  800797 cast (aura 36 form 30, aura 16 stealth) is accepted by the server: lot D's Veilwalk stealth entries and lot B
  prove-10 cast it for real with the Soul weapon set.

## Options

- Set the stealth or remove the aura with `set_aura`: a fixture state instead of the game's own cast and cancel, which
  M-r3-16 keeps for a refused real cast only.
- Opt-in `setup_casts` and `cancel_auras` on `charge_recharge`, with the charge judge unchanged.

## Decision

`charge_recharge` takes `setup_casts` and `cancel_auras`, both lists of distinct spell ids.

- `setup_casts`: after `spell` is learned and before the `initial` read, each spell is learned (unless it is `spell`),
  its cooldown reset, its power set, its `CasterAuraSpell` set, cast on the caster and waited for its cast time plus
  the global cooldown; its aura is then read on the caster. A setup aura read at or below 0 makes the verdict
  `unmeasured`.
- `cancel_auras`: before every cast after the first, the over-cast attempt included, each aura is cancelled on the
  caster through the `cancel_aura` action (`WorldSession::HandleCancelAuraOpcode`) and read on it. A read above 0 makes
  the verdict `unmeasured`, since a refused cast would then not show a spent charge.

A missing read is a missing measurement. The charge sequence, the over-cast refusal and the recharge bracket are judged
as before.

## Consequences

- Tests (`test_behaviours.py`, `ChargeRechargeSetupAndCancelTests`): Underwalk cast on the caster and read before the
  first Haunt; an absent stealth void while a present one keeps the judge; Ghostly Weapon cancelled and read gone before
  its second cast and the over-cast attempt only; an aura left after its cancel void; the scenario and model unchanged
  without the fields, and malformed ids refused.
- Finished-class entries do not set the fields; their generation and snapshot digests do not move.
- Lot B rebuilds its held Haunt entry with `setup_casts` [800797] (Soul set) and writes the Ghostly Weapon entry with
  `cancel_auras` [803997]; a stealth that Haunt itself breaks would show as an alert on the second charge, not a pass.

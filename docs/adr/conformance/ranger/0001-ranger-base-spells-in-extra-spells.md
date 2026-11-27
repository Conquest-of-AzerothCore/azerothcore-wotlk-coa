# 0001. Ranger base spells in extra_spells

- Status: accepted
- Date: 2026-11-27

## Context

`CharacterAdvancement.dbc` gives Ranger (class 21) 177 spells. Outside it, the server grants further spells through
`AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the `trainer_spell` rows of the Ranger class
trainer. `conformance.py audit-extra --class 21` ([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md))
reported 67 candidates that no class file entry accounted for, plus 2 same-name unchained Snapseed ranks.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Bloodmage ADR 0002), a spell outside `CharacterAdvancement.dbc`
enters the class spell set through `extra_spells` with a combat log event, a live class kit listing
(`ascensionsidekick data.js coaKits`) or an owner ruling. The owner's private combat log archive was unavailable to this
session, so no log citation is claimed.

## Options

- Add all 67 candidates to `extra_spells`. Rejected: 38 of them are Bushcraft profession recipes and a stock passive
  with no kit listing.
- Leave all 67 unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty (ADR 1327).
- List the 29 kit-listed class abilities in `extra_spells` and the 38 others in `excluded_extra_spells` with a stated
  reason. Chosen.

## Decision

`classes/ranger.json` gains 29 `extra_spells` entries, each with the citation
`ascensionsidekick data.js coaKits Ranger <spec> kit, fetched 2026-09-18` (snapshot fetched 2026-09-18). Each id below
comes from the server grant that `audit-extra` found (`ClassSpells`, `LiveBaseline`, trainer rows); the kit name only
supplies reachability (owner, 2026-11-12, `spell-sets.md:61`):

- Archery (9): `500073` Serrated Shot, `500074` Quick Shot, `500103` Searing Quiver, `572178` Uncover Weakness,
  `800260` Poison Quiver, `800262` Hunting Quiver, `801069` Skirmisher's Quiver, `802036` Skullpiercer,
  `807237` Toxic Dart.
- Brigand (12): `520568` Blackjack, `523489` Footpad's Adaptation, `523513` Greater Footpad's Adaptation,
  `534605` Feral Pressure, `557333` Bushwhack, `561315` Rusty Shiv, `800083` Wild Strike, `801345` Elude,
  `801434` Instinct, `804669` Sticky Fingers, `804940` Flank, `807820` Dust Toss.
- Farstrider (8): `561395` Falcon Scout, `562301` Befriend Beast, `680294` Greater Woodsman's Adaptation,
  `681527` Wild Blessing, `800088` Horn of Perseverance, `800261` Light Quiver, `800266` Woodsman's Adaptation,
  `806359` Horn of Endurance.

It gains 38 `excluded_extra_spells` entries (`{"spell", "name", "reason"}`):

- 37 Bushcraft profession spells on skill line 505, taught by the class trainer and absent from the Ranger kit
  listing: Bushcraft (`573523`, `800267`), waterskins (7), Bushcraft Gliders (4), keys (4), Cure leather (5), Knotted
  Cord (2), Skinner's Grip (2), Twineweave Line (2), Rider's Harness (2), Ranger's Map, Campsite and Weapon Craft
  (5: Oil Dip, Burning Toxin, Nerve Venom, Freezing Toxin, Jagged Edge).
- `552011` Resilient Constitution: a class-neutral stock passive granted to every class. Bloodmage and Templar leave
  it out; Necromancer lists it by owner ruling Q-n1 (ADR 0540), which is scoped to Necromancer. No Ranger kit
  listing, log event or ruling exists. Reversible by moving it to `extra_spells` under an owner ruling.

`503455` Snapseed (Rank 8) and `503456` Snapseed (Rank 9) need no entry: `audit-extra` files a same-name candidate under
`unchained_ranks` (covered as `503453`) and `--strict` does not count it.

`conformance.py audit-extra --class 21 --strict` then reports `extra=29 excluded=38 stock=8 unchained=2 unaccounted=0`
and exits 0.

## Consequences

- `classes/ranger.json` spans 177 + 29 spells in the generated set; excluded entries stay out of the ledger.
- A kit citation matches by name only (the snapshot carries no spell ids, and a name such as Wild Strike can match
  several records); the id is the server grant's, and a log event for any of the 29 would replace the citation with a
  stronger one.
- Coverage gap: Nerve Venom `570244` and Burning Toxin `570245` carry Ranger scripts
  (`AscensionRangerScaling.cpp`, `rev_20261011_02_coa_ranger_nerve_venom.sql`,
  `rev_20261011_03_coa_ranger_burning_toxin.sql`) while their Weapon Craft recipes are excluded, so that class-owned
  code has no clause. Whether the coatings are in conformance scope is the pending owner question Q-r1-4.
- The 5 Weapon Craft tooltips carry weapon-coating proc clauses and the shared kit's Camper and Improved Waterskins
  talents mention Bushcraft spells; promoting those spells to `extra_spells` is the remedy if the owner brings them
  into scope.
- The Ranger extra-spell citations need a test of the kit-citation form (the existing check is Necromancer-specific).

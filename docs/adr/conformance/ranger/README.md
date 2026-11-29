# Ranger conformance ADRs

The Ranger's (class 21) own conformance decisions: its fixes, their regressions and its class-scoped method choices.
They are numbered inside this folder from 0001, cited as "Ranger ADR 00NN" (in JSON strings without a link), and
never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-ranger-base-spells-in-extra-spells.md) | Ranger base spells in extra_spells | accepted |
| [0002](0002-ranger-weapon-sets.md) | Ranger weapon sets | accepted |
| [0003](0003-ranger-power-coefficients.md) | Ranger attack power coefficients from the tooltips | accepted |
| [0004](0004-ranger-dagger-in-either-hand.md) | Ranger dagger bonus with a dagger in either hand | accepted |
| [0005](0005-hunting-quiver-critical-chance-against-beasts-and-dragonkin.md) | Hunting Quiver raises critical strike chance against Beasts and Dragonkin | accepted |
| [0006](0006-toxic-dart-ranged-haste-on-period-and-duration.md) | Toxic Dart's ranged haste shortens its period and its duration | accepted |
| [0007](0007-adaptations-need-no-form.md) | The Adaptations need no form; Guise and Toxic Dart keep Elude | accepted; no server change |
| [0008](0008-studded-arrows-exact-quick-shot-percent.md) | Studded Arrows raises Quick Shot damage by exactly its percent | accepted |
| [0009](0009-searing-quiver-fire-share-counts-the-tuning-once.md) | Searing Quiver's Fire Arrows deal 15% of the shot the Ranger dealt | accepted |
| [0010](0010-headshots-only-stacks-from-ticks.md) | Headshots Only stacks only from periodic damage | accepted; no server change |
| [0011](0011-lethal-cunning-advantage-on-elude-entry.md) | Lethal Cunning grants an Advantage stack on entering Elude | accepted |
| [0012](0012-rapid-strikes-strikes-on-auto-attacks.md) | Rapid Strikes strikes again on melee and ranged auto attacks | accepted |
| [0013](0013-skirmisher-carries-its-toxic-dart-aura.md) | Skirmisher carries its Toxic Dart damage and tick rate aura | accepted |
| [0014](0014-horns-join-the-raid-critical-and-haste-groups.md) | Horn of War and Horn of Alacrity join the raid critical strike and haste groups | accepted |
| [0015](0015-snatch-disarm-lasts-three-seconds.md) | Snatch's disarm lasts 3 seconds | accepted |
| [0016](0016-neurotoxin-silence-keeps-the-spent-advantage.md) | Neurotoxin Arrow's silence keeps the Advantage the arrow spent | accepted |
| [0017](0017-elven-enchantments-exact-searing-quiver-percent.md) | Elven Enchantments raises Searing Quiver's percent by exactly 25% | accepted |
| [0018](0018-marked-for-death-needs-a-target-below-35-percent.md) | Marked for Death needs a target below 35% health | accepted |
| [0019](0019-falconstrike-deals-ranged-weapon-damage.md) | Falconstrike deals ranged weapon damage | accepted |
| [0020](0020-serrations-poisoned-bonus-reaches-every-ability.md) | Serrations' poisoned bonus reaches every Ranger ability | accepted |
| [0021](0021-skirmishers-quiver-critical-damage-every-school.md) | Skirmisher's Quiver raises critical damage of every school | accepted |
| [0022](0022-horn-of-perseverance-emanates-from-the-ranger.md) | Horn of Perseverance emanates from the Ranger | accepted |
| [0023](0023-petals-reach-the-red-dream-flower.md) | Petals reach the red Dream Flower | accepted |
| [0024](0024-skydiver-lasts-for-woodland-stalker-rangers.md) | Skydiver lasts through Backstep's leap for Rangers who know Woodland Stalker | accepted |
| [0025](0025-skydiver-is-consumed-by-the-next-skullpiercer.md) | Skydiver is consumed by the next Skullpiercer or Precision Shot | accepted |
| [0026](0026-skullpiercer-at-full-advantage-and-skydiver-resets-backstep.md) | A Skullpiercer at full Advantage and 10 Skydiver stacks resets Backstep's cooldown | accepted |
| [0027](0027-beatdown-polearm-chance-needs-a-polearm.md) | Beatdown's polearm chance helper needs a polearm | accepted |
| [0028](0028-area-cap-excludes-the-primary-target.md) | Incendiary Shot and Fire Arrows count their cap past the primary target | accepted |
| [0029](0029-blackjack-saps-players-for-eight-seconds.md) | Blackjack saps players for 8 seconds | accepted |
| [0031](0031-freedom-frees-ten-in-all.md) | Freedom frees ten in all: the caster and its nine nearest allies | accepted |
| [0034](0034-corrosive-shot-doubled-against-poisoned-targets.md) | Corrosive Shot deals double damage to Poisoned targets | accepted |
| [0035](0035-whipvine-arrow-roots-players-for-eight-seconds.md) | Whipvine Arrow roots players for 8 seconds | accepted |
| [0036](0036-falconstrike-redirects-active-summons.md) | Falconstrike redirects the active summons to its target | accepted |
| [0037](0037-marked-for-death-needs-a-dagger.md) | Marked for Death needs a dagger in either hand | accepted |
| [0038](0038-dust-toss-forces-the-attackers-white-swings-to-miss.md) | Dust Toss forces the dusted attacker's white swings to miss | accepted |
| [0039](0039-barbed-quills-proc-row-follows-its-later-file.md) | Barbed Quills procs on Wild Strike, Flank and Quills: its spell_proc row follows the later file | accepted |
| [0040](0040-falconstrike-is-ready-after-the-fifth-quick-shot.md) | Falconstrike is ready after the fifth Quick Shot, not the fourth | accepted |

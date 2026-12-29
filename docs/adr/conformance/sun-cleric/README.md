# Sun Cleric conformance ADRs

Class 27. Numbered inside this folder (ADR 0583).

| ADR | Title |
|---|---|
| [0001](0001-reference-weapon-sets-per-specialization.md) | Reference weapon sets per specialization (superseded by 0025 for the sets) |
| [0002](0002-bless-restores-five-percent-of-maximum-mana.md) | Bless restores 5% of maximum mana per tick |
| [0003](0003-rapture-spell-power-coefficient-from-tooltip.md) | Rapture adds 1.03734 times Fire spell power (superseded by 0046) |
| [0004](0004-solemn-priest-adds-its-own-share-to-the-gavel-heal.md) | Solemn Priest adds its own share to the Gavel of Light heal |
| [0005](0005-calm-refused-on-a-silence-immune-target.md) | Calm is refused on a silence-immune target |
| [0006](0006-sun-ray-unlearn-keeps-scorch-marks.md) | The temporary Sun Ray is unlearned only once Scorch Marks is gone |
| [0007](0007-fanaticism-compounds-on-the-gavel-flat-damage.md) | Fanaticism compounds its effectiveness on the Gavel flat damage (superseded by 0029) |
| [0008](0008-fanaticism-expectation-is-the-reproduced-engine-arithmetic.md) | Fanaticism expectation is the reproduced engine arithmetic (supersedes the figures of 0007; its Gavel figures superseded by 0029) |
| [0009](0009-sunwalker-doubles-vow-of-light-once.md) | Sunwalker doubles the value of Vow of Light once |
| [0010](0010-valkyrs-calling-landing-follows-the-flight-aura.md) | Valkyr's Calling lands when its flight aura ends |
| [0011](0011-holy-giant-doubles-vow-of-the-valkyr-damage.md) | Holy Giant doubles Vow of the Valkyr's auto attack damage bonus |
| [0012](0012-battle-cleric-cuts-paragon-cooldown-on-the-cast.md) | Battle Cleric cuts Paragon's cooldown on the cast |
| [0013](0013-stand-against-darkness-reduces-periodic-damage-taken.md) | Stand Against Darkness reduces periodic damage taken |
| [0014](0014-arbiter-of-light-adds-its-share-while-vow-of-light-is-active.md) | Arbiter of Light adds its Gavel of Light heal share while Vow of Light is active |
| [0015](0015-luminary-mendicant-raises-vow-of-grace-mana-once.md) | Luminary Mendicant raises the Vow of Grace mana once |
| [0016](0016-empowered-holy-form-shortens-every-rank-of-ancient-rites.md) | Empowered Holy Form shortens every rank of Ancient Rites |
| [0017](0017-the-last-radiant-flame-tick-spends-its-dawn-charge.md) | The last Radiant Flame tick spends its Dawn charge |
| [0018](0018-arbiter-of-grace-adds-its-share-while-vow-of-grace-is-active.md) | Arbiter of Grace adds its Glorious Execution mana share while Vow of Grace is active |
| [0019](0019-sunsworn-logs-its-mana-as-energize-3-percent.md) | Sunsworn logs its auto attack mana as Energize 3% |
| [0020](0020-five-mana-restores-log-under-their-own-spell.md) | Five Sun Cleric mana restores log under their own spell, not Vow of Grace |
| [0021](0021-lead-me-not-astray-doubles-the-bless-heal.md) | Lead Me Not Astray doubles the Bless heal as well as the mana |
| [0022](0022-glaring-rays-haste-stacks-as-two-multipliers.md) | Glaring Rays haste stacks as two multipliers |
| [0023](0023-a-triggered-strike-takes-its-cast-spells-weapon-set.md) | A triggered strike takes its cast spell's weapon set |
| [0024](0024-valiance-first-auto-attack-is-the-dbc-extra-swing.md) | Valiance's first auto attack on a target is the DBC extra attack, gated by its debuff (one marker per caster, O-21) |
| [0025](0025-mace-and-shield-replace-the-sword-and-staff-weapon-sets.md) | Mace and shield replace the sword and staff reference weapon sets (supersedes 0001 for the sets) |
| [0026](0026-dawnsear-and-daybreak-coefficients-follow-the-tooltip.md) | Dawnsear and Daybreak 503625 take their tooltip coefficients (Dawnsear superseded by 0046) |
| [0027](0027-vow-of-the-valkyr-fulfils-once-per-ability-cast.md) | Vow of the Valkyr's Fulfillment triggers one auto attack per weapon per ability cast (Sunslam count superseded by 0047) |
| [0028](0028-lights-of-absolution-restores-on-solar-flare-damage.md) | Lights of Absolution restores on Solar Flare damage, from missing health, once every 0.5 sec (owner ruling O-13) |
| [0029](0029-gavel-effectiveness-talents-apply-to-the-whole-hit.md) | Gavel effectiveness talents apply their figure to the whole hit (supersedes 0007 and the Gavel figures of 0008) |
| [0030](0030-twilight-does-not-blind-raid-or-world-bosses.md) | Twilight does not blind raid encounter or world-boss-rank creatures (mentor decision D-154) |
| [0031](0031-blightbreaker-gives-mercy-a-two-second-period.md) | Blightbreaker gives Mercy a 2 sec period, duration unchanged (owner ruling O-24) |
| [0032](0032-touch-of-light-reduces-damage-of-every-school.md) | Touch of Light 572886 reduces the damage of every school, not Physical only (owner ruling O-25) |
| [0033](0033-solar-concord-resets-only-the-spell-of-the-active-phase.md) | Solar Concord resets Horusath Blast only in Sunrise and Rapture only in Sunset (owner ruling O-26) |
| [0034](0034-solar-champion-threat-reaches-the-triggered-damage-spells.md) | Solar Champion's threat reduction reaches the damage spells of Radiant Flame and Sun Down (mentor D-185) |
| [0035](0035-fervor-of-the-sun-raises-sunslam-damage-by-a-percent.md) | Fervor of the Sun raises Sunslam's damage by a percent per stack (mentor D-219) |
| [0036](0036-knight-of-dawn-trials-are-the-player-casts.md) | Knight of Dawn's extra strike never rolls again: its trials are the player casts of Glorious Execution (incorrect test, row 371) |
| [0037](0037-blessing-of-kings-cuts-once-per-critical-strike.md) | Blessing of Kings cuts Hammer of Kings and Solar Prayer once per critical strike, a self-heal included (mentor D-220) |
| [0038](0038-heal-procs-fire-once-on-a-self-heal.md) | Nine heal and critical-strike procs fire once on a self-heal, from the actor-side event (mentor D-255/D-258/D-276) |
| [0039](0039-calm-disarms-ranged-weapons.md) | Calm disarms ranged weapons through the class contract (owner O-28) |
| [0040](0040-scroll-of-hope-heals-each-ally-once-per-fall.md) | Scroll of Hope heals each ally that falls below 35%, once per fall, not the Cleric (owner ruling O-29) |
| [0041](0041-lights-of-absolution-restores-missing-resources-not-mana.md) | Lights of Absolution restores 2% of the missing Energy, Focus, Runic Power and Rage, and no mana (owner ruling O-30; supersedes the energize line of 0028) |
| [0042](0042-light-of-the-sun-parry-bonus-is-consumed-by-the-next-melee-attack.md) | Light of the Sun's parry bonus is consumed by the next melee attack taken, parried or not; a spell leaves it (owner O-31) |
| [0043](0043-valkyrs-calling-lands-on-its-stored-victim.md) | Valkyr's Calling's charge-back lands on its stored victim, whatever the selection (owner O-32, mentor D-302) |
| [0044](0044-solar-eclipse-and-sunlight-follow-the-displayed-points.md) | Solar Eclipse 704931 and Sunlight 704911 drop the per-level points the tooltip does not display (owner ruling O-37, mentor D-305) |
| [0045](0045-extra-spells-owner-rulings-and-fixes.md) | Sun Cleric extra spells owner rulings (`Q-sc-ex-1..9`) and settled server fixes (`572390`, `681160`, `807240`, `570125`, `807547`) (`Q-sc-ex-2` superseded by 0046; Sunslam `803493` bounce path superseded by 0047) |
| [0046](0046-piety-live-parity-coefficients-and-mechanics.md) | Piety live parity: stances, Holyfire crit, Dawn, Duality, Rapture, and scaling |
| [0047](0047-sunslam-vow-of-dawn-stun-dr-and-dawn-charges.md) | Sunslam live parity: Vow of Dawn native chaining, no stun DR, and Dawn charges |

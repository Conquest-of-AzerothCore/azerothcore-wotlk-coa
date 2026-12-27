-- Normal melee damage of low-level dungeon creatures that still carried AzerothCore's placeholder DamageModifier 7.5
-- and hit up to four times as hard as the other bosses of their dungeon (minimum weapon damage of Zelemar the
-- Wrathful 220 at level 20, Taragaman 56 at level 16). Each takes the value of its peers: same dungeon, rank and unit class. Heroic and
-- Mythic have their own templates and are unchanged.
UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 17830; -- Zelemar the Wrathful (as Taragaman)
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 4842; -- Earthcaller Halmgar (as Charlga)
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 14693; -- Scorn (as Bloodmage Thalnos)
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 14686; -- Lady Falther'ess (as Plaguemaw)
UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7796; -- Nekrum Gutchewer (as Theka)
UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 8156; -- Servant of Antu'sul (Zul'Farrak elites)
UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7789; -- Sandfury Cretin (Zul'Farrak elites)
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 12237; -- Meshlok the Harvester (Maraudon bosses)

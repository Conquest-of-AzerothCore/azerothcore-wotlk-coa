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

-- Four more bosses hit about three times as hard as the others of their dungeon. Arugal's value is AzerothCore's own;
-- the other three were raised or kept high from vanilla data. They take their peers' values as well.
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 4275; -- Archmage Arugal, was 5.7 (as Springvale)
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 14682; -- Sever, was 5 (as Baron Silverlaine)
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 4829; -- Aku'mai, was 4.5 (as Old Serra'kis)
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 5775; -- Verdan the Everliving, was 4.629 (as Skum)

-- Sandfury Cretin and Servant of Antu'sul had no Heroic or Mythic template and used the Normal one there. Copies at
-- entry + 100000 / + 200000 keep their melee on those difficulties as it was.
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template` WHERE `entry` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `entry` = `entry` + 100000, `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `AIName` = '', `ScriptName` = '', `DamageModifier` = 7.5;
DELETE FROM `creature_template` WHERE `entry` IN (107789, 108156);
INSERT INTO `creature_template` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureID` = `CreatureID` + 100000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (107789, 108156);
INSERT INTO `creature_template_model` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureId` = `CreatureId` + 100000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (107789, 108156);
INSERT INTO `creature_template_movement` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_resistance` WHERE `CreatureID` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureID` = `CreatureID` + 100000;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (107789, 108156);
INSERT INTO `creature_template_resistance` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_spell` WHERE `CreatureID` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureID` = `CreatureID` + 100000;
DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (107789, 108156);
INSERT INTO `creature_template_spell` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_addon` WHERE `entry` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `entry` = `entry` + 100000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (107789, 108156);
INSERT INTO `creature_template_addon` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template` WHERE `entry` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `entry` = `entry` + 200000, `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `AIName` = '', `ScriptName` = '', `DamageModifier` = 7.5;
DELETE FROM `creature_template` WHERE `entry` IN (207789, 208156);
INSERT INTO `creature_template` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureID` = `CreatureID` + 200000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (207789, 208156);
INSERT INTO `creature_template_model` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureId` = `CreatureId` + 200000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (207789, 208156);
INSERT INTO `creature_template_movement` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_resistance` WHERE `CreatureID` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureID` = `CreatureID` + 200000;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (207789, 208156);
INSERT INTO `creature_template_resistance` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_spell` WHERE `CreatureID` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `CreatureID` = `CreatureID` + 200000;
DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (207789, 208156);
INSERT INTO `creature_template_spell` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE IF EXISTS `coa_dungeon_copy`;
CREATE TEMPORARY TABLE `coa_dungeon_copy` AS SELECT * FROM `creature_template_addon` WHERE `entry` IN (7789, 8156);
UPDATE `coa_dungeon_copy` SET `entry` = `entry` + 200000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (207789, 208156);
INSERT INTO `creature_template_addon` SELECT * FROM `coa_dungeon_copy`;
DROP TEMPORARY TABLE `coa_dungeon_copy`;
UPDATE `creature_template` SET `difficulty_entry_1` = `entry` + 100000, `difficulty_entry_2` = `entry` + 200000 WHERE `entry` IN (7789, 8156);

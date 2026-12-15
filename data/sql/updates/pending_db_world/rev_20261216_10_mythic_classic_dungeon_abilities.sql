-- Mythic extra abilities for classic dungeons: helper creatures, loot, leash and SmartAI adjustments.

DELETE FROM `creature_template` WHERE `entry` IN (9980001, 9980002);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (9980001, 9980002);
DROP TEMPORARY TABLE IF EXISTS `tmp_sfk`;
CREATE TEMPORARY TABLE `tmp_sfk` AS SELECT * FROM `creature_template` WHERE `entry` = 203875;
UPDATE `tmp_sfk` SET `entry` = 9980001, `name` = 'Ancestral Servant', `subname` = '', `AIName` = 'NullCreatureAI', `ScriptName` = '', `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `DamageModifier` = 0.1, `speed_walk` = 0.2, `speed_run` = 0.2, `flags_extra` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_sfk`;
DROP TEMPORARY TABLE `tmp_sfk`;
CREATE TEMPORARY TABLE `tmp_sfk` AS SELECT * FROM `creature_template` WHERE `entry` = 203861;
UPDATE `tmp_sfk` SET `entry` = 9980002, `name` = 'Shadow Worg Pup', `subname` = '', `AIName` = 'NullCreatureAI', `ScriptName` = '', `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `DamageModifier` = 0.1, `flags_extra` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_sfk`;
DROP TEMPORARY TABLE `tmp_sfk`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980001, 0, 3226, 1.2, 1, 0),
(9980002, 0, 801, 0.55, 1, 0);

DELETE FROM `creature_template` WHERE `entry` IN (9980003, 9980004);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (9980003, 9980004);
DROP TEMPORARY TABLE IF EXISTS `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 201711;
UPDATE `tmp_kl` SET `entry` = 9980003, `name` = 'Defias Rioter', `subname` = '', `AIName` = '', `ScriptName` = '', `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `flags_extra` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 9980002;
UPDATE `tmp_kl` SET `entry` = 9980004, `name` = 'Greenskin''s Parrot', `type` = 8, `speed_walk` = 2, `speed_run` = 2;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980003, 0, 2145, 1, 1, 0),
(9980003, 1, 2146, 1, 1, 0),
(9980003, 2, 2147, 1, 1, 0),
(9980003, 3, 2148, 1, 1, 0),
(9980004, 0, 8816, 1.5, 1, 0);

DELETE FROM `creature_template` WHERE `entry` BETWEEN 9980013 AND 9980018;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 9980013 AND 9980018;
DROP TEMPORARY TABLE IF EXISTS `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 9980003;
UPDATE `tmp_kl` SET `entry` = 9980013, `name` = 'Sunken Spirit', `AIName` = 'NullCreatureAI', `type` = 4, `faction` = 14;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980014, `name` = 'Blood Slime', `type` = 4;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980017, `name` = 'Sanguine Orb', `type` = 4;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980016, `name` = 'Cocoon Web', `type` = 10, `speed_walk` = 0, `speed_run` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980018, `name` = 'Animated Tome', `type` = 10;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980015, `name` = 'Corrupted Essence', `type` = 6, `faction` = 35;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980013, 0, 525, 0.7, 1, 0),
(9980014, 0, 11138, 0.8, 1, 0),
(9980015, 0, 7806, 0.4, 1, 0),
(9980016, 0, 16213, 1, 1, 0),
(9980017, 0, 64748, 1, 1, 0),
(9980018, 0, 11686, 2, 1, 0);

DELETE FROM `creature_template` WHERE `entry` IN (9980009, 9980010, 9980011, 9980012);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (9980009, 9980010, 9980011, 9980012);
DROP TEMPORARY TABLE IF EXISTS `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 9980003;
UPDATE `tmp_kl` SET `entry` = 9980009, `name` = 'Trogg Ancestor Spirit', `AIName` = 'NullCreatureAI', `type` = 6, `faction` = 14, `speed_walk` = 0, `speed_run` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980010, `name` = 'Volatile Fire Keg', `type` = 9;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980011, `name` = 'Bloodlust Totem', `type` = 11;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980012, `name` = 'Overloaded Capacitor', `type` = 9;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980009, 0, 11165, 0.5, 1, 0),
(9980010, 0, 26252, 1.5, 1, 0),
(9980011, 0, 4590, 1, 1, 0),
(9980012, 0, 406700, 1, 1, 0);

DELETE FROM `creature_template` WHERE `entry` IN (9980005, 9980006, 9980007, 9980008);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (9980005, 9980006, 9980007, 9980008);
DROP TEMPORARY TABLE IF EXISTS `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 9980003;
UPDATE `tmp_kl` SET `entry` = 9980005, `name` = 'Plaguebound Totem', `AIName` = 'NullCreatureAI', `type` = 11, `faction` = 14, `speed_walk` = 0, `speed_run` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980006, `name` = 'Grasp of Decay', `type` = 4;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
UPDATE `tmp_kl` SET `entry` = 9980008, `name` = 'Corrupted Lightning Totem', `type` = 11;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 204818;
UPDATE `tmp_kl` SET `entry` = 9980007, `name` = 'Tidal Murloc', `subname` = '', `AIName` = '', `ScriptName` = '', `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `flags_extra` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980005, 0, 4590, 1, 1, 0),
(9980006, 0, 19029, 0.6, 1, 0),
(9980007, 0, 4920, 0.8, 1, 0),
(9980008, 0, 4588, 1, 1, 0);

DELETE FROM `creature_template` WHERE `entry` BETWEEN 9980020 AND 9980026;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 9980020 AND 9980026;
DROP TEMPORARY TABLE IF EXISTS `tmp_zf`;
CREATE TEMPORARY TABLE `tmp_zf` AS SELECT * FROM `creature_template` WHERE `entry` IN (8130, 7286, 832, 7267, 7797, 8095, 691);
UPDATE `tmp_zf` SET `entry` = 9980020, `name` = 'Sul''lithuz Hatchling' WHERE `entry` = 8130;
UPDATE `tmp_zf` SET `entry` = 9980021, `name` = 'Risen Zul''Farrak Zombie' WHERE `entry` = 7286;
UPDATE `tmp_zf` SET `entry` = 9980022, `name` = 'Sandstorm Vortex' WHERE `entry` = 832;
UPDATE `tmp_zf` SET `entry` = 9980023, `name` = 'Spirit of Chief Ukorz Sandscalp' WHERE `entry` = 7267;
UPDATE `tmp_zf` SET `entry` = 9980024, `name` = 'Spirit of Ruuzlu' WHERE `entry` = 7797;
UPDATE `tmp_zf` SET `entry` = 9980025, `name` = 'Stampeding Basilisk' WHERE `entry` = 8095;
UPDATE `tmp_zf` SET `entry` = 9980026, `name` = 'Tidecaller Elemental' WHERE `entry` = 691;
UPDATE `tmp_zf` SET `subname` = '', `AIName` = '', `ScriptName` = '', `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0,
    `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `flags_extra` = 0, `minlevel` = 47, `maxlevel` = 47;
INSERT INTO `creature_template` SELECT * FROM `tmp_zf`;
DROP TEMPORARY TABLE `tmp_zf`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT CASE `CreatureID` WHEN 8130 THEN 9980020 WHEN 7286 THEN 9980021 WHEN 832 THEN 9980022 WHEN 7267 THEN 9980023 ELSE 9980024 END,
    `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, 0
FROM `creature_template_model` WHERE `CreatureID` IN (8130, 7286, 832, 7267, 7797);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980025, 0, 7345, 0.4, 1, 0),
(9980025, 1, 141, 0.4, 1, 0),
(9980025, 2, 2743, 0.4, 1, 0),
(9980025, 3, 2173, 0.727, 1, 0),
(9980026, 0, 5561, 1, 1, 0);

DELETE FROM `creature_template` WHERE `entry` = 9980027;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980027;
DROP TEMPORARY TABLE IF EXISTS `tmp_lbrs`;
CREATE TEMPORARY TABLE `tmp_lbrs` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_lbrs` SET `entry` = 9980027, `name` = 'Acid-Soaked Web';
INSERT INTO `creature_template` SELECT * FROM `tmp_lbrs`;
DROP TEMPORARY TABLE `tmp_lbrs`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980027, 0, 16213, 1, 1, 0);

DELETE FROM `creature_template` WHERE `entry` BETWEEN 9980028 AND 9980031;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 9980028 AND 9980031;
DROP TEMPORARY TABLE IF EXISTS `tmp_brd`;
CREATE TEMPORARY TABLE `tmp_brd` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_brd` SET `entry` = 9980028, `name` = 'Unstable Magma Crystal';
INSERT INTO `creature_template` SELECT * FROM `tmp_brd`;
UPDATE `tmp_brd` SET `entry` = 9980030, `name` = 'Magma Shell';
INSERT INTO `creature_template` SELECT * FROM `tmp_brd`;
DROP TEMPORARY TABLE `tmp_brd`;
CREATE TEMPORARY TABLE `tmp_brd` AS SELECT * FROM `creature_template` WHERE `entry` = 8921;
UPDATE `tmp_brd` SET `entry` = 9980029, `name` = 'Grebmar''s Bloodhound', `AIName` = '', `ScriptName` = '', `lootid` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_brd`;
DROP TEMPORARY TABLE `tmp_brd`;
CREATE TEMPORARY TABLE `tmp_brd` AS SELECT * FROM `creature_template` WHERE `entry` = 9980025;
UPDATE `tmp_brd` SET `entry` = 9980031, `name` = 'Rolling Boulder', `speed_run` = 3;
INSERT INTO `creature_template` SELECT * FROM `tmp_brd`;
DROP TEMPORARY TABLE `tmp_brd`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980028, 0, 17200, 3, 1, 0),
(9980029, 0, 8180, 1, 1, 0),
(9980030, 0, 15435, 1.6, 1, 0),
(9980031, 0, 15435, 1.4, 1, 0);

DELETE FROM `creature_template` WHERE `entry` = 9980032;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980032;
DROP TEMPORARY TABLE IF EXISTS `tmp_scholo`;
CREATE TEMPORARY TABLE `tmp_scholo` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_scholo` SET `entry` = 9980032, `name` = 'Mirror Image of Jandice', `speed_walk` = 1, `speed_run` = 1.14286;
INSERT INTO `creature_template` SELECT * FROM `tmp_scholo`;
DROP TEMPORARY TABLE `tmp_scholo`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980032, 0, 11073, 1, 1, 0);

DELETE FROM `creature_template` WHERE `entry` = 9980033;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980033;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 11318;
UPDATE `tmp_c` SET `entry` = 9980033, `name` = 'Oggleflint''s Follower', `subname` = NULL, `AIName` = '', `ScriptName` = '', `unit_flags` = 64, `DamageModifier` = `DamageModifier` * 1.2, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980033, 0, 11609, 0.8, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980034;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980034;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_c` SET `entry` = 9980034, `name` = 'Fel Eye', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 33555264, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980034, 0, 2421, 2.5, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980035;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980035;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 1860;
UPDATE `tmp_c` SET `entry` = 9980035, `name` = 'Lethtendris'' Voidwalker', `subname` = NULL, `AIName` = '', `ScriptName` = '', `unit_flags` = 0, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980035, 0, 1132, 1.2, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980036;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980036;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 1863;
UPDATE `tmp_c` SET `entry` = 9980036, `name` = 'Lethtendris'' Succubus', `subname` = NULL, `AIName` = '', `ScriptName` = '', `unit_flags` = 0, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980036, 0, 4162, 1.1, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980037;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980037;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 417;
UPDATE `tmp_c` SET `entry` = 9980037, `name` = 'Lethtendris'' Felhunter', `subname` = NULL, `AIName` = '', `ScriptName` = '', `unit_flags` = 0, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980037, 0, 850, 1.2, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980038;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980038;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_c` SET `entry` = 9980038, `name` = 'Living Root', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 32832, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980038, 0, 28634, 1, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980039;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980039;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_c` SET `entry` = 9980039, `name` = 'Phantasmal Clone', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 32832, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980039, 0, 14384, 1, 1, 0);

DELETE FROM `creature_template` WHERE `entry` = 9980040;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980040;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_c` SET `entry` = 9980040, `name` = 'Arcane Orb', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 33555264, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980040, 0, 128971, 0.5, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980041;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980041;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980026;
UPDATE `tmp_c` SET `entry` = 9980041, `name` = 'Book of Flames', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 0, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `type` = 7;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980041, 0, 48506, 1.5, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980042;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980042;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980026;
UPDATE `tmp_c` SET `entry` = 9980042, `name` = 'Book of Silence', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 0, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `type` = 7;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980042, 0, 48503, 1.5, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980043;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980043;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980026;
UPDATE `tmp_c` SET `entry` = 9980043, `name` = 'Book of Decay', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 0, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `type` = 7;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980043, 0, 48505, 1.5, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980044;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980044;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_c` SET `entry` = 9980044, `name` = 'Red Brew', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 32832, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980044, 0, 129309, 2.0, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980045;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980045;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_c` SET `entry` = 9980045, `name` = 'Green Brew', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 32832, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980045, 0, 129303, 2.0, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980046;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980046;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 9980016;
UPDATE `tmp_c` SET `entry` = 9980046, `name` = 'Blue Brew', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 32832, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980046, 0, 129301, 2.0, 1, 0);
DELETE FROM `creature_template` WHERE `entry` = 9980047;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980047;
DROP TEMPORARY TABLE IF EXISTS `tmp_c`;
CREATE TEMPORARY TABLE `tmp_c` AS SELECT * FROM `creature_template` WHERE `entry` = 11441;
UPDATE `tmp_c` SET `entry` = 9980047, `name` = 'Gordok Executioner', `subname` = NULL, `AIName` = 'NullCreatureAI', `ScriptName` = '', `unit_flags` = 33555264, `faction` = 14, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_c`;
DROP TEMPORARY TABLE `tmp_c`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (9980047, 0, 12473, 1.1, 1, 0);

DELETE FROM `creature_template` WHERE `entry` = 9980019;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (9980018, 9980019);
DROP TEMPORARY TABLE IF EXISTS `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 4304;
UPDATE `tmp_kl` SET `entry` = 9980019, `name` = 'Scarlet Bloodhound', `subname` = '', `AIName` = '', `ScriptName` = '', `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `lootid` = 0, `pickpocketloot` = 0, `skinloot` = 0, `mingold` = 0, `maxgold` = 0, `flags_extra` = 0;
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 9980019, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, 0 FROM `creature_template_model` WHERE `CreatureID` = 4304;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980018, 0, 48505, 2, 1, 0),
(9980018, 1, 48506, 2, 1, 0),
(9980018, 2, 48507, 2, 1, 0),
(9980018, 3, 48653, 2, 1, 0);

UPDATE `creature_template_model` SET `CreatureDisplayID` = 26252 WHERE `CreatureID` = 9980010;
UPDATE `smart_scripts` SET `action_param2` = `action_param2` & ~64 WHERE `entryorguid` = 4831 AND `source_type` = 0 AND `id` IN (2, 9010);
DELETE FROM `creature_template` WHERE `entry` = 9980048;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 9980048;
DROP TEMPORARY TABLE IF EXISTS `tmp_kl`;
CREATE TEMPORARY TABLE `tmp_kl` AS SELECT * FROM `creature_template` WHERE `entry` = 9980003;
UPDATE `tmp_kl` SET `entry` = 9980048, `name` = 'Screeching Bat', `AIName` = 'NullCreatureAI', `type` = 1, `faction` = 14, `ScriptName` = '';
INSERT INTO `creature_template` SELECT * FROM `tmp_kl`;
DROP TEMPORARY TABLE `tmp_kl`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980048, 0, 1955, 0.6, 1, 0);

UPDATE `creature_template` SET `HealthModifier` = 10.2312 WHERE `entry` IN (5719, 105719, 205719, 5722, 105722, 205722);
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 208437;
UPDATE `coa_boss_leash` SET `radius` = 100 WHERE `entry` = 8580;
UPDATE `smart_scripts` SET `event_flags` = 518 WHERE `entryorguid` = 8983 AND `source_type` = 0 AND `id` = 4;
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 207267;
INSERT IGNORE INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 207797, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, REPLACE(`Comment`, 'Chief Ukorz Sandscalp', 'Ruuzlu')
FROM `creature_loot_template` WHERE `Entry` = 207267;
INSERT IGNORE INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 207267, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, REPLACE(`Comment`, 'Ruuzlu', 'Chief Ukorz Sandscalp')
FROM `creature_loot_template` WHERE `Entry` = 207797 AND `Item` NOT IN (SELECT `Item` FROM (SELECT `Item` FROM `creature_loot_template` WHERE `Entry` = 207267) AS `ukorz`);

UPDATE creature_template SET DamageModifier=50.47 WHERE entry=208580;
UPDATE creature_template SET DamageModifier=38.82 WHERE entry=108580;

UPDATE `coa_boss_leash` SET `radius` = 125 WHERE `entry` = 7079;
UPDATE `coa_boss_leash` SET `radius` = 100 WHERE `entry` = 6228;

UPDATE `creature_template` SET `lootid` = 0, `mingold` = 0, `maxgold` = 0 WHERE `entry` IN (14349, 114349, 214349);
DELETE FROM `creature_loot_template` WHERE `Entry` = 14327 AND `Item` = 18354;
DELETE FROM `reference_loot_template` WHERE `Entry` IN (9980348, 9980349, 9980350);
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 9980348, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, 'Pimgib pool (normal)' FROM `creature_loot_template` WHERE `Entry` = 14349;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 9980349, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, 'Pimgib pool (heroic)' FROM `creature_loot_template` WHERE `Entry` = 114349;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 9980350, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, 'Pimgib pool (mythic)' FROM `creature_loot_template` WHERE `Entry` = 214349;
DELETE FROM `creature_loot_template` WHERE `Entry` IN (14327, 114327, 214327) AND `Item` IN (9980348, 9980349, 9980350);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(14327, 9980348, 9980348, 100, 0, 1, 0, 1, 1, 'Lethtendris - Pimgib loot pool'),
(114327, 9980349, 9980349, 100, 0, 1, 0, 1, 1, 'Lethtendris - Pimgib loot pool'),
(214327, 9980350, 9980350, 100, 0, 1, 0, 1, 1, 'Lethtendris - Pimgib loot pool');

UPDATE `creature_template_addon` SET `auras` = '2101364' WHERE `entry` IN (11320, 111320, 211320);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 11320 AND `source_type` = 0 AND `id` BETWEEN 9000 AND 9003;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(11320, 0, 9000, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 2101364, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - On Aggro - Remove Aura ''Tunneling'''),
(11320, 0, 9001, 0, 0, 0, 100, 2, 0, 0, 7000, 9000, 0, 0, 11, 2101371, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - In Combat (first 0 s, then every 7-9 s) - Cast ''Corrosive Acid'' (Normal)'),
(11320, 0, 9002, 0, 0, 0, 100, 4, 0, 0, 7000, 9000, 0, 0, 11, 2101372, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - In Combat (first 0 s, then every 7-9 s) - Cast ''Corrosive Acid'' (Heroic)'),
(11320, 0, 9003, 0, 0, 0, 100, 8, 0, 0, 7000, 9000, 0, 0, 11, 2101373, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - In Combat (first 0 s, then every 7-9 s) - Cast ''Corrosive Acid'' (Mythic)');

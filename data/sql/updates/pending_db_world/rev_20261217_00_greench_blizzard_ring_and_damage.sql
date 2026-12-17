CREATE TEMPORARY TABLE `greench_blizzard_model` ENGINE=InnoDB AS
    SELECT * FROM `creaturemodeldata_dbc` WHERE `ID` = 9426001;
UPDATE `greench_blizzard_model` SET `ID` = 9426002, `ModelName` = 'SPELLS\\blue_circle_filled.M2';
DELETE FROM `creaturemodeldata_dbc` WHERE `ID` = 9426002;
INSERT INTO `creaturemodeldata_dbc` SELECT * FROM `greench_blizzard_model`;
DROP TEMPORARY TABLE `greench_blizzard_model`;

CREATE TEMPORARY TABLE `greench_blizzard_display` ENGINE=InnoDB AS
    SELECT * FROM `creaturedisplayinfo_dbc` WHERE `ID` = 9426001;
UPDATE `greench_blizzard_display` SET `ID` = 9426002, `ModelID` = 9426002, `CreatureModelScale` = 2.52;
DELETE FROM `creaturedisplayinfo_dbc` WHERE `ID` = 9426002;
INSERT INTO `creaturedisplayinfo_dbc` SELECT * FROM `greench_blizzard_display`;
DROP TEMPORARY TABLE `greench_blizzard_display`;

CREATE TEMPORARY TABLE `greench_blizzard_ring` ENGINE=InnoDB AS
    SELECT * FROM `creature_template` WHERE `entry` = 9426016;
UPDATE `greench_blizzard_ring` SET `entry` = 9426017, `name` = 'Blizzard Ring', `ScriptName` = 'npc_greench_blizzard_ring';
INSERT INTO `creature_template` SELECT * FROM `greench_blizzard_ring`
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `ScriptName` = VALUES(`ScriptName`);
DROP TEMPORARY TABLE `greench_blizzard_ring`;

DELETE FROM `creature_template_model` WHERE `CreatureID` = 9426017;
INSERT INTO `creature_template_model`
    (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9426017, 0, 9426002, 1, 1, 0);

CREATE TEMPORARY TABLE `greench_blizzard_ice` ENGINE=InnoDB AS
    SELECT * FROM `spell_dbc` WHERE `ID` = 9426012;
UPDATE `greench_blizzard_ice` SET `ID` = 9426017, `Effect_1` = 3, `EffectBasePoints_1` = 0, `EffectDieSides_1` = 0,
    `ImplicitTargetA_1` = 87, `ImplicitTargetB_1` = 0, `EffectRadiusIndex_1` = 0, `SchoolMask` = 16;
DELETE FROM `spell_dbc` WHERE `ID` = 9426017;
INSERT INTO `spell_dbc` SELECT * FROM `greench_blizzard_ice`;
DROP TEMPORARY TABLE `greench_blizzard_ice`;

DELETE FROM `coa_client_spell_description` WHERE `ID` = 9426017;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(9426017, 'Ice falls from the sky over the area.', NULL);

UPDATE `spell_dbc` SET `EffectBasePoints_3` = 3, `EffectDieSides_3` = 1 WHERE `ID` = 9426002;

UPDATE `spell_dbc` SET `Effect_2` = 6, `EffectAura_2` = 89, `EffectAuraPeriod_2` = 1000, `EffectBasePoints_2` = 4,
    `EffectDieSides_2` = 1, `ImplicitTargetA_2` = 6, `ImplicitTargetB_2` = 0
WHERE `ID` = 9426007;

UPDATE `coa_client_spell_description`
SET `ToolTip` = 'Stunned and taking $s2% of maximum health as damage every $t2 sec.'
WHERE `ID` = 9426007;

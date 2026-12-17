-- Map.dbc ships Depthbreaker's Hollow as a continent. That bypasses raid entry checks and instance saves.
-- Preserve the client's map metadata and use the existing weekly MapDifficulty rows.
DROP TEMPORARY TABLE IF EXISTS `kaldros_map_override`;
CREATE TEMPORARY TABLE `kaldros_map_override` AS SELECT * FROM `map_dbc` WHERE `ID` = 884;
UPDATE `kaldros_map_override` SET `InstanceType` = 2 WHERE `ID` = 884;

DELETE FROM `map_dbc` WHERE `ID` = 884;
INSERT INTO `map_dbc` (`ID`, `Directory`, `InstanceType`, `MapName_Lang_enUS`, `MapName_Lang_Mask`,
    `MapDescription0_Lang_Mask`, `MapDescription1_Lang_Mask`, `LoadingScreenID`, `MinimapIconScale`,
    `TimeOfDayOverride`, `MaxPlayers`)
VALUES (884, 'Feralasbossmap', 2, 'Depthbreaker''s Hollow', 16712190, 16712188, 16712188, 3, 1, -1, 40);

DELETE FROM `map_dbc` WHERE `ID` = 884 AND EXISTS (SELECT 1 FROM `kaldros_map_override`);
INSERT INTO `map_dbc` SELECT * FROM `kaldros_map_override` WHERE `ID` = 884;
DROP TEMPORARY TABLE `kaldros_map_override`;

SET @KALDROS_SCRIPT := '';
SET @KALDROS_MOUNT := 1;
SELECT `script`, `allowMount` INTO @KALDROS_SCRIPT, @KALDROS_MOUNT FROM `instance_template` WHERE `map` = 884;
DELETE FROM `instance_template` WHERE `map` = 884;
INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`)
VALUES (884, 1, @KALDROS_SCRIPT, @KALDROS_MOUNT);

UPDATE `creature` SET `spawntimesecs` = 604800 WHERE `guid` = 9780920 AND `id` = 978080;
UPDATE `creature` SET `spawntimesecs` = 604800 WHERE `guid` = 9780100 AND `id` = 64604;

UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~1
WHERE `entry` IN (64600, 64601, 64604, 64605, 64627, 67532, 978080);

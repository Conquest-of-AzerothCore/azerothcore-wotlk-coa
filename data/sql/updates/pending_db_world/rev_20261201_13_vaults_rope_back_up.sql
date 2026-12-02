-- Vaults of the Inquisition: the ladder below the drop in the Darkcandle Galleries had a Rope that took a player back
-- up (#14522). It uses the Rope template 2300696 (Ascension's rope display, no spawn yet); positions taken in game.
-- The rope model hangs below its origin, so the spawn sits above the floor for the rope to reach it.
-- Using it casts Ascension's Rope 1 (992706, jump to a database position) on the player.
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI', `size` = 0.85 WHERE `entry` = 2300696;

DELETE FROM `gameobject` WHERE `guid` = 9360052;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(9360052, 2300696, 936, 0, 0, 7, 1, -6798.786, -5968.289, 160.2, 4.333, 0, 0, 0.827754, -0.561091, 0, 255, 1);

DELETE FROM `spell_target_position` WHERE `ID` = 992706 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(992706, 0, 936, -6799.848, -5968.628, 165.105, 3.603);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 2300696 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2300696, 1, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 992706, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Rope - On Use - Invoker casts Rope 1 (jump to the top of the ladder)');

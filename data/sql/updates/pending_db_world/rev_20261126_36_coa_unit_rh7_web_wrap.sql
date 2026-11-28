-- Unit RH-7 (255441) at Thelgen Rock: wrapped in webbing as in the realm footage (trULjc4jZZs 3:51:19), using the
-- stock Web Wrap aura kept up by its own script; facing and size set in game with World Edit
UPDATE `creature` SET `position_x` = -3839.27, `position_y` = -2342.69, `position_z` = 44.064, `orientation` = 2.6752 WHERE `guid` = 12142127 AND `id` = 255441;
UPDATE `creature_template_model` SET `DisplayScale` = 0.75 WHERE `CreatureID` = 255441 AND `Idx` = 0 AND `CreatureDisplayID` = 14379;

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 255441;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 255441 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255441, 0, 0, 0, 1, 0, 100, 0, 0, 0, 2000, 2000, 0, 0, 11, 52086, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Unit RH-7 - Out of Combat - Cast ''Web Wrap'' on Self');

-- Two Theren-Dion Sentinels spar at the sanctuary, placed in game with World Edit. They use the guard Sentinel
-- (162970, no duel script) so the duel Sentinel 162873 keeps its C++ AI; each swings at the other in turn.
DELETE FROM `creature` WHERE `guid` IN (12142430, 12142431);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142430, 162970, 1, 0, 0, 1, 1, 1, 10138.611, 889.006, 1416.229, 5.4851, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theren-Dion Sentinel: sparring pair A (World Edit)'),
(12142431, 162970, 1, 0, 0, 1, 1, 1, 10140.299, 887.341, 1416.269, 2.4158, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Theren-Dion Sentinel: sparring pair B (World Edit)');

DELETE FROM `creature_addon` WHERE `guid` IN (12142430, 12142431);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142430, 0, 0, 0, 1, 333, 0, ''),
(12142431, 0, 0, 0, 1, 333, 0, '');

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 162970;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-12142430, -12142431) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-12142430, 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 2600, 2600, 0, 0, 5, 36, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theren-Dion Sentinel A - Out of Combat - Play Attack 1H'),
(-12142431, 0, 0, 0, 1, 0, 100, 0, 2300, 2300, 2600, 2600, 0, 0, 5, 36, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theren-Dion Sentinel B - Out of Combat - Play Attack 1H');

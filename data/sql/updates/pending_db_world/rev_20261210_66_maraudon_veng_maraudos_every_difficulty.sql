-- Veng (13738) and Maraudos (13739), the Fifth and Fourth Kahn, are bosses of the Orange Crystals wing of Maraudon on
-- every difficulty on Ascension (combat logs of 1 and 15 Aug 2026). Here only Veng existed, on Mythic, and the friendly
-- Spirits of Veng and Maraudos stood in their place. Both now walk their spirit's path on every difficulty.
DELETE FROM `creature` WHERE `guid` IN (53970, 54684);
DELETE FROM `creature_addon` WHERE `guid` IN (53970, 54684);

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 9976349 AND `id` = 13738;

DELETE FROM `creature` WHERE `guid` = 9976350;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
    (9976350, 13739, 349, 0, 0, 7, 1, 1, 650.431, -359.596, -52.0193, 2.42527, 86400, 0, 0, 0, 0, 2, 0, 0, 0, '', 0, 0, 'Maraudos, the Orange Crystals boss, walks the path of the Spirit of Maraudos');

DELETE FROM `creature_addon` WHERE `guid` = 9976350;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
    (9976350, 546840, 0, 0, 0, 0, 3, '');

-- His kit as the logs show it: Throw at range, Sinister Strike, Fierce Blow, Mighty Spear on a player other than the
-- tank every 10 sec and Net on his target.
UPDATE `creature_template` SET `AIName` = 'SmartAI', `speed_walk` = 1 WHERE `entry` = 13739;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 13739 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(13739, 0, 9000, 0, 9, 0, 100, 0, 0, 0, 4000, 5000, 8, 40, 11, 2100445, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Maraudos - Victim within 8-40 yards (every 4-5 s) - Cast ''Throw'''),
(13739, 0, 9001, 0, 0, 0, 100, 0, 4000, 6000, 3000, 4000, 0, 0, 11, 2100169, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Maraudos - In Combat (first 4-6 s, then every 3-4 s) - Cast ''Sinister Strike'''),
(13739, 0, 9002, 0, 0, 0, 100, 0, 7000, 9000, 6000, 8000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Maraudos - In Combat (first 7-9 s, then every 6-8 s) - Custom Cast ''Fierce Blow'''),
(13739, 0, 9003, 0, 0, 0, 100, 0, 8000, 11000, 10000, 10000, 0, 0, 11, 2100723, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'Maraudos - In Combat (first 8-11 s, then every 10 s) - Cast ''Mighty Spear'' on a random non-tank'),
(13739, 0, 9004, 0, 0, 0, 100, 0, 8000, 10000, 22000, 25000, 0, 0, 11, 381444, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Maraudos - In Combat (first 8-10 s, then every 22-25 s) - Cast ''Net''');

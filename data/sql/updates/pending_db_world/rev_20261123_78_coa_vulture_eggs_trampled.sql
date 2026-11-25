-- Vulture Eggs (162925): tiny, untargetable eggs in batches of 2-3 at four nest spots around Theren-Dion (placed from
-- the user's in-game positions). Walking onto one tramples it: the trampler gets the quest credit, a Frenzied Vulture
-- (sometimes two) attacks them, and the egg breaks and respawns after 90 s.
UPDATE `creature_template` SET `unit_flags` = 33554434 WHERE `entry` = 162925;
UPDATE `creature_template_model` SET `DisplayScale` = 0.2 WHERE `CreatureID` = 162925 AND `CreatureDisplayID` = 10056;

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 9007130 AND 9007151;
DELETE FROM `creature` WHERE `guid` BETWEEN 9007130 AND 9007151 AND `id` = 162925;
DELETE FROM `creature` WHERE `guid` BETWEEN 12142010 AND 12142019;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`,
    `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`,
    `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`,
    `Comment`) VALUES
(12142010, 162925, 1, 0, 0, 1, 1, 0, 10172.946, 761.248, 1432.102, 0.69, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10171.2, 760.7)'),
(12142011, 162925, 1, 0, 0, 1, 1, 0, 10169.303, 762.152, 1432.066, 0.467, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10171.2, 760.7)'),
(12142012, 162925, 1, 0, 0, 1, 1, 0, 10170.734, 759.193, 1431.711, 5.837, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10171.2, 760.7)'),
(12142013, 162925, 1, 0, 0, 1, 1, 0, 10159.051, 792.468, 1431.178, 2.53, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10158.1, 790.7)'),
(12142014, 162925, 1, 0, 0, 1, 1, 0, 10156.257, 788.898, 1432.296, 3.687, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10158.1, 790.7)'),
(12142015, 162925, 1, 0, 0, 1, 1, 0, 10203.552, 905.597, 1448.219, 0.69, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10201.8, 905.1)'),
(12142016, 162925, 1, 0, 0, 1, 1, 0, 10199.909, 906.501, 1447.192, 0.467, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10201.8, 905.1)'),
(12142017, 162925, 1, 0, 0, 1, 1, 0, 10201.340, 903.542, 1448.521, 5.837, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10201.8, 905.1)'),
(12142018, 162925, 1, 0, 0, 1, 1, 0, 10156.997, 952.987, 1427.062, 2.53, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10156.1, 951.2)'),
(12142019, 162925, 1, 0, 0, 1, 1, 0, 10154.203, 949.417, 1426.731, 3.687, 90, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Theren-Dion: Vulture Egg near (10156.1, 951.2)');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 162925 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`,
    `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
    `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
    `target_y`, `target_z`, `target_o`, `comment`) VALUES
(162925, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vulture Egg - On Reset - Set Passive'),
(162925, 0, 1, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vulture Egg - On Reset - Stop Auto Attack'),
(162925, 0, 2, 0, 10, 0, 50, 0, 2, 1, 0, 0, 1, 0, 12, 162874, 4, 60000, 1, 0, 0, 202, 3, 1, 1, 0, 0, 0, 0, 0, 'Vulture Egg - Player Tramples It - 50% a second Frenzied Vulture to attack the trampler'),
(162925, 0, 3, 4, 10, 0, 100, 0, 2, 1, 0, 0, 1, 0, 33, 162925, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Vulture Egg - Player Tramples It - Quest Credit Vulture Egg destroyed'),
(162925, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 162874, 4, 60000, 1, 0, 0, 202, 3, 1, 1, 0, 0, 0, 0, 0, 'Vulture Egg - Linked - Summon a Frenzied Vulture beside the egg to attack the trampler'),
(162925, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vulture Egg - Linked - Break');

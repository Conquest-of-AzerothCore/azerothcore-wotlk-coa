-- Pak Thunderhoof <Stormbringer Trainer> (602772) stands where the live game shows him in Dolanaar, on Kal's stock spot
-- by the moonwell; Kal (3602) moves a few yards onto the open ground beside it so both trainers stay.
DELETE FROM `creature` WHERE `guid` = 12142418;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142418, 602772, 1, 0, 0, 1, 1, 1, 9741.91, 966, 1293.78, 5.35816, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Pak Thunderhoof: Dolanaar moonwell (live screenshot)');

UPDATE `creature` SET `position_x` = 9746.5, `position_y` = 963.5, `position_z` = 1292.97 WHERE `guid` = 46189 AND `id` = 3602;

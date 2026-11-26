-- Lokirus Veinspiller <Bloodmage Trainer> (602920) in Dolanaar where the live footage shows him (j1IALEURrI8 1:48:06;
-- user position); his Darnassus spawn stays for now, as with the other Dolanaar trainers.
DELETE FROM `creature` WHERE `guid` = 12142444;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142444, 602920, 1, 0, 0, 1, 1, 1, 9811.548, 979.5557, 1309.299, 0.6446789, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Lokirus Veinspiller: Dolanaar (live footage, user position)');

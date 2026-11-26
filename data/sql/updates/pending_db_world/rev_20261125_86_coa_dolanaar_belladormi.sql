-- Belladormi <Chronomancer Trainer> (602821) in Dolanaar where the live footage shows her (j1IALEURrI8 1:48:02; user
-- position); her Darnassus spawn stays for now, as with Pak, Ty'lera and Shayla.
DELETE FROM `creature` WHERE `guid` = 12142442;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142442, 602821, 1, 0, 0, 1, 1, 1, 9823.696, 997.2613, 1309.2996, 4.222959, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Belladormi: Dolanaar (live footage, user position)');

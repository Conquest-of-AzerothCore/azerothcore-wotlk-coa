-- Shayla Runewander <Runemaster Trainer> (602911) in Dolanaar where the live footage shows her (user position); her
-- Craftsmen's Terrace spawn stays.
DELETE FROM `creature` WHERE `guid` = 12142441;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142441, 602911, 1, 0, 0, 1, 1, 1, 9887.851, 899.8937, 1306.3016, 0.1193, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Shayla Runewander: Dolanaar (live footage, user position)');

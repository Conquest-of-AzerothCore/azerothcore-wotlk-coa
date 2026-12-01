-- Zeltur'atha the Exile <Knight of Xoroth Trainer> (602780) in Dolanaar where the live footage shows him
-- (j1IALEURrI8 1:48:54; user position); his Darnassus spawn stays for now, as with the other Dolanaar trainers.
DELETE FROM `creature` WHERE `guid` = 12142445;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142445, 602780, 1, 0, 0, 1, 1, 1, 9893.378, 924.501, 1306.7599, 3.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Zeltur''atha the Exile: Dolanaar (live footage, user position)');

-- Corinthia the Templar <Templar Trainer> (602801) in Dolanaar at the user's rough spot from live footage; her
-- Darnassus spawn stays for now, as with the other Dolanaar trainers.
DELETE FROM `creature` WHERE `guid` = 12142443;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142443, 602801, 1, 0, 0, 1, 1, 1, 9878.545, 846.3237, 1311.777, 1.5235, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Corinthia the Templar: Dolanaar (live footage, user rough position)');

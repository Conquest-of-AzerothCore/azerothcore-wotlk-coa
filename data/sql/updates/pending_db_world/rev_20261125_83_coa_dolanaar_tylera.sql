-- Moonpriest Ty'lera <Starcaller Trainer> (650326) in Dolanaar where the live footage shows her (user position); her
-- Temple of the Moon spawn stays, as with Pak Thunderhoof.
DELETE FROM `creature` WHERE `guid` = 12142440;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142440, 650326, 1, 0, 0, 1, 1, 1, 9879.905, 894.085, 1307.2, 2.8776, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Moonpriest Ty''lera: Dolanaar (live footage, user position)');

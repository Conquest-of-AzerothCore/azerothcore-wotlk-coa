-- Out of Mind, Out of Sight (255103): an invisible trigger on the Menethil dock where the phased Zanlarin Runestar
-- stands carries the stock floating blue rune aura, a hint for players who have not put on the Mindshield Ring
DELETE FROM `creature` WHERE `guid` = 12142448;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142448, 15384, 0, 11, 150, 1, 1, 0, -3723.04, -616.655, 5.472, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Menethil dock hint for Zanlarin Runestar (255103)');

DELETE FROM `creature_addon` WHERE `guid` = 12142448;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142448, 0, 0, 0, 1, 0, 0, '43866');

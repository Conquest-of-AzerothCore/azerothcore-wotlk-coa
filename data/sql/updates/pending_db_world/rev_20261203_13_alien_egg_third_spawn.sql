-- #10126 Alien Egg (4821): the quest marks two search areas in Thousand Needles, but both Alien Egg spawns (175565,
-- guids 17196 and 17197) stand in the first, so the second area held no egg. pfQuest and Questie (WotLK data) list a
-- third egg at zone 37.6, 56.1, which through WorldMapArea 61 is the centre of the second quest_poi area. Respawn,
-- animation and state follow the two existing eggs.
DELETE FROM `gameobject` WHERE `guid` = 9004821 AND `id` = 175565;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(9004821, 175565, 1, 400, 0, 1, 1, -5612.0, -2087.4, -64.09, 0, 0, 0, 0, 1, 300, 100, 1);

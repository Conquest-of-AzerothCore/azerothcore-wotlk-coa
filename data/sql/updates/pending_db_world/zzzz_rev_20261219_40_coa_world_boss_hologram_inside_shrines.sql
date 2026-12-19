-- The hologram that stands above each world boss shrine outside also stands above the shrine inside the boss map:
-- Setis (880), Lord Kazzak (882) and Kaldros Depthbreaker (884), five yards over the shrine like the others.
DELETE FROM `creature` WHERE `guid` IN (9781604, 9781605, 9781606);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`,
  `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(9781604, 978062, 880, 0, 0, 15, 1, -8098.0, 1668.0, 17.9, 0, 300, 0, 0),
(9781605, 978074, 882, 10237, 10237, 15, 1, -12564.0, -2377.0, 58.65, 2.5682, 300, 0, 0),
(9781606, 978081, 884, 10240, 10240, 15, 1, -4746.0, 2462.0, -77.41, 0, 300, 0, 0);

-- Alestone Estate. Part 15 of the Troll Venomancer playthrough, ZbM6Ocee0y0 at 1:24:05.
-- Tallow offers both introductions upstairs by the bench and the mountain painting.
-- Move only the stationary Tallow in the adjoining bedroom. Preserve his sword and quest 676.
UPDATE `creature`
SET `position_x` = 8.72, `position_y` = -946.63, `position_z` = 63.29, `orientation` = 2.08
WHERE `guid` = 15534 AND `id` = 2770 AND `map` = 0 AND `MovementType` = 0
  AND `position_x` BETWEEN 17.45 AND 17.55 AND `position_y` BETWEEN -948.55 AND -948.45
  AND `position_z` BETWEEN 63.25 AND 63.35;

DELETE FROM `creature_queststarter` WHERE `quest` IN (255110);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(2770, 255110);

DELETE FROM `creature_questender` WHERE `quest` IN (255110);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(100202, 255110);

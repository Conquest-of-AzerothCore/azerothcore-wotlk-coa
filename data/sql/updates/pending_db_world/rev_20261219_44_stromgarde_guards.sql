-- Stromgarde. Keep the existing scripts, phases, quest credit and patrol types.
START TRANSACTION;

-- Barracks. Keep the Vindicator on the rug and clear of the beds.
UPDATE `creature`
SET `position_x` = -1547.07256, `position_y` = -1662.137742, `position_z` = 73.482954, `orientation` = 4.431234, `wander_distance` = 1.25
WHERE `guid` = 11410 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 5
  AND ABS(`position_x` + 1544.1) < 0.001 AND ABS(`position_y` + 1660.66) < 0.001
  AND ABS(`position_z` - 73.5835) < 0.001 AND ABS(`orientation` - 0.45344) < 0.001;

-- Inn. Keep the Troll Hunter in the side aisle and off the hearth.
UPDATE `creature`
SET `position_x` = -1607.692607, `position_y` = -1651.242443, `position_z` = 68.238498, `orientation` = 5.902622, `wander_distance` = 1
WHERE `guid` = 14612 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` + 1608.8) < 0.001 AND ABS(`position_y` + 1651.05) < 0.001
  AND ABS(`position_z` - 68.1707) < 0.001 AND ABS(`orientation` - 3.14862) < 0.001;

-- Inn kitchen. Stand beside the chopping block.
UPDATE `creature`
SET `position_x` = -1589.415973, `position_y` = -1630.122321, `position_z` = 68.222445, `orientation` = 5.402622
WHERE `guid` = 14611 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1586.1) < 0.001 AND ABS(`position_y` + 1628.74) < 0.001
  AND ABS(`position_z` - 68.7233) < 0.001 AND ABS(`orientation` - 5.60115) < 0.001;

-- Smithy. Move the Troll Hunter to the weapon rack opposite the furnace.
UPDATE `creature`
SET `position_x` = -1639.12182, `position_y` = -1658.208566, `position_z` = 69.662993, `orientation` = 2.836408
WHERE `guid` = 14608 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1645.01) < 0.001 AND ABS(`position_y` + 1660.96) < 0.001
  AND ABS(`position_z` - 69.0798) < 0.001 AND ABS(`orientation` - 4.98349) < 0.001;

-- Smithy. Use the same floor beside the furnace in both phases.
UPDATE `creature`
SET `position_x` = -1645.959626, `position_y` = -1659.948023, `position_z` = 69.676277, `orientation` = 0.616408
WHERE `guid` = 12834001 AND `id` = 255347 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1640.28) < 0.001 AND ABS(`position_y` + 1660.76) < 0.001
  AND ABS(`position_z` - 69.642) < 0.001 AND ABS(`orientation` - 2.18) < 0.001;
UPDATE `creature`
SET `position_x` = -1645.959626, `position_y` = -1659.948023, `position_z` = 69.676277, `orientation` = 0.616408
WHERE `guid` = 12834038 AND `id` = 255416 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1640.28) < 0.001 AND ABS(`position_y` + 1660.76) < 0.001
  AND ABS(`position_z` - 69.642) < 0.001 AND ABS(`orientation` - 2.18) < 0.001;

-- Longhouse. Guard the aisle between the wardrobes and bunks.
UPDATE `creature`
SET `position_x` = -1504.1627, `position_y` = -1724.596227, `position_z` = 68.626884, `orientation` = 3.932388
WHERE `guid` = 14620 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1504.05) < 0.001 AND ABS(`position_y` + 1722.82) < 0.001
  AND ABS(`position_z` - 69.0807) < 0.001 AND ABS(`orientation` - 5.71604) < 0.001;

-- Keep the two outdoor patrols clear of the longhouse walls.
UPDATE `creature`
SET `position_z` = 67.019121, `wander_distance` = 3.75
WHERE `guid` = 14622 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` + 1522.76) < 0.001 AND ABS(`position_y` + 1760.03) < 0.001
  AND ABS(`position_z` - 67.1573) < 0.001 AND ABS(`orientation` - 0.486498) < 0.001;
UPDATE `creature`
SET `position_z` = 67.956035, `wander_distance` = 1.5
WHERE `guid` = 14626 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 3
  AND ABS(`position_x` + 1504.84) < 0.001 AND ABS(`position_y` + 1762.03) < 0.001
  AND ABS(`position_z` - 68.7862) < 0.001 AND ABS(`orientation` - 4.02844) < 0.001;

-- Set the remaining raised or sunken posts on the local walking surface.
UPDATE `creature`
SET `position_z` = 69.261001
WHERE `guid` = 14610 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1649.05) < 0.001 AND ABS(`position_y` + 1706.52) < 0.001
  AND ABS(`position_z` - 69.1256) < 0.001 AND ABS(`orientation` - 5.74404) < 0.001;
UPDATE `creature`
SET `position_z` = 68.109565
WHERE `guid` = 14614 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1651.96) < 0.001 AND ABS(`position_y` + 1628.02) < 0.001
  AND ABS(`position_z` - 68.8343) < 0.001 AND ABS(`orientation` - 2.47161) < 0.001;
UPDATE `creature`
SET `position_z` = 67.138241
WHERE `guid` = 14617 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1563.03) < 0.001 AND ABS(`position_y` + 1714.86) < 0.001
  AND ABS(`position_z` - 67.3969) < 0.001 AND ABS(`orientation` - 3.92116) < 0.001;
UPDATE `creature`
SET `position_z` = 67.895679
WHERE `guid` = 14618 AND `id` = 2585 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1528.26) < 0.001 AND ABS(`position_y` + 1689.72) < 0.001
  AND ABS(`position_z` - 68.897) < 0.001 AND ABS(`orientation` - 4.81189) < 0.001;
UPDATE `creature`
SET `position_z` = 68.086693
WHERE `guid` = 14623 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1545.08) < 0.001 AND ABS(`position_y` + 1744.71) < 0.001
  AND ABS(`position_z` - 68.4095) < 0.001 AND ABS(`orientation` - 5.65337) < 0.001;
UPDATE `creature`
SET `position_z` = 68.565853
WHERE `guid` = 14630 AND `id` = 2583 AND `map` = 0 AND `MovementType` = 1 AND `wander_distance` = 3
  AND ABS(`position_x` + 1542.16) < 0.001 AND ABS(`position_y` + 1773.03) < 0.001
  AND ABS(`position_z` - 68.7674) < 0.001 AND ABS(`orientation` - 4.79417) < 0.001;

-- Crypt. Weston looks across the chamber, Alaric watches the stairs and Nevlin turns toward Alaric.
UPDATE `creature`
SET `orientation` = 5.88
WHERE `guid` = 11527 AND `id` = 2781 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1578.81) < 0.001 AND ABS(`position_y` + 1913.16) < 0.001
  AND ABS(`position_z` - 47.4377) < 0.001 AND ABS(`orientation` - 3.47247) < 0.001;
UPDATE `creature`
SET `orientation` = 4.87
WHERE `guid` = 11531 AND `id` = 2782 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1565.7) < 0.001 AND ABS(`position_y` + 1909.84) < 0.001
  AND ABS(`position_z` - 47.4377) < 0.001 AND ABS(`orientation` - 3.34318) < 0.001;
UPDATE `creature`
SET `orientation` = 2.52
WHERE `guid` = 11532 AND `id` = 2780 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1560.81) < 0.001 AND ABS(`position_y` + 1918.54) < 0.001
  AND ABS(`position_z` - 47.1491) < 0.001 AND ABS(`orientation` - 2.87929) < 0.001;

-- Alaric after his return to the crypt. Leave the fallen actors alone.
UPDATE `creature`
SET `orientation` = 4.65
WHERE `guid` = 12834021 AND `id` = 255396 AND `map` = 0 AND `MovementType` = 0
  AND ABS(`position_x` + 1564.03) < 0.001 AND ABS(`position_y` + 1910.75) < 0.001
  AND ABS(`position_z` - 47.338) < 0.001 AND ABS(`orientation` - 2.72) < 0.001;

-- Stromgarde Has Fallen. Keep the fourth informant pin with the smith.
UPDATE `quest_poi_points` SET `X` = -1646, `Y` = -1660
WHERE `QuestID` = 255091 AND `Idx1` = 4 AND `Idx2` = 0 AND `X` = -1640 AND `Y` = -1661;

-- Two adjoining sets of burning logs on the soot patch. These stock cooking fires have no damage script.
DELETE FROM `gameobject`
WHERE `map` = 0 AND `Comment` = 'Stromgarde inn - Main hearth'
  AND (`guid`, `id`) IN ((12834011, 3797), (12834012, 3798));
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`,
 `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12834011, 3797, 0, 45, 324, -1606.151187, -1642.573485, 68.233509, 4.002622, -0.908751092, 0.417338535, 900, 100, 1, 'Stromgarde inn - Main hearth'),
(12834012, 3798, 0, 45, 324, -1607.177074, -1643.353265, 68.216787, 0.861029, 0.417338535, 0.908751092, 900, 100, 1, 'Stromgarde inn - Main hearth');

COMMIT;

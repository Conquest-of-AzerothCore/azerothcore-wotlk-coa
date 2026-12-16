-- #14174, #15155: Dustwallow Tree 8001144 (rev_20260928_82) stood in Mulgore by the harpies.
DELETE FROM `gameobject`
WHERE `guid` = 8001144 AND `id` = 1244625 AND `map` = 1 AND `position_x` BETWEEN -2442.9 AND -2442.7;
DELETE FROM `gameobject_addon` WHERE `guid` = 8001144;

-- #14575: Dustwallow Tree 8001138 (rev_20260928_82) stood in Mulgore's Rolling Plains.
DELETE FROM `gameobject`
WHERE `guid` = 8001138 AND `id` = 1244625 AND `map` = 1 AND `position_x` BETWEEN -2700.3 AND -2700.1;
DELETE FROM `gameobject_addon` WHERE `guid` = 8001138;

-- #14113, #15155: Dustwallow Tree 8001133 (rev_20260928_82) stood along the Mulgore/Barrens border ridge.
DELETE FROM `gameobject`
WHERE `guid` = 8001133 AND `id` = 1244625 AND `map` = 1 AND `position_x` BETWEEN -2269.4 AND -2269.1;
DELETE FROM `gameobject_addon` WHERE `guid` = 8001133;

-- #15481: Dun Morogh Tree 8000226 (rev_20260928_82) was stacked at the exact position of Wetlands Tree 8001096.
DELETE FROM `gameobject`
WHERE `guid` = 8000226 AND `id` = 244620 AND `map` = 0 AND `position_x` BETWEEN -4103.4 AND -4103.2;
DELETE FROM `gameobject_addon` WHERE `guid` = 8000226;

-- #15491: Tirisfal Tree 8000434 (rev_20260928_82) stood in Western Plaguelands.
DELETE FROM `gameobject`
WHERE `guid` = 8000434 AND `id` = 244624 AND `map` = 0 AND `position_x` BETWEEN 1643.3 AND 1643.6;
DELETE FROM `gameobject_addon` WHERE `guid` = 8000434;

-- #15945: Arathi Tree 8001300 (rev_20260928_82) stood in Hillsbrad Foothills.
DELETE FROM `gameobject`
WHERE `guid` = 8001300 AND `id` = 1244638 AND `map` = 0 AND `position_x` BETWEEN -532.8 AND -532.6;
DELETE FROM `gameobject_addon` WHERE `guid` = 8001300;

-- #15948: Plagueland Tree 8000522 (rev_20260928_82) stood in Alterac Mountains near Chillwind Point.
DELETE FROM `gameobject`
WHERE `guid` = 8000522 AND `id` = 244626 AND `map` = 0 AND `position_x` BETWEEN 633.4 AND 633.7;
DELETE FROM `gameobject_addon` WHERE `guid` = 8000522;

-- #15167: Hinterland Tree 8000315 (rev_20260928_82) stood in Arathi Highlands.
DELETE FROM `gameobject`
WHERE `guid` = 8000315 AND `id` = 244622 AND `map` = 0 AND `position_x` BETWEEN -1025.9 AND -1025.6;
DELETE FROM `gameobject_addon` WHERE `guid` = 8000315;

-- #15020: Dun Morogh Tree 8000264 (rev_20260928_82) floated +3.95 yd above ground in Thelsamar (Loch Modan).
DELETE FROM `gameobject`
WHERE `guid` = 8000264 AND `id` = 244620 AND `map` = 0 AND `position_x` BETWEEN -5378.4 AND -5378.1;
DELETE FROM `gameobject_addon` WHERE `guid` = 8000264;

-- #15096: Teldrassil Tree 8000791 (rev_20260928_82) spawned underwater inside Lake Al'Ameth in Teldrassil.
DELETE FROM `gameobject`
WHERE `guid` = 8000791 AND `id` = 244632 AND `map` = 1 AND `position_x` BETWEEN 9545.8 AND 9546.1;
DELETE FROM `gameobject_addon` WHERE `guid` = 8000791;

-- #13754: Felwood Tree 8000830 (rev_20260928_82) lay 11.71 yd under server ground (347.638 vs floorZ 359.344).
UPDATE `gameobject` SET `position_z` = 359.344
WHERE `guid` = 8000830 AND `id` = 244633 AND `map` = 1 AND `position_z` BETWEEN 347.5 AND 347.8;

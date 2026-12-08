-- Aloof Tauren's Herbs (entry 254521) exists once on the realm, in the tent by Seer Graytongue (#15058): the
-- realm-map pass added a second copy at a misplaced Red Cloud Mesa atlas marker.
DELETE FROM `gameobject`
WHERE `guid` = 6941392 AND `id` = 254521 AND `map` = 1
  AND `position_x` BETWEEN -3358.85 AND -3358.75 AND `position_y` BETWEEN -579.45 AND -579.35;

-- Boulder Greaves (pickup 6941479) belongs inside the Boulderslide Ravine cave where the realm's Stolen Boots lay
-- (#15125, #11310); the realm-map marker had put it on the mountain surface above the cave.
UPDATE `gameobject` SET `position_x` = -236.957, `position_y` = 92.119, `position_z` = 96.612
WHERE `guid` = 6941479 AND `id` = 1345017 AND `map` = 1
  AND `position_x` BETWEEN -241.4 AND -241.2 AND `position_y` BETWEEN 71.6 AND 71.8
  AND `position_z` BETWEEN 177.67 AND 177.69;

-- Useless Racing Parts (Engine Safety Belt pickup 6941702) sat inside the goblin hut wall in the Shimmering Flats
-- (#15140): the realm-map marker moved it 4.9 yd off its realm-dump spot on the hut floor.
UPDATE `gameobject` SET `position_x` = -6228.86, `position_y` = -3956.29
WHERE `guid` = 6941702 AND `id` = 97135 AND `map` = 1
  AND `position_x` BETWEEN -6225.25 AND -6225.15 AND `position_y` BETWEEN -3953.05 AND -3952.95
  AND `position_z` BETWEEN -57.98 AND -57.96;

-- Moltengore Spaulders pickup (6940761) sat 0.27 yd under the Grinding Quarry floor and could not be opened
-- (#15141): restore its realm-dump spot, about 0.1 yd above the floor.
UPDATE `gameobject` SET `position_x` = -7420.24, `position_y` = -890.24, `position_z` = 172.714
WHERE `guid` = 6940761 AND `id` = 254661 AND `map` = 0
  AND `position_x` BETWEEN -7419.45 AND -7419.35 AND `position_y` BETWEEN -889.95 AND -889.85
  AND `position_z` BETWEEN 172.07 AND 172.09;

-- Bloodied Pants (Scarlet Supplies 340116, guid 6940146) stood 7.3 yd outside its Western Plaguelands guard tower on
-- the rounded realm-map marker (#15013): restore the first-pass realm-dump spot inside the tower.
UPDATE `gameobject` SET `position_x` = 2685.258, `position_y` = -1950.223, `position_z` = 72.156
WHERE `guid` = 6940146 AND `id` = 340116 AND `map` = 0
  AND `position_x` BETWEEN 2678.15 AND 2678.25 AND `position_y` BETWEEN -1948.55 AND -1948.45
  AND `position_z` BETWEEN 72.15 AND 72.16;

-- Arlithrien Moon Orb (515430, guid 6941414) floated 1.45 yd over Teldrassil's ground 3.4 yd off the moonwell rim
-- (#15093): restore the first-pass realm-dump spot on the rim.
UPDATE `gameobject` SET `position_x` = 9550.5, `position_y` = 1649.86, `position_z` = 1301.02
WHERE `guid` = 6941414 AND `id` = 515430 AND `map` = 1
  AND `position_x` BETWEEN 9547.45 AND 9547.55 AND `position_y` BETWEEN 1648.25 AND 1648.35
  AND `position_z` BETWEEN 1301.01 AND 1301.03;

-- Hive Regal Claw (1345071, guid 6941838) stood on the terrain about 213 yd above Hive'Regal (#15133): the realm-map
-- pass took the ADT height. It goes down to the server's ground height at its spot on the hive floor (the -84.732 that
-- 2026_09_23_03 took from a Slavemaker 16 yd away leaves it 0.69 yd in the air there).
UPDATE `gameobject` SET `position_z` = -85.423
WHERE `guid` = 6941838 AND `id` = 1345071 AND `map` = 1
  AND `position_x` BETWEEN -8279.2 AND -8278.2 AND `position_y` BETWEEN 555.9 AND 556.9
  AND `position_z` BETWEEN 128.5 AND 128.7;

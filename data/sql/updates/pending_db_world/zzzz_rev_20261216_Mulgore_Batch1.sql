-- Ascended Tools changes (2026-12-16): 28 changes
-- Consolidated SQL (10 statements)
-- ============================================================
-- SHARED CLEANUP (deleted gameobjects)
-- ============================================================
DELETE FROM `linked_respawn`
  WHERE (`guid`       IN (6960217) AND `linkType` IN (2,3))
     OR (`linkedGuid` IN (6960217) AND `linkType` IN (1,2));

DELETE FROM `smart_scripts`
  WHERE (`source_type` = 1 AND `entryorguid` IN (-6960217));

DELETE FROM `spawn_group`
  WHERE (`spawnType` = 1 AND `spawnId` IN (6960217));

-- ============================================================
-- DELETED GAMEOBJECTS
-- 6960217 The "Kodo Egg"
-- ============================================================
DELETE FROM `gameobject_addon`      WHERE `guid` IN (6960217);
DELETE FROM `game_event_gameobject` WHERE `guid` IN (6960217);
DELETE FROM `pool_gameobject`       WHERE `guid` IN (6960217);
DELETE FROM `gameobject`            WHERE `guid` IN (6960217);

-- ============================================================
-- GAMEOBJECT TEMPLATE SIZES (2)
-- ============================================================
UPDATE `gameobject_template` SET `size` = 0.5 WHERE `entry` = 90218;  -- Large Kodo Bone
UPDATE `gameobject_template` SET `size` = 1.3 WHERE `entry` = 254521; -- Aloof Tauren's Herbs

-- ============================================================
-- MOVED GAMEOBJECTS (25)
-- ============================================================
UPDATE `gameobject` g
JOIN (
            SELECT 6942198 AS guid, -995.9842 AS x, 594.9960 AS y, 85.5003 AS z, 2.7506 AS o, 0.049761 AS r0, 0.772080 AS r1, 0.585041 AS r2, 0.243193 AS r3 -- Wind Control Rod
  UNION ALL SELECT 6941785, -1069.6074,   564.7220,  62.9927, 2.3048,  0.346399,  0.124896,  0.876600, 0.309808 -- Withered Crossbow
  UNION ALL SELECT 6941496, -1516.4572,   370.1000,  62.9609, 3.8211, -0.115945,  0.028036, -0.938264, 0.324702 -- Bristleback Staff
  UNION ALL SELECT 6942271, -1710.5000,   198.0000,  16.7188, 4.7434,  0.078796,  0.081278, -0.691588, 0.713366 -- Sunchaser Blade
  UNION ALL SELECT 6941669, -1897.6000,   349.3395, 106.2710, 5.7728,  0.000000,  0.000000, -0.252432, 0.967615 -- Pilfered Bloodhoof Bow
  UNION ALL SELECT 6941423, -1952.6000,   440.9272, 133.8004, 4.2157,  0.366687, -0.657892, -0.552199, 0.357484 -- Rough Axe
  UNION ALL SELECT 6942035, -2190.0000,  -111.9954,  -4.7840, 0.8683,  0.675177,  0.288587,  0.307190, 0.605383 -- Leaning Greatsword
  UNION ALL SELECT 6941460, -2391.3635,   300.8000,  65.6006, 2.6817,  0.000000,  0.000000,  0.973675, 0.227940 -- Bloodied Torn Bracers
  UNION ALL SELECT 6942021, -2387.5308,   477.4836,  51.6868, 4.0406,  0.094969, -0.196859, -0.878894, 0.423996 -- Leather Cape
  UNION ALL SELECT 6942321, -2410.4109,   338.9188,  65.8430, 0.5803,  0.030342, -0.086433,  0.285286, 0.954055 -- Gregan Tanning Rack
  UNION ALL SELECT 6941703, -2380.6873,   391.7885,  68.2426, 1.2380,  0.157499, -0.221075,  0.558448, 0.783872 -- Everdark Shard
  UNION ALL SELECT 6941384, -3056.9485,    95.5675,  77.9080, 3.9341,  0.101520, -0.242650, -0.890031, 0.372370 -- Forgotten Sack
  UNION ALL SELECT 6941898, -3036.3181,  -187.2000,  60.6860, 1.1515,  0.000000,  0.000000,  0.544460, 0.838787 -- Large Kodo Bone
  UNION ALL SELECT 6941391, -3428.0439,  -162.7072, 105.4121, 0.3169,  0.000000,  0.000000,  0.157803, 0.987471 -- Aloof Tauren's Herbs
  UNION ALL SELECT 6941395, -3371.1299,  -995.5800, 108.9122, 0.9836, -0.598117, -0.246832,  0.407506, 0.644413 -- Ancestor's Axe
  UNION ALL SELECT 6942312, -2923.3269, -1280.6266,  72.7756, 5.5742, -0.095995,  0.035528, -0.345270, 0.932905 -- Thornmantle Quills
  UNION ALL SELECT 6941409, -2942.8914, -1001.1089,  55.4844, 2.4126,  0.575774,  0.173394,  0.796786, 0.059587 -- Apprentice Staff
  UNION ALL SELECT 6942426, -2644.6742, -1330.0062,   9.8068, 2.9738,  0.033716, -0.295693,  0.949666, 0.097789 -- Matriarch Windfury Claw
  UNION ALL SELECT 6941639, -1727.5000, -1255.2000, 113.4360, 0.0960,  0.695836, -0.027649,  0.093414, 0.711563 -- Discarded Wagon Wheel
  UNION ALL SELECT 6970023, -1470.1608,  -983.4100, 148.6200, 0.0000,  0.000000,  0.000000,  0.000000, 1.000000 -- Forgotten Sack
  UNION ALL SELECT 6942369, -1467.6120, -1074.9394, 142.9725, 0.0000,  0.000000,  0.000000,  0.000000, 1.000000 -- Unclaimed Sack
  UNION ALL SELECT 6941889, -1600.2000,  -572.9000, -45.9738, 3.1195,  0.165038, -0.001820,  0.986226, 0.010873 -- Covered Relic
  UNION ALL SELECT 6942242,  -753.5307,  -154.1720, -27.2050, 6.2366, -0.711357,  0.022712, -0.010159, 0.702391 -- Steppereaver Hatchet
  UNION ALL SELECT 6942427, -1941.6879,  -342.6464,  -1.4473, 3.6155, -0.003289, -0.014260, -0.971936, 0.234789 -- Windhoof Totem
  UNION ALL SELECT 6941920, -2404.2766,  -324.9251, -12.7995, 2.6970,  0.262915,  0.220658,  0.927580, 0.147582 -- Long Fishing Spear
) v ON v.guid = g.guid
SET g.`position_x` = v.x, g.`position_y` = v.y, g.`position_z` = v.z, g.`orientation` = v.o,
    g.`rotation0` = v.r0, g.`rotation1` = v.r1, g.`rotation2` = v.r2, g.`rotation3` = v.r3;
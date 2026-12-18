-- Desolace Worldforged batch (Ascended Tools placements, 2026-12-17): 40 changes.
-- Named to sort after zzzz_rev_20261217_15744_coa_worldforged_objects_batch7.sql, which also sets
-- position_z of guids 6941591 and 6941532; this file must run after it so X/Y/Z land together.

-- moved gameobject 6941376 Abandoned Boots
UPDATE `gameobject` SET `position_x` = 13.2000, `position_y` = 1768.8398, `position_z` = 120.4853,
    `orientation` = 5.6536, `rotation0` = 0.048252, `rotation1` = 0.085068, `rotation2` = -0.309911,
    `rotation3` = 0.945722 WHERE `guid` = 6941376 AND `id` = 254259 AND `map` = 1;

-- moved gameobject 6942090 Overlook Cache
UPDATE `gameobject` SET `position_x` = 57.1251, `position_y` = 2121.0456, `position_z` = 135.2272,
    `orientation` = 3.3263, `rotation0` = -0.092442, `rotation1` = -0.106479, `rotation2` = -0.984815,
    `rotation3` = 0.101268 WHERE `guid` = 6942090 AND `id` = 254312 AND `map` = 1;

-- moved gameobject 6942455 Rusted Sword
UPDATE `gameobject` SET `position_x` = 24.3000, `position_y` = 2547.3999, `position_z` = -77.0616,
    `orientation` = 0.9834, `rotation0` = -0.590809, `rotation1` = -0.307176, `rotation2` = 0.358602,
    `rotation3` = 0.654211 WHERE `guid` = 6942455 AND `id` = 254280 AND `map` = 1;

-- moved gameobject 6941997 Offering to Azshara
UPDATE `gameobject` SET `position_x` = 252.8069, `position_y` = 2964.5944, `position_z` = 4.3349,
    `orientation` = 1.8377, `rotation0` = -0.525412, `rotation1` = 0.401053, `rotation2` = 0.596487,
    `rotation3` = 0.455305 WHERE `guid` = 6941997 AND `id` = 254277 AND `map` = 1;

-- set gameobject template 254277 size of Offering to Azshara
UPDATE `gameobject_template` SET `size` = 0.438 WHERE `entry` = 254277;

-- moved gameobject 6942009 Orb of Dawn
UPDATE `gameobject` SET `position_x` = -359.0330, `position_y` = 2486.3301, `position_z` = 77.0470,
    `orientation` = 4.3086, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.834546,
    `rotation3` = 0.550938 WHERE `guid` = 6942009 AND `id` = 254283 AND `map` = 1;

-- moved gameobject 6941516 Crate of Mining Supplies
UPDATE `gameobject` SET `position_x` = -479.8000, `position_y` = 1817.0889, `position_z` = 94.1716,
    `orientation` = 1.2850, `rotation0` = -0.052237, `rotation1` = 0.058902, `rotation2` = 0.597770,
    `rotation3` = 0.797793 WHERE `guid` = 6941516 AND `id` = 254262 AND `map` = 1;

-- moved gameobject 6941965 Moonglow Bag
UPDATE `gameobject` SET `position_x` = 217.2098, `position_y` = 1335.5056, `position_z` = 193.6912,
    `orientation` = 4.9114, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.633352,
    `rotation3` = 0.773864 WHERE `guid` = 6941965 AND `id` = 254265 AND `map` = 1;

-- moved gameobject 6941811 Hatefury Skull Totem
UPDATE `gameobject` SET `position_x` = -250.9122, `position_y` = 1053.2643, `position_z` = 89.5370,
    `orientation` = 0.5687, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.280514,
    `rotation3` = 0.959850 WHERE `guid` = 6941811 AND `id` = 254267 AND `map` = 1;

-- moved gameobject 6941569 Circlet of Desolation
UPDATE `gameobject` SET `position_x` = -422.8000, `position_y` = 1122.2167, `position_z` = 96.1076,
    `orientation` = 1.9227, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.819971,
    `rotation3` = 0.572405 WHERE `guid` = 6941569 AND `id` = 254270 AND `map` = 1;

-- moved gameobject 6942174 Caravan Crate
UPDATE `gameobject` SET `position_x` = -93.0207, `position_y` = 1688.7400, `position_z` = 88.6633,
    `orientation` = 4.1496, `rotation0` = 0.066787, `rotation1` = -0.000618, `rotation2` = -0.874620,
    `rotation3` = 0.480186 WHERE `guid` = 6942174 AND `id` = 254260 AND `map` = 1;

-- moved gameobject 6941739 Flamescoured Bow
UPDATE `gameobject` SET `position_x` = -331.6251, `position_y` = 1658.4566, `position_z` = 125.7621,
    `orientation` = 3.8469, `rotation0` = -0.216783, `rotation1` = 0.588996, `rotation2` = -0.730603,
    `rotation3` = 0.268902 WHERE `guid` = 6941739 AND `id` = 254261 AND `map` = 1;

-- moved gameobject 6942093 Sack of Ritual Attire
UPDATE `gameobject` SET `position_x` = -363.2000, `position_y` = 1760.8000, `position_z` = 139.2252,
    `orientation` = 3.9373, `rotation0` = -0.130521, `rotation1` = 0.053274, `rotation2` = -0.916524,
    `rotation3` = 0.374313 WHERE `guid` = 6942093 AND `id` = 254263 AND `map` = 1;

-- moved gameobject 6941445 Blade of Thunder
UPDATE `gameobject` SET `position_x` = -394.8160, `position_y` = 1853.2300, `position_z` = 129.6993,
    `orientation` = 2.6889, `rotation0` = 0.552330, `rotation1` = 0.431936, `rotation2` = -0.658375,
    `rotation3` = 0.273686 WHERE `guid` = 6941445 AND `id` = 254264 AND `map` = 1;

-- moved gameobject 6941665 Unloaded Shipment
UPDATE `gameobject` SET `position_x` = -720.0948, `position_y` = 1442.2376, `position_z` = 90.3550,
    `orientation` = 5.6330, `rotation0` = -0.006248, `rotation1` = -0.011707, `rotation2` = -0.319372,
    `rotation3` = 0.947537 WHERE `guid` = 6941665 AND `id` = 97132 AND `map` = 1;

-- moved gameobject 6970009 Forsaken Cart Crate
UPDATE `gameobject` SET `position_x` = -730.7636, `position_y` = 1450.9391, `position_z` = 90.3610,
    `orientation` = -0.0000, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.000000,
    `rotation3` = 1.000000 WHERE `guid` = 6970009 AND `id` = 9900013 AND `map` = 1;

-- moved gameobject 6942224 Spear of Hatred
UPDATE `gameobject` SET `position_x` = 67.2000, `position_y` = 896.8000, `position_z` = 143.0874,
    `orientation` = 2.4225, `rotation0` = 0.236223, `rotation1` = 0.585198, `rotation2` = 0.730391,
    `rotation3` = 0.261288 WHERE `guid` = 6942224 AND `id` = 254269 AND `map` = 1;

-- moved gameobject 6941443 Blade of Dread
UPDATE `gameobject` SET `position_x` = -608.9000, `position_y` = 811.0000, `position_z` = 90.5485,
    `orientation` = 1.0544, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.503116,
    `rotation3` = 0.864219 WHERE `guid` = 6941443 AND `id` = 254271 AND `map` = 1;

-- moved gameobject 6942445 Woven Flowers
UPDATE `gameobject` SET `position_x` = -1013.3587, `position_y` = 871.2512, `position_z` = 92.5178,
    `orientation` = 4.4632, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.789499,
    `rotation3` = 0.613752 WHERE `guid` = 6942445 AND `id` = 254272 AND `map` = 1;

-- moved gameobject 6941891 Kodo Hunter
UPDATE `gameobject` SET `position_x` = -1346.7156, `position_y` = 965.1085, `position_z` = 91.2851,
    `orientation` = 1.0140, `rotation0` = 0.612414, `rotation1` = 0.331186, `rotation2` = 0.355156,
    `rotation3` = 0.623802 WHERE `guid` = 6941891 AND `id` = 254299 AND `map` = 1;

-- moved gameobject 6941943 Magram Hatchet
UPDATE `gameobject` SET `position_x` = -1754.1000, `position_y` = 940.0000, `position_z` = 92.4903,
    `orientation` = 2.5517, `rotation0` = -0.195443, `rotation1` = -0.643335, `rotation2` = 0.708256,
    `rotation3` = 0.215166 WHERE `guid` = 6941943 AND `id` = 254295 AND `map` = 1;

-- moved gameobject 6941591 Crown of the Great Khan
UPDATE `gameobject` SET `position_x` = -1965.9293, `position_y` = 1273.5402, `position_z` = 92.9362,
    `orientation` = 4.3561, `rotation0` = -0.202145, `rotation1` = -0.140460, `rotation2` = -0.795947,
    `rotation3` = 0.553061 WHERE `guid` = 6941591 AND `id` = 254296 AND `map` = 1;

-- moved gameobject 6942305 The Undying Eye
UPDATE `gameobject` SET `position_x` = -2229.2722, `position_y` = 1384.1852, `position_z` = 90.6922,
    `orientation` = 2.2471, `rotation0` = 0.224665, `rotation1` = -0.195707, `rotation2` = 0.850102,
    `rotation3` = 0.434226 WHERE `guid` = 6942305 AND `id` = 254294 AND `map` = 1;

-- moved gameobject 6941820 Heretical Libram
UPDATE `gameobject` SET `position_x` = -1895.3568, `position_y` = 1790.6385, `position_z` = 70.0021,
    `orientation` = 5.7579, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.259643,
    `rotation3` = 0.965705 WHERE `guid` = 6941820 AND `id` = 254286 AND `map` = 1;

-- moved gameobject 6941766 Gelkis Cleaver
UPDATE `gameobject` SET `position_x` = -2365.0720, `position_y` = 2431.7668, `position_z` = 77.2142,
    `orientation` = 4.7597, `rotation0` = 0.497587, `rotation1` = -0.500228, `rotation2` = -0.475568,
    `rotation3` = 0.525369 WHERE `guid` = 6941766 AND `id` = 254289 AND `map` = 1;

-- moved gameobject 6942027 Pillaged Crate
UPDATE `gameobject` SET `position_x` = -2296.1283, `position_y` = 2624.2014, `position_z` = 60.1926,
    `orientation` = 1.7114, `rotation0` = -0.024574, `rotation1` = 0.041544, `rotation2` = 0.753707,
    `rotation3` = 0.655436 WHERE `guid` = 6942027 AND `id` = 254288 AND `map` = 1;

-- moved gameobject 6942163 Shell Cracker
UPDATE `gameobject` SET `position_x` = -1947.8275, `position_y` = 3062.1625, `position_z` = 0.2803,
    `orientation` = 0.7459, `rotation0` = 0.071148, `rotation1` = -0.128536, `rotation2` = 0.363062,
    `rotation3` = 0.920110 WHERE `guid` = 6942163 AND `id` = 254290 AND `map` = 1;

-- moved gameobject 6942157 Shadowprey Bag
UPDATE `gameobject` SET `position_x` = -1588.1388, `position_y` = 3151.3486, `position_z` = 62.5290,
    `orientation` = 3.3554, `rotation0` = -0.000000, `rotation1` = -0.000000, `rotation2` = -0.994290,
    `rotation3` = 0.106710 WHERE `guid` = 6942157 AND `id` = 254266 AND `map` = 1;

-- moved gameobject 6941949 Sack of Gloves
UPDATE `gameobject` SET `position_x` = -1377.7698, `position_y` = 2762.3625, `position_z` = 112.6071,
    `orientation` = 3.8465, `rotation0` = -0.000000, `rotation1` = -0.000000, `rotation2` = -0.938527,
    `rotation3` = 0.345206 WHERE `guid` = 6941949 AND `id` = 254306 AND `map` = 1;

-- moved gameobject 6941854 Icon of Khan Maraudos
UPDATE `gameobject` SET `position_x` = -1449.4867, `position_y` = 3009.4537, `position_z` = 117.0122,
    `orientation` = 4.8722, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.648413,
    `rotation3` = 0.761289 WHERE `guid` = 6941854 AND `id` = 254307 AND `map` = 1;

-- moved gameobject 6940397 Dwarven Crossbow
UPDATE `gameobject` SET `position_x` = -1261.1155, `position_y` = 2909.1487, `position_z` = 74.6247,
    `orientation` = 2.6049, `rotation0` = 0.247977, `rotation1` = -0.090016, `rotation2` = 0.928516,
    `rotation3` = 0.261270 WHERE `guid` = 6940397 AND `id` = 1345045 AND `map` = 1;

-- moved gameobject 6942158 Shadowshard Shield
UPDATE `gameobject` SET `position_x` = -1163.1255, `position_y` = 2955.9880, `position_z` = 64.2620,
    `orientation` = 1.8019, `rotation0` = 0.197282, `rotation1` = 0.259053, `rotation2` = 0.739862,
    `rotation3` = 0.588706 WHERE `guid` = 6942158 AND `id` = 254310 AND `map` = 1;

-- moved gameobject 6941791 Greataxe of Kolk
UPDATE `gameobject` SET `position_x` = -1364.4429, `position_y` = 2911.7783, `position_z` = 77.1472,
    `orientation` = 4.0686, `rotation0` = -0.000000, `rotation1` = -0.000000, `rotation2` = -0.894501,
    `rotation3` = 0.447066 WHERE `guid` = 6941791 AND `id` = 254309 AND `map` = 1;

-- deleted gameobject 6941792 Greataxe of Kolk
DELETE FROM `gameobject_addon` WHERE `guid` = 6941792;
DELETE FROM `game_event_gameobject` WHERE `guid` = 6941792;
DELETE FROM `pool_gameobject` WHERE `guid` = 6941792;
DELETE FROM `linked_respawn` WHERE (`guid` = 6941792 AND `linkType` IN (2, 3))
    OR (`linkedGuid` = 6941792 AND `linkType` IN (1, 2));
DELETE FROM `smart_scripts` WHERE `entryorguid` = -6941792 AND `source_type` = 1;
DELETE FROM `spawn_group` WHERE `spawnType` = 1 AND `spawnId` = 6941792;
DELETE FROM `gameobject` WHERE `guid` = 6941792 AND `id` = 254309 AND `map` = 1;

-- moved gameobject 6941948 Maraudine Basket
UPDATE `gameobject` SET `position_x` = -1383.1000, `position_y` = 2662.1886, `position_z` = 113.1280,
    `orientation` = 2.0185, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.846430,
    `rotation3` = 0.532500 WHERE `guid` = 6941948 AND `id` = 254305 AND `map` = 1;

-- moved gameobject 6942307 The Winning Javelin
UPDATE `gameobject` SET `position_x` = -983.6000, `position_y` = 1652.9000, `position_z` = 61.2029,
    `orientation` = 5.6747, `rotation0` = 0.689716, `rotation1` = -0.219729, `rotation2` = -0.203677,
    `rotation3` = 0.659187 WHERE `guid` = 6942307 AND `id` = 254300 AND `map` = 1;

-- moved gameobject 6941532 Caravan Guard's Supplies
UPDATE `gameobject` SET `position_x` = -1408.9613, `position_y` = 1486.1059, `position_z` = 61.1092,
    `orientation` = 1.5857, `rotation0` = 0.007770, `rotation1` = -0.007656, `rotation2` = 0.712311,
    `rotation3` = 0.701780 WHERE `guid` = 6941532 AND `id` = 254274 AND `map` = 1;

-- moved creature 9700035 Nildat Sharpmine
UPDATE `creature` SET `position_x` = -1409.7277, `position_y` = 1480.7391, `position_z` = 61.3611,
    `orientation` = 0.0000 WHERE `guid` = 9700035 AND `id` = 970035 AND `map` = 1;

-- moved gameobject 6941472 Bone Splitter
UPDATE `gameobject` SET `position_x` = -1284.6466, `position_y` = 1942.5828, `position_z` = 52.6145,
    `orientation` = 1.8043, `rotation0` = -0.378618, `rotation1` = -0.509132, `rotation2` = 0.596930,
    `rotation3` = 0.491027 WHERE `guid` = 6941472 AND `id` = 254276 AND `map` = 1;

-- moved gameobject 6941469 Bone Harvester
UPDATE `gameobject` SET `position_x` = -785.2000, `position_y` = 2363.1001, `position_z` = 93.1206,
    `orientation` = 1.0057, `rotation0` = 0.630896, `rotation1` = 0.348712, `rotation2` = 0.332628,
    `rotation3` = 0.608053 WHERE `guid` = 6941469 AND `id` = 254301 AND `map` = 1;

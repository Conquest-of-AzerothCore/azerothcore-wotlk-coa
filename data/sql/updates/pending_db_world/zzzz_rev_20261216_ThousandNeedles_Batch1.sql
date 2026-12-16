-- Ascended Tools changes (2026-12-16): Thousand Needles batch 1 (28 changes)

-- ============================================================
-- gameobject_template: size changes (4)
-- ============================================================
-- Frayed Cord
UPDATE `gameobject_template` SET `size` = 0.845 WHERE `entry` = 515508;
-- Deadman's Signet
UPDATE `gameobject_template` SET `size` = 0.835 WHERE `entry` = 515510;
-- Gnawed Kodo Bone
UPDATE `gameobject_template` SET `size` = 0.795 WHERE `entry` = 515515;
-- Darkcloud Totem
UPDATE `gameobject_template` SET `size` = 0.7 WHERE `entry` = 515516;

-- ============================================================
-- gameobject: moved spawns (24)
-- ============================================================
-- Caravaner's Chest
UPDATE `gameobject` SET `position_x` = -4698.6567, `position_y` = -1445.4995, `position_z` = -50.3280, `orientation` = 2.5054, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.949833, `rotation3` = 0.312759 WHERE `guid` = 6941540;
-- Galak Smasher
UPDATE `gameobject` SET `position_x` = -4582.1001, `position_y` = -1260.6327, `position_z` = -53.8340, `orientation` = 2.3014, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.913052, `rotation3` = 0.407844 WHERE `guid` = 6941761;
-- Stray Pack Kodo Satchel
UPDATE `gameobject` SET `position_x` = -4925.9360, `position_y` = -1363.6028, `position_z` = -51.9470, `orientation` = 3.0803, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.999530, `rotation3` = 0.030651 WHERE `guid` = 6942018;
-- Frayed Cord
UPDATE `gameobject` SET `position_x` = -5168.8999, `position_y` = -1225.0000, `position_z` = 48.8608, `orientation` = 4.2332, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.854713, `rotation3` = 0.519101 WHERE `guid` = 6941835;
-- Wyvern Trapper Spear
UPDATE `gameobject` SET `position_x` = -5132.5020, `position_y` = -916.9341, `position_z` = -1.8758, `orientation` = 0.3819, `rotation0` = -0.570859, `rotation1` = -0.198918, `rotation2` = 0.086364, `rotation3` = 0.791892 WHERE `guid` = 6942449;
-- Gnawed Kodo Bone
UPDATE `gameobject` SET `position_x` = -5080.8999, `position_y` = -1357.0000, `position_z` = -46.6680, `orientation` = 6.1378, `rotation0` = -0.021348, `rotation1` = -0.114111, `rotation2` = -0.073656, `rotation3` = 0.990504 WHERE `guid` = 6942200;
-- Deadman's Signet
UPDATE `gameobject` SET `position_x` = -5613.2471, `position_y` = -2081.6478, `position_z` = -63.6318, `orientation` = 1.7695, `rotation0` = -0.374715, `rotation1` = 0.522613, `rotation2` = 0.495693, `rotation3` = 0.583740 WHERE `guid` = 6941618;
-- Leftover Kodo War Drum
UPDATE `gameobject` SET `position_x` = -5862.8262, `position_y` = -3412.1278, `position_z` = -50.9330, `orientation` = 2.2846, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.909596, `rotation3` = 0.415494 WHERE `guid` = 6941893;
-- Abandoned Moonshine
UPDATE `gameobject` SET `position_x` = -6109.0000, `position_y` = -3573.7241, `position_z` = -58.7094, `orientation` = 3.8463, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.938568, `rotation3` = 0.345094 WHERE `guid` = 6941378;
-- Rustmaul Artifact
UPDATE `gameobject` SET `position_x` = -6460.0459, `position_y` = -3557.1989, `position_z` = -58.7090, `orientation` = 3.3696, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.993510, `rotation3` = 0.113742 WHERE `guid` = 6941403;
-- Sturdy Coffin Lid
UPDATE `gameobject` SET `position_x` = -6381.1885, `position_y` = -4129.4424, `position_z` = -58.5276, `orientation` = 1.7104, `rotation0` = 0.555372, `rotation1` = -0.320924, `rotation2` = 0.640303, `rotation3` = 0.422590 WHERE `guid` = 6970040;
-- Hidden Stash
UPDATE `gameobject` SET `position_x` = -6372.0586, `position_y` = -4136.9077, `position_z` = -58.7500, `orientation` = 0.0000, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.000000, `rotation3` = 1.000000 WHERE `guid` = 6970039;
-- Runway Scraper
UPDATE `gameobject` SET `position_x` = -5779.7998, `position_y` = -4032.6001, `position_z` = -58.7607, `orientation` = 0.6961, `rotation0` = -0.680469, `rotation1` = -0.246883, `rotation2` = 0.235309, `rotation3` = 0.648568 WHERE `guid` = 6942108;
-- Pirate's Booty
UPDATE `gameobject` SET `position_x` = -5579.7002, `position_y` = -4045.6663, `position_z` = -58.9799, `orientation` = 0.4502, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.223218, `rotation3` = 0.974769 WHERE `guid` = 6942030;
-- Racing Goggles
UPDATE `gameobject` SET `position_x` = -5667.7002, `position_y` = -3689.0000, `position_z` = -58.6438, `orientation` = 4.6751, `rotation0` = -0.100229, `rotation1` = -0.096558, `rotation2` = -0.713163, `rotation3` = 0.687044 WHERE `guid` = 6942367;
-- Forgotten Pauldron
UPDATE `gameobject` SET `position_x` = -5403.3750, `position_y` = -3327.8000, `position_z` = -40.5914, `orientation` = 2.3553, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.923703, `rotation3` = 0.383110 WHERE `guid` = 6941744;
-- Highlands Chest
UPDATE `gameobject` SET `position_x` = -5183.4170, `position_y` = -2797.4504, `position_z` = -7.2530, `orientation` = 1.5259, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.691047, `rotation3` = 0.722810 WHERE `guid` = 6941832;
-- Lost Shipment
UPDATE `gameobject` SET `position_x` = -5374.2637, `position_y` = -2241.7802, `position_z` = -53.9945, `orientation` = 1.6527, `rotation0` = -0.041695, `rotation1` = 0.038414, `rotation2` = 0.734273, `rotation3` = 0.676483 WHERE `guid` = 6941752;
-- Galak Shortbow
UPDATE `gameobject` SET `position_x` = -5043.7144, `position_y` = -2226.0861, `position_z` = -53.7420, `orientation` = 5.6641, `rotation0` = 0.044687, `rotation1` = 0.010881, `rotation2` = -0.305217, `rotation3` = 0.951172 WHERE `guid` = 6941762;
-- Brambleblade Blade
UPDATE `gameobject` SET `position_x` = -4931.6602, `position_y` = -2278.0237, `position_z` = -65.4212, `orientation` = 6.1650, `rotation0` = -0.042107, `rotation1` = 0.436118, `rotation2` = -0.020434, `rotation3` = 0.898671 WHERE `guid` = 6970042;
-- Strange Trinket
UPDATE `gameobject` SET `position_x` = -4992.6328, `position_y` = -2015.7449, `position_z` = -52.4501, `orientation` = 2.4782, `rotation0` = -0.286280, `rotation1` = 0.098605, `rotation2` = 0.901104, `rotation3` = 0.310374 WHERE `guid` = 6941608;
-- Darkcloud Totem
UPDATE `gameobject` SET `position_x` = -5018.2754, `position_y` = -2110.6125, `position_z` = 83.4250, `orientation` = 0.6509, `rotation0` = -0.013946, `rotation1` = 0.041330, `rotation2` = 0.319413, `rotation3` = 0.946611 WHERE `guid` = 6941610;
-- Rusty Hatchet
UPDATE `gameobject` SET `position_x` = -4948.5865, `position_y` = -2360.1954, `position_z` = -57.3811, `orientation` = 5.2273, `rotation0` = 0.071598, `rotation1` = 0.186442, `rotation2` = -0.488043, `rotation3` = 0.849663 WHERE `guid` = 6941548;
-- Cursed Scepter
UPDATE `gameobject` SET `position_x` = -4718.7072, `position_y` = -2147.6893, `position_z` = 85.7823, `orientation` = 2.4305, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.937456, `rotation3` = 0.348103 WHERE `guid` = 6941598;

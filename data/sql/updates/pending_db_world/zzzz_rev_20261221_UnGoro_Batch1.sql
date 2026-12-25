-- Ascended Tools changes (2026-12-21): 56 changes (Un'Goro Crater)

-- ============================================================
-- gameobject: deleted (4)
-- ============================================================
DELETE FROM `gameobject_addon` WHERE `guid` IN (6942039, 6941593, 6942057, 6942240);
DELETE FROM `game_event_gameobject` WHERE `guid` IN (6942039, 6941593, 6942057, 6942240);
DELETE FROM `pool_gameobject` WHERE `guid` IN (6942039, 6941593, 6942057, 6942240);
DELETE FROM `linked_respawn` WHERE (`guid` IN (6942039, 6941593, 6942057, 6942240) AND `linkType` IN (2, 3)) OR (`linkedGuid` IN (6942039, 6941593, 6942057, 6942240) AND `linkType` IN (1, 2));
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-6942039, -6941593, -6942057, -6942240) AND `source_type` = 1;
DELETE FROM `spawn_group` WHERE `spawnType` = 1 AND `spawnId` IN (6942039, 6941593, 6942057, 6942240);
-- Prancefin
DELETE FROM `gameobject` WHERE `guid` = 6942039 AND `id` = 735924 AND `map` = 1;
-- Crystal Resonator Coffer (duplicate)
DELETE FROM `gameobject` WHERE `guid` = 6941593 AND `id` = 95920 AND `map` = 1;
-- Raptor Thief's Corpse (duplicate)
DELETE FROM `gameobject` WHERE `guid` = 6942057 AND `id` = 96186 AND `map` = 1;
-- Steel Helmet (duplicate)
DELETE FROM `gameobject` WHERE `guid` = 6942240 AND `id` = 96218 AND `map` = 1;

-- ============================================================
-- gameobject_template: size changes (5)
-- ============================================================
-- Mutated Threshadon Heart
UPDATE `gameobject_template` SET `size` = 0.685 WHERE `entry` = 96184;
-- Ravasaur Claw
UPDATE `gameobject_template` SET `size` = 0.86 WHERE `entry` = 96215;
-- Prancefin
UPDATE `gameobject_template` SET `size` = 0.73 WHERE `entry` = 735924;
-- Small Meteor
UPDATE `gameobject_template` SET `size` = 0.825 WHERE `entry` = 96183;
-- Kodo Riding Harness
UPDATE `gameobject_template` SET `size` = 0.785 WHERE `entry` = 96174;

-- ============================================================
-- creature: moved (1)
-- ============================================================
-- Living Blaze
UPDATE `creature` SET `position_x` = -7126.5918, `position_y` = -1351.6763, `position_z` = -189.5293, `orientation` = 2.8790 WHERE `guid` = 24167 AND `id` = 6521 AND `map` = 1;

-- ============================================================
-- gameobject: moved (46)
-- ============================================================
-- Ancient Libram
UPDATE `gameobject` SET `position_x` = -6117.9750, `position_y` = -1216.5065, `position_z` = -142.4909, `orientation` = 5.0575, `rotation0` = 0.053956, `rotation1` = 0.076733, `rotation2` = -0.572662, `rotation3` = 0.814407 WHERE `guid` = 6941910 AND `id` = 95924 AND `map` = 1;
-- Crystal Encased Staff
UPDATE `gameobject` SET `position_x` = -6278.6604, `position_y` = -1560.3506, `position_z` = -230.4233, `orientation` = 1.5193, `rotation0` = 0.300833, `rotation1` = -0.316735, `rotation2` = 0.619489, `rotation3` = 0.652235 WHERE `guid` = 6942048 AND `id` = 95917 AND `map` = 1;
-- Engineer's Tongs
UPDATE `gameobject` SET `position_x` = -6385.8999, `position_y` = -1962.7000, `position_z` = -259.0622, `orientation` = 1.6830, `rotation0` = 0.408538, `rotation1` = 0.553119, `rotation2` = 0.499160, `rotation3` = 0.527253 WHERE `guid` = 6942341 AND `id` = 96178 AND `map` = 1;
-- Hefty Bone
UPDATE `gameobject` SET `position_x` = -6558.1001, `position_y` = -1871.3000, `position_z` = -274.1028, `orientation` = 3.3351, `rotation0` = 0.082007, `rotation1` = -0.633057, `rotation2` = -0.767601, `rotation3` = 0.057471 WHERE `guid` = 6941750 AND `id` = 96191 AND `map` = 1;
-- Bone Scraper
UPDATE `gameobject` SET `position_x` = -6829.3999, `position_y` = -2025.6000, `position_z` = -271.7755, `orientation` = 4.0555, `rotation0` = 0.286066, `rotation1` = -0.581808, `rotation2` = -0.683236, `rotation3` = 0.335937 WHERE `guid` = 6941474 AND `id` = 95916 AND `map` = 1;
-- Strange Glowing Crystal
UPDATE `gameobject` SET `position_x` = -6922.0598, `position_y` = -2471.7020, `position_z` = -180.1280, `orientation` = 4.6622, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.724623, `rotation3` = 0.689145 WHERE `guid` = 6941542 AND `id` = 96177 AND `map` = 1;
-- Shallow Grave
UPDATE `gameobject` SET `position_x` = -7196.7998, `position_y` = -2426.8999, `position_z` = -217.9756, `orientation` = 1.2247, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.574796, `rotation3` = 0.818297 WHERE `guid` = 6942153 AND `id` = 96185 AND `map` = 1;
-- Charging Box
UPDATE `gameobject` SET `position_x` = -7198.7002, `position_y` = -2324.6899, `position_z` = -227.4934, `orientation` = 2.1510, `rotation0` = 0.138877, `rotation1` = -0.075022, `rotation2` = 0.868801, `rotation3` = 0.469330 WHERE `guid` = 6942222 AND `id` = 96188 AND `map` = 1;
-- Sharpened Hatchet
UPDATE `gameobject` SET `position_x` = -7244.8999, `position_y` = -2162.8000, `position_z` = -271.5014, `orientation` = 3.4852, `rotation0` = -0.122160, `rotation1` = 0.704140, `rotation2` = -0.689180, `rotation3` = 0.119565 WHERE `guid` = 6942292 AND `id` = 96216 AND `map` = 1;
-- Mutated Threshadon Heart
UPDATE `gameobject` SET `position_x` = -7370.4767, `position_y` = -2010.1746, `position_z` = -270.0910, `orientation` = 4.7412, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.696858, `rotation3` = 0.717209 WHERE `guid` = 6942168 AND `id` = 96184 AND `map` = 1;
-- Well Loved Bow
UPDATE `gameobject` SET `position_x` = -7807.5220, `position_y` = -2126.7318, `position_z` = -238.6791, `orientation` = 2.9616, `rotation0` = -0.057159, `rotation1` = -0.633585, `rotation2` = 0.768438, `rotation3` = 0.069325 WHERE `guid` = 6941952 AND `id` = 96175 AND `map` = 1;
-- Ravasaur Claw
UPDATE `gameobject` SET `position_x` = -7635.2002, `position_y` = -1946.1000, `position_z` = -270.4160, `orientation` = 6.0833, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.099756, `rotation3` = 0.995012 WHERE `guid` = 6942061 AND `id` = 96215 AND `map` = 1;
-- Failed Delivery
UPDATE `gameobject` SET `position_x` = -7662.1001, `position_y` = -1800.7000, `position_z` = -274.3077, `orientation` = 2.0569, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.856510, `rotation3` = 0.516130 WHERE `guid` = 6941954 AND `id` = 95922 AND `map` = 1;
-- Jungle String Bow
UPDATE `gameobject` SET `position_x` = -7975.1001, `position_y` = -1807.0000, `position_z` = -269.6246, `orientation` = 1.0373, `rotation0` = -0.540212, `rotation1` = -0.456506, `rotation2` = 0.232790, `rotation3` = 0.667520 WHERE `guid` = 6941887 AND `id` = 1345079 AND `map` = 1;
-- Polished Rifle
UPDATE `gameobject` SET `position_x` = -8038.2998, `position_y` = -2057.3999, `position_z` = -190.9142, `orientation` = 2.9675, `rotation0` = 0.028428, `rotation1` = -0.002480, `rotation2` = 0.995810, `rotation3` = 0.086877 WHERE `guid` = 6941635 AND `id` = 96168 AND `map` = 1;
-- Shareholder's Coffer
UPDATE `gameobject` SET `position_x` = -8062.2002, `position_y` = -2018.9000, `position_z` = -184.1910, `orientation` = 1.6621, `rotation0` = 0.073934, `rotation1` = -0.067472, `rotation2` = 0.734939, `rotation3` = 0.670706 WHERE `guid` = 6941475 AND `id` = 96167 AND `map` = 1;
-- Fallen Axe
UPDATE `gameobject` SET `position_x` = -8074.5000, `position_y` = -1270.9000, `position_z` = -331.6220, `orientation` = 0.8563, `rotation0` = 0.692607, `rotation1` = 0.121227, `rotation2` = 0.445356, `rotation3` = 0.554308 WHERE `guid` = 6941528 AND `id` = 95927 AND `map` = 1;
-- Crystal Resonator Coffer
UPDATE `gameobject` SET `position_x` = -7967.6804, `position_y` = -1072.7488, `position_z` = -328.3885, `orientation` = 4.0559, `rotation0` = -0.024283, `rotation1` = 0.049366, `rotation2` = -0.895956, `rotation3` = 0.440722 WHERE `guid` = 6941595 AND `id` = 95920 AND `map` = 1;
-- Hive Queen's Antenna
UPDATE `gameobject` SET `position_x` = -8151.2002, `position_y` = -1156.6000, `position_z` = -331.8004, `orientation` = 0.0704, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.035178, `rotation3` = 0.999381 WHERE `guid` = 6941786 AND `id` = 95921 AND `map` = 1;
-- Preserved Dermal Plate
UPDATE `gameobject` SET `position_x` = -7823.9336, `position_y` = -922.8148, `position_z` = -268.7639, `orientation` = 0.5071, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.250818, `rotation3` = 0.968034 WHERE `guid` = 6942322 AND `id` = 95918 AND `map` = 1;
-- Ritual Chest
UPDATE `gameobject` SET `position_x` = -7797.8151, `position_y` = -1103.8000, `position_z` = -262.2931, `orientation` = 3.7696, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.951109, `rotation3` = 0.308855 WHERE `guid` = 6942180 AND `id` = 96220 AND `map` = 1;
-- Abandoned Mallet
UPDATE `gameobject` SET `position_x` = -7495.5000, `position_y` = -1131.5000, `position_z` = -272.9664, `orientation` = 4.1278, `rotation0` = 0.324939, `rotation1` = -0.671770, `rotation2` = -0.568680, `rotation3` = 0.346040 WHERE `guid` = 6941534 AND `id` = 96217 AND `map` = 1;
-- Forlorn Memorial
UPDATE `gameobject` SET `position_x` = -7352.6013, `position_y` = -1312.6635, `position_z` = -261.1560, `orientation` = 5.8149, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.231995, `rotation3` = 0.972717 WHERE `guid` = 6941747 AND `id` = 95936 AND `map` = 1;
-- Spring Blade
UPDATE `gameobject` SET `position_x` = -7188.9800, `position_y` = -977.4560, `position_z` = -271.5619, `orientation` = 5.9061, `rotation0` = -0.674993, `rotation1` = 0.128781, `rotation2` = -0.136152, `rotation3` = 0.713627 WHERE `guid` = 6942229 AND `id` = 95925 AND `map` = 1;
-- Beautifully Crafted Bracelets
UPDATE `gameobject` SET `position_x` = -7227.6001, `position_y` = -841.0006, `position_z` = -270.7726, `orientation` = 0.4094, `rotation0` = -0.707322, `rotation1` = -0.146856, `rotation2` = -0.677030, `rotation3` = 0.140567 WHERE `guid` = 6941679 AND `id` = 96214 AND `map` = 1;
-- Ballast Laden Pauldrons
UPDATE `gameobject` SET `position_x` = -7346.7998, `position_y` = -687.7000, `position_z` = -309.8819, `orientation` = 0.1994, `rotation0` = 0.253876, `rotation1` = 0.025394, `rotation2` = 0.096236, `rotation3` = 0.962102 WHERE `guid` = 6941425 AND `id` = 95928 AND `map` = 1;
-- Ancient Earth Idol
UPDATE `gameobject` SET `position_x` = -7383.2255, `position_y` = -222.8751, `position_z` = -217.7290, `orientation` = 5.5099, `rotation0` = 0.684652, `rotation1` = -0.278764, `rotation2` = 0.623735, `rotation3` = 0.253961 WHERE `guid` = 6941862 AND `id` = 96181 AND `map` = 1;
-- Beach Bag
UPDATE `gameobject` SET `position_x` = -7215.0000, `position_y` = -422.1000, `position_z` = -272.8934, `orientation` = 5.3333, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.457296, `rotation3` = 0.889315 WHERE `guid` = 6941491 AND `id` = 96213 AND `map` = 1;
-- Spear of a Slain Hunter
UPDATE `gameobject` SET `position_x` = -7022.9013, `position_y` = -213.8000, `position_z` = -214.2220, `orientation` = 0.2033, `rotation0` = -0.492232, `rotation1` = -0.153988, `rotation2` = 0.025975, `rotation3` = 0.856341 WHERE `guid` = 6942285 AND `id` = 96180 AND `map` = 1;
-- Hot Springs Scouring Basket
UPDATE `gameobject` SET `position_x` = -7206.9232, `position_y` = -607.3562, `position_z` = -270.0452, `orientation` = 2.1052, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.868702, `rotation3` = 0.495335 WHERE `guid` = 6941783 AND `id` = 95929 AND `map` = 1;
-- Bert's Box of Success
UPDATE `gameobject` SET `position_x` = -6958.2617, `position_y` = -657.5598, `position_z` = -268.9108, `orientation` = 1.8844, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.808865, `rotation3` = 0.587994 WHERE `guid` = 6941583 AND `id` = 96219 AND `map` = 1;
-- Slime-Covered Bracers
UPDATE `gameobject` SET `position_x` = -6803.1229, `position_y` = -872.6000, `position_z` = -266.5882, `orientation` = 3.8218, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.942727, `rotation3` = 0.333566 WHERE `guid` = 6941712 AND `id` = 96211 AND `map` = 1;
-- Wooden Chest
UPDATE `gameobject` SET `position_x` = -6578.7998, `position_y` = -751.3000, `position_z` = -272.1883, `orientation` = 3.2959, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.997025, `rotation3` = 0.077077 WHERE `guid` = 6941934 AND `id` = 96212 AND `map` = 1;
-- Dreamcatcher
UPDATE `gameobject` SET `position_x` = -6343.8493, `position_y` = -664.4875, `position_z` = -179.0494, `orientation` = 1.8385, `rotation0` = 0.046893, `rotation1` = -0.002832, `rotation2` = 0.794901, `rotation3` = 0.604918 WHERE `guid` = 6941544 AND `id` = 96169 AND `map` = 1;
-- Tar Stuck Wrap
UPDATE `gameobject` SET `position_x` = -6848.5136, `position_y` = -1250.3400, `position_z` = -273.2603, `orientation` = 4.8494, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.657038, `rotation3` = 0.753857 WHERE `guid` = 6942203 AND `id` = 96222 AND `map` = 1;
-- Glowing Blade
UPDATE `gameobject` SET `position_x` = -7050.5000, `position_y` = -1281.4000, `position_z` = -227.3707, `orientation` = 6.1143, `rotation0` = 0.679822, `rotation1` = 0.058863, `rotation2` = -0.168506, `rotation3` = 0.711325 WHERE `guid` = 6941959 AND `id` = 95930 AND `map` = 1;
-- Volcano Heated Crown
UPDATE `gameobject` SET `position_x` = -7205.9144, `position_y` = -1319.7500, `position_z` = -182.8007, `orientation` = 2.3961, `rotation0` = 0.068984, `rotation1` = 0.176421, `rotation2` = 0.914470, `rotation3` = 0.357576 WHERE `guid` = 6941686 AND `id` = 95933 AND `map` = 1;
-- Raptor Thief's Corpse
UPDATE `gameobject` SET `position_x` = -7347.5200, `position_y` = -1723.3900, `position_z` = -270.6702, `orientation` = 5.9782, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.151927, `rotation3` = 0.988392 WHERE `guid` = 6941676 AND `id` = 96186 AND `map` = 1;
-- Amethyst Shard
UPDATE `gameobject` SET `position_x` = -7480.1128, `position_y` = -2455.5428, `position_z` = -184.5486, `orientation` = 5.5918, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.338834, `rotation3` = 0.940846 WHERE `guid` = 6941394 AND `id` = 96176 AND `map` = 1;
-- Sealed Shipping Crate
UPDATE `gameobject` SET `position_x` = -7668.3245, `position_y` = -1494.1000, `position_z` = -268.5285, `orientation` = 3.0050, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.997668, `rotation3` = 0.068248 WHERE `guid` = 6941530 AND `id` = 95939 AND `map` = 1;
-- Heating Blade
UPDATE `gameobject` SET `position_x` = -7171.4930, `position_y` = -1649.4000, `position_z` = -263.8172, `orientation` = 0.4635, `rotation0` = -0.578619, `rotation1` = -0.136548, `rotation2` = 0.184683, `rotation3` = 0.782589 WHERE `guid` = 6941537 AND `id` = 95926 AND `map` = 1;
-- Campsite Shrapnel
UPDATE `gameobject` SET `position_x` = -6879.0000, `position_y` = -1990.8000, `position_z` = -272.2841, `orientation` = 1.5512, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.700127, `rotation3` = 0.714018 WHERE `guid` = 6941521 AND `id` = 95919 AND `map` = 1;
-- Silverback Cape
UPDATE `gameobject` SET `position_x` = -6324.2130, `position_y` = -1875.5765, `position_z` = -261.4832, `orientation` = 1.7640, `rotation0` = 0.053374, `rotation1` = -0.011516, `rotation2` = 0.771640, `rotation3` = 0.633712 WHERE `guid` = 6942184 AND `id` = 96170 AND `map` = 1;
-- Improvised Lever
UPDATE `gameobject` SET `position_x` = -6767.5000, `position_y` = -1686.4000, `position_z` = -272.3282, `orientation` = 2.3879, `rotation0` = 0.281844, `rotation1` = 0.712114, `rotation2` = 0.597882, `rotation3` = 0.236632 WHERE `guid` = 6941782 AND `id` = 96189 AND `map` = 1;
-- Steel Helmet
UPDATE `gameobject` SET `position_x` = -8091.1744, `position_y` = -1316.1761, `position_z` = -268.3821, `orientation` = 1.6676, `rotation0` = 0.229634, `rotation1` = -0.208419, `rotation2` = 0.703978, `rotation3` = 0.638941 WHERE `guid` = 6942081 AND `id` = 96218 AND `map` = 1;
-- Prancefin
UPDATE `gameobject` SET `position_x` = -7493.1001, `position_y` = -1808.5000, `position_z` = -189.5146, `orientation` = 3.9952, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.910304, `rotation3` = 0.413941 WHERE `guid` = 6942038 AND `id` = 735924 AND `map` = 1;

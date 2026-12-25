-- Ascended Tools changes (2026-12-21): 49 changes (Tanaris)

-- ============================================================
-- gameobject: deleted (1)
-- ============================================================
DELETE FROM `gameobject_addon` WHERE `guid` = 6970032;
DELETE FROM `game_event_gameobject` WHERE `guid` = 6970032;
DELETE FROM `pool_gameobject` WHERE `guid` = 6970032;
DELETE FROM `linked_respawn` WHERE (`guid` = 6970032 AND `linkType` IN (2, 3)) OR (`linkedGuid` = 6970032 AND `linkType` IN (1, 2));
DELETE FROM `smart_scripts` WHERE `entryorguid` = -6970032 AND `source_type` = 1;
DELETE FROM `spawn_group` WHERE `spawnType` = 1 AND `spawnId` = 6970032;
-- Drinkin' Pants (duplicate)
DELETE FROM `gameobject` WHERE `guid` = 6970032 AND `id` = 9900030 AND `map` = 1;

-- ============================================================
-- gameobject_template: size changes (2)
-- ============================================================
-- Southmoon Amulet
UPDATE `gameobject_template` SET `size` = 0.905 WHERE `entry` = 515843;
-- Deadman Gauntlets
UPDATE `gameobject_template` SET `size` = 0.755 WHERE `entry` = 515745;

-- ============================================================
-- gameobject: moved (46)
-- ============================================================
-- Sandfury Boomerang
UPDATE `gameobject` SET `position_x` = -7016.4038, `position_y` = -2771.3489, `position_z` = 11.9306, `orientation` = 3.7094, `rotation0` = 0.304417, `rotation1` = -0.677264, `rotation2` = -0.665578, `rotation3` = 0.075160 WHERE `guid` = 6942124 AND `id` = 515841 AND `map` = 1;
-- Warlord's Blade
UPDATE `gameobject` SET `position_x` = -6933.0000, `position_y` = -2633.0000, `position_z` = 9.2953, `orientation` = 5.5991, `rotation0` = -0.687657, `rotation1` = 0.225565, `rotation2` = -0.249329, `rotation3` = 0.643493 WHERE `guid` = 6942123 AND `id` = 515739 AND `map` = 1;
-- Sandfury Ritual Mace
UPDATE `gameobject` SET `position_x` = -7209.6099, `position_y` = -2977.4252, `position_z` = 8.8326, `orientation` = 0.0000, `rotation0` = 0.661174, `rotation1` = -0.020246, `rotation2` = 0.017854, `rotation3` = 0.749747 WHERE `guid` = 6970030 AND `id` = 515840 AND `map` = 1;
-- Zazera's Wand
UPDATE `gameobject` SET `position_x` = -7212.3698, `position_y` = -3016.2206, `position_z` = 8.7950, `orientation` = 1.3830, `rotation0` = 0.402953, `rotation1` = -0.486740, `rotation2` = 0.494249, `rotation3` = 0.597019 WHERE `guid` = 6970033 AND `id` = 254577 AND `map` = 1;
-- Qiraji-Touched Tool
UPDATE `gameobject` SET `position_x` = -7701.2002, `position_y` = -2612.3000, `position_z` = -56.1113, `orientation` = 3.5879, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.975208, `rotation3` = 0.221292 WHERE `guid` = 6942052 AND `id` = 515769 AND `map` = 1;
-- Ritual Horn
UPDATE `gameobject` SET `position_x` = -8606.2867, `position_y` = -2218.3583, `position_z` = 10.4520, `orientation` = 3.1152, `rotation0` = -0.007478, `rotation1` = -0.565773, `rotation2` = 0.824455, `rotation3` = 0.010897 WHERE `guid` = 6941839 AND `id` = 515767 AND `map` = 1;
-- Tender's Hat
UPDATE `gameobject` SET `position_x` = -8867.6019, `position_y` = -2234.3995, `position_z` = 11.4983, `orientation` = 4.5366, `rotation0` = -0.287679, `rotation1` = 0.343266, `rotation2` = -0.685267, `rotation3` = 0.574298 WHERE `guid` = 6942295 AND `id` = 515764 AND `map` = 1;
-- Sky Guard's Cuirass
UPDATE `gameobject` SET `position_x` = -9282.7002, `position_y` = -2299.0000, `position_z` = 12.2153, `orientation` = 1.1380, `rotation0` = 0.338304, `rotation1` = -0.528947, `rotation2` = 0.419355, `rotation3` = 0.655672 WHERE `guid` = 6942197 AND `id` = 1345133 AND `map` = 1;
-- Dunecaller's Spire
UPDATE `gameobject` SET `position_x` = -9464.7249, `position_y` = -2356.4099, `position_z` = 18.1260, `orientation` = 2.7539, `rotation0` = 0.420923, `rotation1` = -0.082641, `rotation2` = 0.886402, `rotation3` = 0.174029 WHERE `guid` = 6941656 AND `id` = 515909 AND `map` = 1;
-- Watcher's Mantle
UPDATE `gameobject` SET `position_x` = -9627.8188, `position_y` = -2828.9199, `position_z` = 12.8349, `orientation` = 5.7508, `rotation0` = -0.090508, `rotation1` = 0.024678, `rotation2` = -0.261898, `rotation3` = 0.960525 WHERE `guid` = 6942407 AND `id` = 515750 AND `map` = 1;
-- Lost Southsea Loot
UPDATE `gameobject` SET `position_x` = -9783.5996, `position_y` = -3671.3999, `position_z` = 9.8987, `orientation` = 1.8437, `rotation0` = -0.057505, `rotation1` = -0.027549, `rotation2` = 0.796104, `rotation3` = 0.601791 WHERE `guid` = 6942164 AND `id` = 515727 AND `map` = 1;
-- Ancient Elven Chest
UPDATE `gameobject` SET `position_x` = -10058.2002, `position_y` = -4021.3000, `position_z` = 17.7756, `orientation` = 1.2451, `rotation0` = 0.050893, `rotation1` = -0.070903, `rotation2` = 0.580896, `rotation3` = 0.809285 WHERE `guid` = 6942358 AND `id` = 515800 AND `map` = 1;
-- The Wingman
UPDATE `gameobject` SET `position_x` = -10082.5212, `position_y` = -4170.1898, `position_z` = 3.5200, `orientation` = 3.0159, `rotation0` = -0.012692, `rotation1` = -0.201739, `rotation2` = 0.977425, `rotation3` = 0.061493 WHERE `guid` = 6942306 AND `id` = 515801 AND `map` = 1;
-- Odd Silithid Larva
UPDATE `gameobject` SET `position_x` = -9429.9143, `position_y` = -4075.9503, `position_z` = -41.6450, `orientation` = 1.4002, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.644283, `rotation3` = 0.764787 WHERE `guid` = 6941563 AND `id` = 515783 AND `map` = 1;
-- Last Stand
UPDATE `gameobject` SET `position_x` = -9208.1503, `position_y` = -3985.3999, `position_z` = -38.3541, `orientation` = 1.5734, `rotation0` = 0.528900, `rotation1` = 0.513511, `rotation2` = 0.487475, `rotation3` = 0.467909 WHERE `guid` = 6941902 AND `id` = 515782 AND `map` = 1;
-- Loose Barrel
UPDATE `gameobject` SET `position_x` = -9144.2002, `position_y` = -4571.5663, `position_z` = -0.8288, `orientation` = 1.3334, `rotation0` = -0.275657, `rotation1` = 0.350298, `rotation2` = 0.553571, `rotation3` = 0.703465 WHERE `guid` = 6942268 AND `id` = 515822 AND `map` = 1;
-- Winkey's Misplaced Wrench
UPDATE `gameobject` SET `position_x` = -8832.7998, `position_y` = -4776.1001, `position_z` = 2.5033, `orientation` = 4.3158, `rotation0` = -0.353261, `rotation1` = 0.592776, `rotation2` = -0.583841, `rotation3` = 0.427731 WHERE `guid` = 6942432 AND `id` = 515823 AND `map` = 1;
-- Ancient Wagon Wheel
UPDATE `gameobject` SET `position_x` = -8727.9199, `position_y` = -4313.1499, `position_z` = 15.5562, `orientation` = 0.0000, `rotation0` = 0.686902, `rotation1` = 0.022835, `rotation2` = -0.021603, `rotation3` = 0.726070 WHERE `guid` = 6970028 AND `id` = 515791 AND `map` = 1;
-- Time Stream Slasher
UPDATE `gameobject` SET `position_x` = -8279.0000, `position_y` = -4623.6001, `position_z` = 0.8336, `orientation` = 4.8145, `rotation0` = -0.573828, `rotation1` = 0.464132, `rotation2` = -0.483728, `rotation3` = 0.470436 WHERE `guid` = 6942336 AND `id` = 515740 AND `map` = 1;
-- Ancient Horde Blade
UPDATE `gameobject` SET `position_x` = -8081.6001, `position_y` = -4594.3251, `position_z` = 10.7172, `orientation` = 1.3652, `rotation0` = 0.531843, `rotation1` = 0.432373, `rotation2` = 0.459324, `rotation3` = 0.564994 WHERE `guid` = 6941396 AND `id` = 515741 AND `map` = 1;
-- Goblin Cache
UPDATE `gameobject` SET `position_x` = -8255.1138, `position_y` = -5049.7328, `position_z` = 8.8424, `orientation` = 4.2560, `rotation0` = 0.020678, `rotation1` = -0.033186, `rotation2` = -0.848078, `rotation3` = 0.528427 WHERE `guid` = 6941872 AND `id` = 515738 AND `map` = 1;
-- Water Binder
UPDATE `gameobject` SET `position_x` = -8172.9454, `position_y` = -5077.9001, `position_z` = 15.7281, `orientation` = 0.8492, `rotation0` = 0.041252, `rotation1` = -0.091250, `rotation2` = 0.409869, `rotation3` = 0.906631 WHERE `guid` = 6942408 AND `id` = 515824 AND `map` = 1;
-- Wooden Plank
UPDATE `gameobject` SET `position_x` = -8068.5648, `position_y` = -5350.6426, `position_z` = 4.5340, `orientation` = 3.7417, `rotation0` = 0.317843, `rotation1` = 0.098341, `rotation2` = -0.900894, `rotation3` = 0.278737 WHERE `guid` = 6942440 AND `id` = 515827 AND `map` = 1;
-- Drinkin' Pants
UPDATE `gameobject` SET `position_x` = -7984.4000, `position_y` = -5459.6025, `position_z` = 15.9377, `orientation` = 0.0000, `rotation0` = 0.090576, `rotation1` = -0.034321, `rotation2` = 0.003123, `rotation3` = 0.995293 WHERE `guid` = 6970031 AND `id` = 9900030 AND `map` = 1;
-- Hidden Stash
UPDATE `gameobject` SET `position_x` = -7953.7151, `position_y` = -5449.4031, `position_z` = 0.0005, `orientation` = 0.0000, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.000000, `rotation3` = 1.000000 WHERE `guid` = 6970029 AND `id` = 9900028 AND `map` = 1;
-- Pilfered Crate
UPDATE `gameobject` SET `position_x` = -7945.0000, `position_y` = -5186.0000, `position_z` = 3.6927, `orientation` = 0.0288, `rotation0` = 0.039170, `rotation1` = 0.036991, `rotation2` = 0.012953, `rotation3` = 0.998464 WHERE `guid` = 6942220 AND `id` = 515829 AND `map` = 1;
-- Wooden Plank
UPDATE `gameobject` SET `position_x` = -7808.9639, `position_y` = -4998.8525, `position_z` = 5.6728, `orientation` = 1.9858, `rotation0` = 0.405431, `rotation1` = 0.505499, `rotation2` = 0.665785, `rotation3` = 0.369901 WHERE `guid` = 6941843 AND `id` = 515827 AND `map` = 1;
-- Shallow Grave
UPDATE `gameobject` SET `position_x` = -7732.8821, `position_y` = -4971.5626, `position_z` = -0.5980, `orientation` = 1.7701, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.773947, `rotation3` = 0.633250 WHERE `guid` = 6942414 AND `id` = 515830 AND `map` = 1;
-- Stolen Caravan Crate
UPDATE `gameobject` SET `position_x` = -7716.1514, `position_y` = -4634.6703, `position_z` = 8.9897, `orientation` = 4.7159, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.705854, `rotation3` = 0.708357 WHERE `guid` = 6941660 AND `id` = 515902 AND `map` = 1;
-- Betrayer's Blade
UPDATE `gameobject` SET `position_x` = -7452.2998, `position_y` = -4081.3000, `position_z` = 9.8026, `orientation` = 0.6927, `rotation0` = 0.687394, `rotation1` = 0.194391, `rotation2` = 0.285389, `rotation3` = 0.638948 WHERE `guid` = 6941436 AND `id` = 515743 AND `map` = 1;
-- High Seas Axe
UPDATE `gameobject` SET `position_x` = -7012.4302, `position_y` = -4790.6796, `position_z` = 8.9334, `orientation` = 3.7295, `rotation0` = -0.165966, `rotation1` = 0.663574, `rotation2` = -0.688454, `rotation3` = 0.241155 WHERE `guid` = 6941829 AND `id` = 515903 AND `map` = 1;
-- Desert Cache
UPDATE `gameobject` SET `position_x` = -7406.2095, `position_y` = -3880.5653, `position_z` = 8.7322, `orientation` = 2.5864, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.961717, `rotation3` = 0.274045 WHERE `guid` = 6941627 AND `id` = 515837 AND `map` = 1;
-- Stylish Racing Hat
UPDATE `gameobject` SET `position_x` = -7038.8562, `position_y` = -3538.8949, `position_z` = 11.5768, `orientation` = 2.0920, `rotation0` = 0.069558, `rotation1` = 0.120144, `rotation2` = 0.857044, `rotation3` = 0.496189 WHERE `guid` = 6942267 AND `id` = 515839 AND `map` = 1;
-- Deadman Gauntlets
UPDATE `gameobject` SET `position_x` = -7531.0000, `position_y` = -3599.0000, `position_z` = 12.4420, `orientation` = 2.2650, `rotation0` = 0.040427, `rotation1` = -0.018949, `rotation2` = 0.904568, `rotation3` = 0.423986 WHERE `guid` = 6941616 AND `id` = 515745 AND `map` = 1;
-- Dead Adventurer
UPDATE `gameobject` SET `position_x` = -7715.0000, `position_y` = -3254.0000, `position_z` = 80.2869, `orientation` = 0.5234, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.258742, `rotation3` = 0.965946 WHERE `guid` = 6942131 AND `id` = 515744 AND `map` = 1;
-- Sturdy Coffin Lid
UPDATE `gameobject` SET `position_x` = -7741.1955, `position_y` = -3023.2561, `position_z` = 40.5606, `orientation` = 4.1484, `rotation0` = 0.414427, `rotation1` = -0.553293, `rotation2` = -0.672083, `rotation3` = 0.265370 WHERE `guid` = 6941913 AND `id` = 515770 AND `map` = 1;
-- Unfortunate Shoulderpad
UPDATE `gameobject` SET `position_x` = -8129.0000, `position_y` = -3185.0000, `position_z` = 26.5339, `orientation` = 1.9486, `rotation0` = -0.028577, `rotation1` = -0.042086, `rotation2` = 0.826235, `rotation3` = 0.561024 WHERE `guid` = 6942119 AND `id` = 515904 AND `map` = 1;
-- Damp Ring
UPDATE `gameobject` SET `position_x` = -8375.1396, `position_y` = -3059.3999, `position_z` = 2.9089, `orientation` = 0.8467, `rotation0` = -0.283260, `rotation1` = 0.628649, `rotation2` = 0.297535, `rotation3` = 0.660331 WHERE `guid` = 6941603 AND `id` = 515771 AND `map` = 1;
-- Dunemaul Champion Hammer
UPDATE `gameobject` SET `position_x` = -8533.2998, `position_y` = -3072.5000, `position_z` = 7.5615, `orientation` = 2.6459, `rotation0` = -0.157874, `rotation1` = -0.718643, `rotation2` = 0.649879, `rotation3` = 0.190485 WHERE `guid` = 6941657 AND `id` = 515838 AND `map` = 1;
-- Carapace Carver
UPDATE `gameobject` SET `position_x` = -9072.0000, `position_y` = -3690.8000, `position_z` = 40.4345, `orientation` = 4.0636, `rotation0` = -0.242754, `rotation1` = 0.488728, `rotation2` = -0.750501, `rotation3` = 0.372778 WHERE `guid` = 6941525 AND `id` = 515775 AND `map` = 1;
-- Sand Cover
UPDATE `gameobject` SET `position_x` = -8983.7991, `position_y` = -2831.7200, `position_z` = 44.6910, `orientation` = 4.6696, `rotation0` = 0.042282, `rotation1` = -0.058776, `rotation2` = -0.719666, `rotation3` = 0.690535 WHERE `guid` = 6942118 AND `id` = 515748 AND `map` = 1;
-- Disturbed Sand
UPDATE `gameobject` SET `position_x` = -8635.0000, `position_y` = -2564.0000, `position_z` = 29.9452, `orientation` = 1.5223, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.689769, `rotation3` = 0.724029 WHERE `guid` = 6941668 AND `id` = 515747 AND `map` = 1;
-- Hidden Cache
UPDATE `gameobject` SET `position_x` = -8347.3328, `position_y` = -2011.0460, `position_z` = 7.1473, `orientation` = 4.0535, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.897844, `rotation3` = 0.440314 WHERE `guid` = 6942356 AND `id` = 515723 AND `map` = 1;
-- Dunemaul Crate
UPDATE `gameobject` SET `position_x` = -8278.5000, `position_y` = -2894.1036, `position_z` = 11.6697, `orientation` = 2.4279, `rotation0` = -0.067134, `rotation1` = -0.058472, `rotation2` = 0.934451, `rotation3` = 0.344782 WHERE `guid` = 6941658 AND `id` = 515772 AND `map` = 1;
-- Buried Wood
UPDATE `gameobject` SET `position_x` = -8053.5801, `position_y` = -3925.0267, `position_z` = 10.4201, `orientation` = 1.5778, `rotation0` = 0.518635, `rotation1` = 0.433637, `rotation2` = 0.561598, `rotation3` = 0.477059 WHERE `guid` = 6942126 AND `id` = 515901 AND `map` = 1;
-- Executioner's Axe
UPDATE `gameobject` SET `position_x` = -7182.3464, `position_y` = -3978.4832, `position_z` = 10.9323, `orientation` = 2.6874, `rotation0` = 0.159537, `rotation1` = 0.690336, `rotation2` = 0.687558, `rotation3` = 0.158895 WHERE `guid` = 6941710 AND `id` = 90492 AND `map` = 1;

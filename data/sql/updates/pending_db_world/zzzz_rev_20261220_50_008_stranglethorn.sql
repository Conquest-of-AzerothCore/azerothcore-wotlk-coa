-- MatodanDLC ntT3GRzuWpI (4:58, 37:27, 1:17:24, 1:19:07), Roman 1YRZsMFcJhw / 2I43ipyYeQg / yM1Kf6l5Llw.
-- Quest 254048 is optional. The six local mechanics at the rig already provide five kills.
-- Keep the original sword pickup 6940672 at the note. Our two menu IDs avoid Lakeshire's 60073/60074.

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `gossip_menu_id`, `type`, `rank`, `HealthModifier`, `DamageModifier`, `unit_flags`, `dynamicflags`, `type_flags`, `flags_extra`, `CreatureImmunitiesId`, `lootid`, `AIName`, `VerifiedBuild`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags2`) VALUES
(65315, 'Kwexle Niftcoil', NULL, 34, 34, 120, 3, 58089, 7, 0, 1.128, 1, 512, 0, 0, 2, 0, 0, 'SmartAI', 12340, 1, 2000, 2000, 2048),
(449336, 'Overseer Shockzip', NULL, 35, 35, 47, 0, 0, 9, 1, 2.5, 1.7, 0, 0, 0, 0, -93, 449336, 'SmartAI', 12340, 1, 2000, 2000, 2048),
(254623, 'Slain Panther', NULL, 31, 31, 35, 0, 0, 7, 0, 80, 1, 33555200, 32, 128, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(1842301, 'Slain Bloodscalp', NULL, 32, 32, 35, 0, 0, 7, 0, 1, 1, 33555200, 32, 128, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(1842302, 'Fallen Hunter', NULL, 32, 32, 35, 0, 0, 7, 0, 1, 1, 33555200, 32, 128, 2, 0, 0, '', 12340, 1, 2000, 2000, 2048)
ON DUPLICATE KEY UPDATE
  `name` = VALUES(`name`),
  `subname` = VALUES(`subname`),
  `minlevel` = VALUES(`minlevel`),
  `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`),
  `npcflag` = VALUES(`npcflag`),
  `gossip_menu_id` = VALUES(`gossip_menu_id`),
  `type` = VALUES(`type`),
  `rank` = VALUES(`rank`),
  `HealthModifier` = VALUES(`HealthModifier`),
  `DamageModifier` = VALUES(`DamageModifier`),
  `unit_flags` = VALUES(`unit_flags`),
  `dynamicflags` = VALUES(`dynamicflags`),
  `type_flags` = VALUES(`type_flags`),
  `flags_extra` = VALUES(`flags_extra`),
  `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`),
  `lootid` = VALUES(`lootid`),
  `AIName` = VALUES(`AIName`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`),
  `unit_class` = VALUES(`unit_class`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_flags2` = VALUES(`unit_flags2`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (65315, 254623, 449336, 1842301, 1842302);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(65315, 0, 7200, 1, 1.0),
(449336, 0, 1269, 1, 1.0),
(254623, 0, 599, 1, 1.0),
(1842301, 0, 4570, 1, 0.5),
(1842301, 1, 4572, 1, 0.5),
(1842302, 0, 49, 1, 1.0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (1842302);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(1842302, 49, 1, 0, 1, 2, 4, 2, 1, 3, 0, 0, 0, 0, 20217, 19155, 19147, 19154, 19152, 20333, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (254623, 1842301, 1842302);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`) VALUES
(254623, 7, 1),
(1842301, 7, 1),
(1842302, 7, 1);

DELETE FROM `npc_text` WHERE `ID` IN (58089, 184230, 184231);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(58089, 'You look like someone who can handle trouble without askin'' too many questions. Name''s Kwexle. Used to be part of a crew I would rather not talk about.\n\nLet''s just say I got reasons for wantin'' to cause a little disruption around here... and you might be just the type to help.', 'You look like someone who can handle trouble without askin'' too many questions. Name''s Kwexle. Used to be part of a crew I would rather not talk about.\n\nLet''s just say I got reasons for wantin'' to cause a little disruption around here... and you might be just the type to help.', 1),
(184230, '<The camp sits abandoned.>', '<The camp sits abandoned.>', 1),
(184231, '<The note laying next to the body looks to be written hastily, using mud from the ground as ink.>\n\nI know you''ll find this eventually, S.J., and I know you''ll call me a fool for not running back to Hemet''s camp.\n\nEven if I''m not under your employment anymore, I spent too many years as your bodyguard to bring danger to you now.\n\nI got some distance between them, enough to write this out, but I expect they''ll find me soon. I''m too tired to keep running, but this sword has defended us both thus far, so I''ll make my final stand beneath this bridge.\n\nIf you''re seeing this, then I likely lost. I know I don''t have much chance, but I hope I at least took those brutes with me. They''re close now. I hear them. Goodbye, my dear friend.', '<The note laying next to the body looks to be written hastily, using mud from the ground as ink.>\n\nI know you''ll find this eventually, S.J., and I know you''ll call me a fool for not running back to Hemet''s camp.\n\nEven if I''m not under your employment anymore, I spent too many years as your bodyguard to bring danger to you now.\n\nI got some distance between them, enough to write this out, but I expect they''ll find me soon. I''m too tired to keep running, but this sword has defended us both thus far, so I''ll make my final stand beneath this bridge.\n\nIf you''re seeing this, then I likely lost. I know I don''t have much chance, but I hope I at least took those brutes with me. They''re close now. I hear them. Goodbye, my dear friend.', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (58089, 184230, 184231);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(58089, 58089),
(184230, 184230),
(184231, 184231);

DELETE FROM `creature` WHERE `guid` IN (12823000, 12823001, 12823002, 12823003, 12823004, 12823005, 12823006, 12823007, 12823008);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(12823000, 65315, 0, 0, -11871.1, -307.992, 11.642, 5.21, 120, 'Kwexle looking across Lake Nazferiti'),
(12823001, 449336, 0, 0, -12033.5, -666.889, 14.336, 1.92, 180, 'Shockzip on the Venture Co. road'),
(12823002, 254623, 0, 0, -11808.36, 437.24, 49.116, 3.27, 300, 'Panther by the gap in the stakes'),
(12823003, 254623, 0, 0, -11817.86, 433.12, 47.413, 2.21, 300, 'Panther below the cooking fire'),
(12823004, 254623, 0, 0, -11821.56, 441.68, 48.311, 1.12, 300, 'Panther in the brush'),
(12823005, 1842301, 0, 0, -11765.65, -146.82, 3.639, 4.17, 300, 'Bloodscalp beside the trail'),
(12823006, 1842301, 0, 0, -11760.37, -146.04, 4.68, 0.78, 300, 'Bloodscalp on the bank'),
(12823007, 1842301, 0, 0, -11767.12, -141.26, 3.629, 2.86, 300, 'Bloodscalp below the sword'),
(12823008, 1842302, 0, 0, -11762.84, -141.91, 3.688, 4.85, 300, 'Lyonel at the foot of the bridge');

-- Same level band and model as Venture Co. Shredder 4260. Its salvage project belongs to another zone.
DELETE FROM `creature_loot_template` WHERE `Entry` = 449336;
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 449336, `Item`, `Reference`, `Chance`, 0, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
       REPLACE(`Comment`, 'Venture Co. Shredder', 'Overseer Shockzip')
FROM `creature_loot_template` WHERE `Entry` = 4260 AND `QuestRequired` = 0;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-12823001) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(-12823001, 0, 0, 0, 0, 0, 100, 0, 2100, 2400, 17100, 17400, 0, 11, 13443, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Shockzip - Whirlwind Shredder 11578''s opening attack'),
(-12823001, 0, 1, 0, 2, 0, 100, 1, 20, 80, 0, 0, 0, 11, 36203, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Shockzip - Venture Co. Shredder 4260''s attack at 20-80% health');

INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `AIName`, `VerifiedBuild`) VALUES
(254689, 2, 14, 'Plate of Food', 'Searching', 0.3, 43, 0, 184230, '', 12340),
(254691, 2, 163, 'Crumpled Note', 'Reading', 0.75, 43, 0, 184231, 'SmartGameObjectAI', 12340),
(254692, 7, 39, 'Wooden Chair', '', 1, 1, 1, 0, '', 12340),
(254694, 7, 138, 'Short Wooden Seat', '', 1, 1, 1, 0, '', 12340),
(1842301, 5, 7209, 'Round Table', '', 1.28, 0, 0, 0, '', 12340),
(1842302, 5, 192, 'Campfire', '', 1, 0, 0, 0, '', 12340),
(1842304, 5, 7083, 'Rocket Cart', '', 0.94, 0, 0, 0, '', 12340),
(1842307, 5, 7944, 'Serving Dish', '', 0.66, 0, 0, 0, '', 12340),
(1842308, 5, 7494, 'Field Provisions', '', 0.475, 0, 0, 0, '', 12340),
(1842309, 5, 1013383, 'Wooden Stakes', '', 0.84, 0, 0, 0, '', 12340),
(515572, 5, 34534, 'Invasion Plans', '', 1.0, 0, 0, 0, '', 12340),
(1842303, 5, 1006839, 'Broken Machine', '', 0.18, 0, 0, 0, '', 12340),
(1842305, 5, 1038129, 'Coffee Machine', '', 0.32, 0, 0, 0, '', 12340),
(1842306, 5, 8099, 'Power Cell', '', 1.0, 0, 0, 0, '', 12340),
(1842310, 5, 9277, 'Plunger', '', 1, 0, 0, 0, '', 12340),
(1842311, 5, 1011929, 'Battery', '', 0.2, 0, 0, 0, '', 12340),
(1842312, 5, 1009877, 'Workshop Engine', '', 0.52, 0, 0, 0, '', 12340),
(1842313, 5, 1009677, 'Workshop Plans', '', 1, 0, 0, 0, '', 12340),
(3207265, 7, 1009695, 'Chair', '', 0.76, 1, 1, 0, '', 12340),
(3232593, 5, 1009692, 'Goblin BBQ', '', 1.0, 0, 0, 0, '', 12340),
(3236150, 5, 1022713, 'Telescope Standing', '', 1.0, 0, 0, 0, '', 12340),
(3236920, 5, 1020723, 'Beachtowel', '', 1.0, 0, 0, 0, '', 12340),
(3281195, 5, 1020313, 'Crate', '', 1.15, 0, 0, 0, '', 12340),
(3316673, 5, 1025445, 'Gnome Bolts', '', 1.0, 0, 0, 0, '', 12340)
ON DUPLICATE KEY UPDATE
  `type` = VALUES(`type`),
  `displayId` = VALUES(`displayId`),
  `name` = VALUES(`name`),
  `castBarCaption` = VALUES(`castBarCaption`),
  `size` = VALUES(`size`),
  `Data0` = VALUES(`Data0`),
  `Data1` = VALUES(`Data1`),
  `Data3` = VALUES(`Data3`),
  `AIName` = VALUES(`AIName`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`);

-- The tarps and shelter follow their slopes. The meal keeps the exact SuperTrack position.
DELETE FROM `gameobject` WHERE `guid` IN (12823000, 12823001, 12823002, 12823003, 12823004, 12823005, 12823006, 12823007, 12823008, 12823009, 12823010, 12823011, 12823012, 12823013, 12823014, 12823015, 12823016, 12823017, 12823018, 12823019, 12823020, 12823021, 12823022, 12823023, 12823024, 12823025, 12823026, 12823027, 12823028, 12823029, 12823030, 12823031, 12823032, 12823033, 12823034, 12823035, 12823036, 12823037, 12823038, 12823039);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12823000, 254689, 0, -11813.9, 439.916, 50.167, 0.67734661, 0.041212723, -0.061913933, 0.332563417, 0.940143473, 0, 255, 1, 'Meal on round table, SuperTrack 8542'),
(12823001, 1842301, 0, -11813.9, 439.916, 49.0222, 0.14443769, 0.055989922, -0.048958678, 0.074722171, 0.994426857, 0, 255, 1, 'Table aligned to hillside, surface under meal 50.153'),
(12823002, 254691, 0, -11762.5, -142.718, 3.784, 5.48, 0, 0, 0.39088478, -0.92043962, 0, 255, 1, 'Note beneath rope bridge 64081'),
(12823003, 254694, 0, -11813.55, 438.06, 48.819, 1.84, 0, 0, 0.79560162, 0.60582016, 0, 255, 1, 'Short seat at the meal'),
(12823004, 254692, 0, -11815.76, 440.61, 48.9743, 5.94507687, -0.090566081, 0.041159134, 0.165000588, -0.981263735, 0, 255, 1, 'Chair facing the meal'),
(12823005, 181301, 0, -11812.73, 441.68, 49.2699, 0.15660171, 0.047237423, -0.034557789, 0.079777698, 0.995092912, 0, 255, 1, 'Open shelter aligned to the slope'),
(12823006, 1842302, 0, -11817.86, 437.58, 48.178, 2.61, 0, 0, 0.96488363, 0.26267771, 0, 255, 1, 'Campfire clear of the canopy'),
(12823007, 180043, 0, -11816.83, 444.23, 49.302, 1.06, 0, 0, 0.50553334, 0.86280707, 0, 255, 1, 'Torch facing the trail'),
(12823008, 1842309, 0, -11811.35, 438.25, 48.8781, 5.91, -0.042292515, -0.224020299, 0.180626583, -0.956765534, 0, 255, 1, 'Downhill stakes, angled out from the meal'),
(12823009, 1842309, 0, -11818.16, 441.18, 48.5512, 3.34, -0.187930342, -0.018704781, 0.977176064, -0.097258717, 0, 255, 1, 'Wooden stakes at the edge of the clearing'),
(12823010, 188181, 0, -11874.21485, -302.82772, 11.9122, 4.07718531, -0.019352397, 0.030191856, 0.892048897, -0.45051382, 0, 255, 1, 'Yellow and blue awning on the workshop flank'),
(12823011, 1842303, 0, -11878.78234, -305.86812, 11.64517, 5.26718531, -0.026729461, 0.004859387, 0.486448053, -0.873287017, 0, 255, 1, 'Gear train pointing toward the lake'),
(12823012, 193584, 0, -11871.85044, -304.07462, 13.01684, 0.55967356, 0.015154605, -0.038024251, 0.276126474, 0.960249272, 0, 255, 1, 'Bucket on the far side of the bench'),
(12823013, 3236920, 0, -11870.40825, -307.17177, 11.7787, 4.08918531, -0.039805983, -0.011667429, 0.889221395, -0.455592652, 0, 255, 1, 'Red beach towel with the yellow star behind Kwexle'),
(12823014, 1842304, 0, -11865.32, -310.31, 11.72951, 1.96, 0.006024937, -0.057309781, 0.828204713, 0.557455148, 0, 255, 1, 'Parked wagon full of explosives'),
(12823015, 3207265, 0, -11874.03456, -306.04306, 11.60859, 0.494, 0.002878752, -0.021492943, 0.244387143, 0.969435243, 0, 255, 1, 'Small workshop chair facing the blueprints'),
(12823016, 188184, 0, -11870.8761, -305.24166, 12.17741, 4.10718531, -0.006643699, 0.034202097, 0.885007412, -0.464271428, 0, 255, 1, 'Red workshop canopy over the table and grill'),
(12823017, 193671, 0, -11871.57839, -304.65986, 11.78607, 5.69218531, -0.033396538, 0.023668057, 0.290493751, -0.956000981, 0, 255, 1, 'Worktable with the purple cloth'),
(12823018, 1842305, 0, -11871.17883, -304.95839, 13.02547, 4.40475841, -0.040916365, -0.001164808, 0.806879786, -0.589295771, 0, 255, 1, 'Copper coffee machine on the purple cloth'),
(12823019, 1842306, 0, -11873.73159, -303.6954, 11.70578, 4.81718531, -0.0, 0.0, 0.669102154, -0.743170443, 0, 255, 1, 'Red power cell beside the tools'),
(12823020, 1842307, 0, -11813.979, 439.775, 50.13, 1.69555821, 0.006113902, -0.074124515, 0.745899421, 0.661892914, 0, 255, 1, 'Serving dish under the ribs'),
(12823021, 181145, 0, -11813.2, 439.601, 50.1792, 1.54524392, 0.011650842, -0.073458025, 0.69420712, 0.715922238, 0, 255, 1, 'Second helping by the quest item'),
(12823022, 1842308, 0, -11812.68, 438.57, 49.0106, 0.55457861, 0.054507317, -0.065764186, 0.275345661, 0.957543102, 0, 255, 1, 'Provision tub by the stool'),
(12823023, 180403, 0, -11816.49, 438.69, 48.553, 2.0190544, -0.008442211, -0.104184172, 0.839537808, 0.533151626, 0, 255, 1, 'Packing crate on the sheltered side'),
(12823024, 179967, 0, -11817.47, 439.68, 48.5983, 1.0849583, 0.035820666, -0.103653535, 0.511034837, 0.852535172, 0, 255, 1, 'Barrel by the packing crate'),
(12823025, 1842309, 0, -11810.98, 439.77, 49.0755, 0.15, -0.01598606, 0.21274767, 0.073204555, 0.974229936, 0, 255, 1, 'Second row of wooden stakes'),
(12823026, 1842309, 0, -11810.84, 441.31, 49.3031, 0.57, -0.054478905, 0.185950313, 0.275828862, 0.941473828, 0, 255, 1, 'Rear stakes beside the shelter'),
(12823027, 1842309, 0, -11818.47, 439.86, 48.2953, 3.62, -0.240359615, -0.058617185, 0.941324536, -0.229563498, 0, 255, 1, 'Downhill stakes by the barrel'),
(12823028, 3232593, 0, -11868.89668, -306.10515, 11.95227, 4.06718531, -0.078631705, -0.022571968, 0.892344832, -0.443878656, 0, 255, 1, 'Open grill with the green coil'),
(12823029, 3281195, 0, -11875.47144, -304.63399, 11.58108, 4.25718531, -0.004034452, -0.009343146, 0.848354021, -0.529331545, 0, 255, 1, 'Open supply crate under the blue awning'),
(12823030, 1842310, 0, -11868.5529, -310.20376, 11.63302, 5.08718531, -0.0, 0.0, 0.562990674, -0.826463248, 0, 255, 1, 'Plunger beside the loaded wagon'),
(12823031, 1842311, 0, -11880.98992, -304.65456, 11.86185, 0.494, 0.14413964, 0.050686938, 0.239548539, 0.958786262, 0, 255, 1, 'Battery with four green coils'),
(12823032, 3236150, 0, -11876.73399, -309.2988, 11.50459, 3.81718531, -0.002618909, -0.003756996, 0.943474082, -0.33141467, 0, 255, 1, 'Tripod telescope looking out over the water'),
(12823033, 193584, 0, -11873.85996, -304.58978, 11.66784, 4.35718531, -0.0, 0.0, 0.820908439, -0.571059834, 0, 255, 1, 'Tool bucket beside the power cell'),
(12823034, 3316673, 0, -11874.71714, -305.67295, 11.59318, 5.87718531, -0.0, 0.0, 0.201608632, -0.97946616, 0, 255, 1, 'Spare bolts near the bucket'),
(12823035, 1842312, 0, -11868.20242, -308.28534, 11.78648, 2.874, -0.017202315, -0.048666289, 0.989812583, 0.132690325, 0, 255, 1, 'Small engine between the grill and wagon'),
(12823036, 515572, 0, -11872.54735, -304.67643, 12.95085, 4.29458988, -0.040790462, -0.003412312, 0.838054616, -0.544048669, 0, 255, 1, 'Drawing on the worktop'),
(12823037, 180211, 0, -11870.51748, -305.30011, 13.05128, 6.07153608, -0.028325619, 0.029549365, 0.104716805, -0.993659341, 0, 255, 1, 'Mallet on the worktop'),
(12823038, 181307, 0, -11870.97136, -305.63608, 13.03707, 0.51954293, 0.015912008, -0.037713574, 0.256867544, 0.96557939, 0, 255, 1, 'Tin mug beside the coffee machine'),
(12823039, 1842313, 0, -11872.02377, -305.52087, 12.95155, 4.13422695, -0.040387308, -0.006661156, 0.878851755, -0.475335763, 0, 255, 1, 'Technical drawing across the purple cloth');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-12823002) AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(-12823002, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 56, 354315, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 'Crumpled Note - Reading gives Lyonel''s Note to the reader');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = -12823002 AND `SourceId` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(22, 1, -12823002, 1, 0, 9, 0, 254083, 0, 0, 'Only while searching for Lyonel'),
(22, 1, -12823002, 1, 0, 2, 0, 354315, 1, 1, 'Only one copy of the note');

DELETE FROM `creature_queststarter` WHERE `quest` IN (254048, 254049, 254050, 254082);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(2498, 254048),
(65315, 254049),
(65315, 254050),
(718, 254082);

DELETE FROM `creature_questender` WHERE `quest` IN (254048, 254049, 254050, 254083);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(65315, 254048),
(65315, 254049),
(65315, 254050),
(718, 254083);

DELETE FROM `gameobject_queststarter` WHERE `quest` IN (254083);
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(254689, 254083);

DELETE FROM `gameobject_questender` WHERE `quest` IN (254082);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(254689, 254082);

-- Sir S. J. Erlgadin at Nesingwary's Expedition. The ground under the
-- center is 11.154 and slopes up to 11.165 at the forward boot.
UPDATE `creature`
SET `position_z` = 11.165
WHERE `guid` = 533 AND `id` = 718 AND `map` = 0
  AND ABS(`position_x` + 11617.4) < 0.001
  AND ABS(`position_y` + 48.0135) < 0.001
  AND ABS(`position_z` - 11.0552) < 0.001;

-- Nesingwary's Expedition. Keep the original positions and facings.
-- Jaquilina Dramet
UPDATE `creature`
SET `position_z` = 11.255
WHERE `guid` = 529 AND `id` = 2483 AND `map` = 0
  AND ABS(`position_x` + 11622.1) < 0.001 AND ABS(`position_y` + 60.6165) < 0.001
  AND ABS(`position_z` - 11.038) < 0.001;
-- Hemet Nesingwary Jr.
UPDATE `creature`
SET `position_z` = 11.2602
WHERE `guid` = 532 AND `id` = 715 AND `map` = 0
  AND ABS(`position_x` + 11646.3) < 0.001 AND ABS(`position_y` + 44.67) < 0.001
  AND ABS(`position_z` - 11.02) < 0.001;

-- The Lone Hunter, Stranglethorn Vale. See 2I43ipyYeQg at 01:37-01:47.
-- Keep the meal, note, Panther Claw and their quest and loot bindings.
-- The sloping plank floor is the reference plane for the furnishings.
START TRANSACTION;

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `VerifiedBuild`) VALUES
(1845340, 5, 1052341, 'Highmountain Tent', 0.473, 0, 0, 12340),
(1845341, 5, 7439, 'Timber Platform', 0.192, 0, 0, 12340),
(1845342, 5, 1014515, 'Frostwolf Tent', 0.355, 0, 0, 12340),
(1845343, 5, 1030877, 'Round Table', 1, 0, 0, 12340),
(1845344, 7, 1047037, 'Stool', 1.21, 1, 1, 12340),
(1845345, 5, 6801, 'Wooden Bowl', 1, 0, 0, 12340),
(1845346, 5, 1028860, 'Roasted Haunch', 1.05, 0, 0, 12340),
(1845347, 5, 1009908, 'Shellfish Bucket', 1, 0, 0, 12340),
(1845348, 5, 1036926, 'Camp Provisions', 0.749, 0, 0, 12340),
(1845349, 5, 1036926, 'Fruit Crates', 0.633, 0, 0, 12340),
(1845350, 5, 7965, 'Banana Bunch', 0.546, 0, 0, 12340),
(1845351, 5, 1010282, 'Water Bucket', 0.581, 0, 0, 12340),
(1845352, 5, 1016975, 'Campfire', 0.84, 0, 0, 12340),
(1845353, 5, 4094, 'Camp Torch', 0.7, 0, 0, 12340),
(1845354, 5, 1019432, 'Timber Stakes', 0.89, 0, 0, 12340),
(1845355, 5, 1019432, 'Sharpened Logs', 0.73, 0, 0, 12340) ON DUPLICATE KEY UPDATE `displayId` = `displayId`;

UPDATE `gameobject`
SET `position_x` = -11814.6723, `position_y` = 438.4565, `position_z` = 51.423,
    `orientation` = 0.342, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.170167849, `rotation3` = 0.985415092
WHERE `guid` = 6940865 AND `id` = 254347 AND `map` = 0;

UPDATE `gameobject`
SET `position_x` = -11813.9, `position_y` = 439.916, `position_z` = 50.227,
    `orientation` = 0.42, `rotation0` = 0.041827218, `rotation1` = -0.047889602, `rotation2` = 0.209721542, `rotation3` = 0.975691521
WHERE `guid` = 12823000 AND `id` = 254689 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845343, `position_x` = -11813.7688, `position_y` = 439.7566, `position_z` = 49.14469,
    `orientation` = 6.19318531, `rotation0` = -0.052551403, `rotation1` = 0.035794973, `rotation2` = 0.043084943, `rotation3` = -0.997046016,
    `Comment` = 'Lyonel''s Camp - Round Table'
WHERE `guid` = 12823001 AND `id` = 1842301 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845344, `position_x` = -11814.7364, `position_y` = 439.6601, `position_z` = 49.06876,
    `orientation` = 6.25318531, `rotation0` = -0.051450482, `rotation1` = 0.037360113, `rotation2` = 0.013062849, `rotation3` = -0.997890992,
    `Comment` = 'Lyonel''s Camp - Stool'
WHERE `guid` = 12823003 AND `id` = 254694 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845342, `position_x` = -11815.6272, `position_y` = 441.0257, `position_z` = 49.14261,
    `orientation` = 4.83318531, `rotation0` = -0.063349683, `rotation1` = -0.005454147, `rotation2` = 0.663306388, `rotation3` = -0.745641808,
    `Comment` = 'Lyonel''s Camp - Frostwolf Tent'
WHERE `guid` = 12823004 AND `id` = 254692 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845340, `position_x` = -11814.9138, `position_y` = 439.5858, `position_z` = 48.68,
    `orientation` = 4.62238898, `rotation0` = -0, `rotation1` = 0, `rotation2` = 0.738200023, `rotation3` = -0.674581889,
    `Comment` = 'Lyonel''s Camp - Highmountain Tent'
WHERE `guid` = 12823005 AND `id` = 181301 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845352, `position_x` = -11811.8392, `position_y` = 441.7341, `position_z` = 49.46155,
    `orientation` = 1.05, `rotation0` = 0.026739036, `rotation1` = -0.033187451, `rotation2` = 0.500994849, `rotation3` = 0.864400242,
    `Comment` = 'Lyonel''s Camp - Campfire'
WHERE `guid` = 12823006 AND `id` = 1842302 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845353, `position_x` = -11816.9449, `position_y` = 436.7167, `position_z` = 48.01413,
    `orientation` = 1.25, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.585097273, `rotation3` = 0.81096312,
    `Comment` = 'Lyonel''s Camp - Camp Torch'
WHERE `guid` = 12823007 AND `id` = 180043 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845354, `position_x` = -11812.0148, `position_y` = 439.6666, `position_z` = 49.05665,
    `orientation` = 6.15318531, `rotation0` = -0.07267864, `rotation1` = 0.028421545, `rotation2` = 0.062996202, `rotation3` = -0.994958044,
    `Comment` = 'Lyonel''s Camp - Timber Stakes'
WHERE `guid` = 12823008 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845354, `position_x` = -11817.7244, `position_y` = 440.0392, `position_z` = 48.52732,
    `orientation` = 3.09159265, `rotation0` = -0.06887505, `rotation1` = -0.085368406, `rotation2` = 0.993784343, `rotation3` = 0.019003763,
    `Comment` = 'Lyonel''s Camp - Timber Stakes'
WHERE `guid` = 12823009 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845345, `position_x` = -11813.9414, `position_y` = 439.8464, `position_z` = 50.1037,
    `orientation` = 1.69, `rotation0` = 0.00550457, `rotation1` = -0.063345322, `rotation2` = 0.745113589, `rotation3` = 0.663899699,
    `Comment` = 'Lyonel''s Camp - Wooden Bowl'
WHERE `guid` = 12823020 AND `id` = 1842307 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845346, `position_x` = -11813.7969, `position_y` = 439.4338, `position_z` = 50.18344,
    `orientation` = 3.01, `rotation0` = -0.034690064, `rotation1` = -0.053287237, `rotation2` = 0.995929236, `rotation3` = 0.063890747,
    `Comment` = 'Lyonel''s Camp - Roasted Haunch'
WHERE `guid` = 12823021 AND `id` = 181145 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845347, `position_x` = -11813.8584, `position_y` = 438.7526, `position_z` = 49.01889,
    `orientation` = 0.5, `rotation0` = 0.03988819, `rotation1` = -0.049516284, `rotation2` = 0.248385558, `rotation3` = 0.966572131,
    `Comment` = 'Lyonel''s Camp - Shellfish Bucket'
WHERE `guid` = 12823022 AND `id` = 1842308 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845348, `position_x` = -11816.3461, `position_y` = 439.3797, `position_z` = 48.89682,
    `orientation` = 0.09, `rotation0` = 0.049113263, `rotation1` = -0.040383382, `rotation2` = 0.04690618, `rotation3` = 0.996873553,
    `Comment` = 'Lyonel''s Camp - Camp Provisions'
WHERE `guid` = 12823023 AND `id` = 180403 AND `map` = 0;

UPDATE `gameobject`
SET `position_x` = -11816.4906, `position_y` = 438.468, `position_z` = 48.78827,
    `orientation` = 0.38, `rotation0` = 0.042772827, `rotation1` = -0.047046949, `rotation2` = 0.190245245, `rotation3` = 0.979675363,
    `Comment` = 'Lyonel''s Camp - Barrel'
WHERE `guid` = 12823024 AND `id` = 179967 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845355, `position_x` = -11812.4672, `position_y` = 437.146, `position_z` = 48.66753,
    `orientation` = 5.75318531, `rotation0` = -0.094246552, `rotation1` = 0.029146069, `rotation2` = 0.260302342, `rotation3` = -0.96047425,
    `Comment` = 'Lyonel''s Camp - Sharpened Logs'
WHERE `guid` = 12823025 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845349, `position_x` = -11813.6665, `position_y` = 441.3578, `position_z` = 49.30071,
    `orientation` = 6.07318531, `rotation0` = -0.054612011, `rotation1` = 0.032564679, `rotation2` = 0.103061315, `rotation3` = -0.992640637,
    `Comment` = 'Lyonel''s Camp - Fruit Crates'
WHERE `guid` = 12823026 AND `id` = 1842309 AND `map` = 0;

UPDATE `gameobject`
SET `id` = 1845351, `position_x` = -11813.0788, `position_y` = 440.0929, `position_z` = 49.21598,
    `orientation` = 1.83, `rotation0` = 0.001057447, `rotation1` = -0.063575246, `rotation2` = 0.789753501, `rotation3` = 0.610120052,
    `Comment` = 'Lyonel''s Camp - Water Bucket'
WHERE `guid` = 12823027 AND `id` = 1842309 AND `map` = 0;

DELETE FROM `gameobject`
WHERE `guid` BETWEEN 12845140 AND 12845143 AND `map` = 0
  AND `id` IN (1845341, 1845350, 1845353, 1845355) AND `Comment` LIKE 'Lyonel''s Camp - %';
INSERT INTO `gameobject`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
     `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`)
VALUES
(12845140, 1845341, 0, 33, 0, 1, 1, -11814.9062, 439.6694, 48.57172, 6.19318531, -0.052551403, 0.035794973, 0.043084943, -0.997046016, 0, 255, 1, 'Lyonel''s Camp - Timber Platform'),
(12845141, 1845350, 0, 33, 0, 1, 1, -11813.3319, 441.4271, 49.72541, 0.52, 0.039393749, -0.049910546, 0.257986389, 0.964053989, 0, 255, 1, 'Lyonel''s Camp - Banana Bunch'),
(12845142, 1845353, 0, 33, 0, 1, 1, -11813.3826, 436.5258, 48.4301, 2.01, 0, -0, 0.844161967, 0.536088215, 0, 255, 1, 'Lyonel''s Camp - Camp Torch'),
(12845143, 1845355, 0, 33, 0, 1, 1, -11817.8439, 437.2798, 47.9879, 3.47159265, -0.087818427, -0.071347932, 0.979158717, -0.168658247, 0, 255, 1, 'Lyonel''s Camp - Sharpened Logs');

UPDATE `creature`
SET `position_x` = -11810.584, `position_y` = 434.9378, `position_z` = 48.5998,
    `orientation` = 3.46
WHERE `guid` = 12823002 AND `id` = 254623 AND `map` = 0;

UPDATE `creature`
SET `position_x` = -11814.6366, `position_y` = 432.5323, `position_z` = 47.73834,
    `orientation` = 0.97
WHERE `guid` = 12823003 AND `id` = 254623 AND `map` = 0;

UPDATE `creature`
SET `position_x` = -11818.761, `position_y` = 434.5612, `position_z` = 47.52688,
    `orientation` = 5.93318531
WHERE `guid` = 12823004 AND `id` = 254623 AND `map` = 0;

COMMIT;

-- The Lone Hunter, under the bridge. Fit both pickups to the slope on opposite sides of the hunter.
START TRANSACTION;

-- Jungle Defender
UPDATE `gameobject`
SET `position_x` = -11764.8, `position_y` = -142.56, `position_z` = 3.590398,
    `orientation` = 3.92,
    `rotation0` = -0.292107047, `rotation1` = 0.645489987, `rotation2` = 0.662149381, `rotation3` = -0.244078569
WHERE `guid` = 6940672 AND `id` = 254353 AND `map` = 0
  AND ABS(`position_x` + 11764.4) < 0.001 AND ABS(`position_y` + 143.8) < 0.001
  AND ABS(`position_z` - 4.366) < 0.001;

-- Crumpled Note
UPDATE `gameobject`
SET `position_x` = -11762.9, `position_y` = -143.44, `position_z` = 3.699963,
    `orientation` = 5.99,
    `rotation0` = 0.00104554, `rotation1` = 0.063217407, `rotation2` = 0.145266354, `rotation3` = -0.987370322
WHERE `guid` = 12823002 AND `id` = 254691 AND `map` = 0
  AND ABS(`position_x` + 11762.5) < 0.001 AND ABS(`position_y` + 142.718) < 0.001
  AND ABS(`position_z` - 3.784) < 0.001;

-- Fallen Hunter
UPDATE `creature`
SET `position_x` = -11763.7, `position_y` = -141.82, `position_z` = 3.674
WHERE `guid` = 12823008 AND `id` = 1842302 AND `map` = 0
  AND ABS(`position_x` + 11762.84) < 0.001 AND ABS(`position_y` + 141.91) < 0.001
  AND ABS(`position_z` - 3.688) < 0.001;

COMMIT;

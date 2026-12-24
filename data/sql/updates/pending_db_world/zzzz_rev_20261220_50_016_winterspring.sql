-- Felmantle Outpost. The four Fel's Angels stand at the cauldron, entrance and north approach.
-- The two quest records and POIs are in the cache import. Existing Hederine keep their combat scripts and loot.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`,
 `unit_flags`, `unit_flags2`, `type`, `HealthModifier`, `ManaModifier`, `BaseAttackTime`, `RangeAttackTime`,
 `flags_extra`) VALUES
(254911, 'Selvrin the Stalwart', 'Fel''s Angels', 184310, 60, 60, 35, 3, 1, 512, 2048, 7, 1.368, 1, 2000, 2000, 2),
(254912, 'Kelathris the Silent', 'Fel''s Angels', 0, 60, 60, 35, 0, 1, 512, 2048, 7, 1.368, 1, 2000, 2000, 2),
(254913, 'Valanar the Ravenous', 'Fel''s Angels', 184312, 60, 60, 35, 1, 1, 512, 2048, 7, 1.368, 1, 2000, 2000, 2),
(254914, 'Dealer Aurolyn', 'Fel''s Angels', 184313, 60, 60, 35, 131, 1, 512, 2048, 7, 1.368, 1, 2000, 2000, 2)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`),
    `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
    `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
    `flags_extra` = VALUES(`flags_extra`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (254911, 254912, 254913, 254914);
INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(254911, 0, 15476, 1, 1, 0),
(254912, 0, 15476, 1, 1, 0),
(254913, 0, 15476, 1, 1, 0),
(254914, 0, 15475, 1, 1, 0);

-- The streamed elf displays 649164-649167 are absent locally. Match the filmed blindfolds, glaives and robes.
DELETE FROM `creature_display_preset` WHERE `entry` IN (254911, 254912, 254913, 254914);
INSERT INTO `creature_display_preset`
(`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`,
 `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`,
 `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(254911, 15476, 10, 0, 4, 2, 2, 2, 2, 0, 0, 10486, 102422, 71105, 102424, 102506, 102421, 102838, 102423, 102419, 0,
 0),
(254912, 15476, 10, 0, 4, 0, 2, 4, 8, 0, 0, 10486, 0, 71105, 0, 102466, 102409, 102429, 102411, 102412, 0, 0),
(254913, 15476, 10, 0, 4, 1, 1, 6, 2, 0, 0, 10486, 102410, 138410, 0, 102466, 102409, 102429, 102411, 102412, 0, 0),
(254914, 15475, 10, 1, 8, 0, 2, 5, 1, 0, 0, 0, 0, 0, 102424, 102506, 102421, 102838, 102423, 102419, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (254912, 254913) AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(254912, 1, 32837, 32838, 0),
(254913, 1, 32837, 32838, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (254912, 254913);
INSERT INTO `creature_template_addon` (`entry`, `bytes2`) VALUES
(254912, 1),
(254913, 1);

DELETE FROM `creature` WHERE `guid` BETWEEN 12831000 AND 12831003 AND `id` IN (254911, 254912, 254913, 254914);
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`,
 `orientation`, `spawntimesecs`, `MovementType`) VALUES
(12831000, 254911, 1, 618, 1810, 0, 4418.168, -4150.342, 949.782, 5.504, 120, 0),
(12831001, 254912, 1, 618, 1810, 1, 4424.89, -4163.17, 949.773, 1.51, 120, 0),
(12831002, 254913, 1, 618, 1810, 1, 4438.65, -4150.17, 948.33, 0.82, 120, 0),
(12831003, 254914, 1, 618, 1810, 0, 4420.44, -4148.995, 949.783, 5.193, 120, 0);

-- CoA gossip records from 4 September 2026. The muffin line is attributed to Valanar by context.
-- The two versions of 25602 are intentionally different. The source reply IDs are not menu IDs.
DELETE FROM `npc_text` WHERE `ID` IN (184310, 25533, 25602, 25603, 25605);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(184310, 'Keep your voice down. The wind carries a long way in this gorge.', NULL, 1),
(25533, 'Are you here for Aurolyn, or the fel? ...Or possibly even both?$B$BI must warn you though, her latest batch is giving me a hankering like you wouldn''t believe. I''d kill for a muffin.$B$BNo, really. I would.', 'Are you here for Aurolyn, or the fel? ...Or possibly even both?$B$BI must warn you though, her latest batch is giving me a hankering like you wouldn''t believe. I''d kill for a muffin.$B$BNo, really. I would.', 1),
(25602, 'Well, well... look who''s crawling to me this time.$B$BI’m only teasing, of course—you’re much more charming than the usual wretches I deal with...  though not quite as handsomely rugged as my boys. Hm, pity.$B$BSo, tell me, did you come for the free sample, or are you here for the real deal?', 'Well, well... look who''s crawling to me this time.$B$BI’m only teasing, of course—you’re much more charming than the usual wretches I deal with...  though not quite as charming as me. Hm, pity.$B$BSo, tell me, did you come for the free sample, or are you here for the real deal?', 1),
(25603, 'As charming as your coinpurse is full.$B$BDo you need me to give you more compliments to butter you up, or are you going to save me the hassle and buy?', 'As charming as your coinpurse is full.$B$BDo you need me to give you more compliments to butter you up, or are you going to save me the hassle and buy?', 1),
(25605, 'Oh very well.$B$B<Aurolyn takes a step backwards and looks you up and down.>$B$BYou look strong, sturdy. Far more capable than the last poor sod who managed to make their way back here for my goods... then again you''re not quite as fel addicted as he was, not yet at least.$B$BWhere was I? Ah yes... compliments. There is an energy about you that''s difficult to ignore, and you''d certainly stand out in a crowd...or perhaps that''s simply the demon blood you''re covered in- who''s to say? You carry yourself well, you''re hopefully well off enough to buy my wares... and also smart enough, to let me stop here lest I make the hunters jealous.', 'Oh very well.$B$B<Aurolyn takes a step backwards and looks you up and down.>$B$BYou look strong, sturdy. Far more capable than the last poor sod who managed to make their way back here for my goods... then again you''re not quite as fel addicted as he was, not yet at least.$B$BWhere was I? Ah yes... compliments. There is an energy about you that''s difficult to ignore, and you''d certainly stand out in a crowd...or perhaps that''s simply the demon blood you''re covered in- who''s to say? You carry yourself well, you''re hopefully well off enough to buy my wares... and also smart enough, to let me stop here lest I make the hunters jealous.', 1);

DELETE FROM `gossip_menu` WHERE (`MenuID`, `TextID`) IN ((184310, 184310), (184312, 25533), (184313, 25602), (184314, 25603), (184315, 25605));
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184310, 184310),
(184312, 25533),
(184313, 25602),
(184314, 25603),
(184315, 25605);

-- Exiles lists all three wares for Aurolyn with unlimited stock and standard prices.
DELETE FROM `npc_vendor` WHERE `entry` = 254914 AND `item` IN (5878, 928102, 985878) AND `ExtendedCost` = 0;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(254914, 0, 5878, 0, 0, 0),
(254914, 1, 928102, 0, 0, 0),
(254914, 2, 985878, 0, 0, 0);

-- The two player prompts are reconstructed. Slot 0 always opens her own three-item stock.
DELETE FROM `gossip_menu_option` WHERE (`MenuID`, `OptionID`) IN ((184313, 0), (184313, 1), (184314, 0), (184314, 1), (184315, 0));
INSERT INTO `gossip_menu_option`
(`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(184313, 0, 1, 'Let me browse your goods.', 8097, 3, 128, 0),
(184313, 1, 0, 'How charming am I?', 0, 1, 1, 184314),
(184314, 0, 1, 'Let me browse your goods.', 8097, 3, 128, 0),
(184314, 1, 0, 'Go on. I could use another compliment.', 0, 1, 1, 184315),
(184315, 0, 1, 'Let me browse your goods.', 8097, 3, 128, 0);

DELETE FROM `creature_queststarter` WHERE (`id` = 254911 AND `quest` = 500002) OR (`id` = 254914 AND `quest` = 500003);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(254911, 500002),
(254914, 500003);

DELETE FROM `creature_questender` WHERE (`id` = 254911 AND `quest` = 500002) OR (`id` = 254914 AND `quest` = 500003);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(254911, 500002),
(254914, 500003);

-- Each clickable root sits just above its matching vine. A harvest removes both for the same respawn interval.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data8`, `Data10`,
 `Data12`, `AIName`) VALUES
(836217, 3, 980926, 'Felblight Root', 'Pulling', 1, 57, 836217, 1, 500003, 1, 1, 'SmartGameObjectAI'),
(936217, 5, 1059244, 'Felblight Root', '', 0.1, 0, 0, 0, 0, 0, 0, '')
ON DUPLICATE KEY UPDATE
    `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
    `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`),
    `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`), `Data8` = VALUES(`Data8`), `Data10` = VALUES(`Data10`),
    `Data12` = VALUES(`Data12`), `AIName` = VALUES(`AIName`);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (836217, 936217);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(836217, 0, 4),
(936217, 0, 16);

DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 836217 AND `Idx` = 0;
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(836217, 0, 662334, 0);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 836217 AND `Item` = 662334;
INSERT INTO `gameobject_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
 `Comment`) VALUES
(836217, 662334, 0, 100, 1, 1, 0, 1, 1, 'Felblight Root - Felblight Thorn');

DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (836217);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(836217, 1, 0, 0, 70, 0, 100, 0, 3, 0, 0, 0, 0, 0, 41, 1, 60, 0, 0, 0, 0, 20, 936217, 3, 0, 0, 0, 0, 0, 0, 'Felblight Root - On depletion - Hide the matching vine');

DELETE FROM `gameobject` WHERE (`guid` BETWEEN 12831100 AND 12831118 AND `id` = 836217)
   OR (`guid` BETWEEN 12831200 AND 12831218 AND `id` = 936217);
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`,
 `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(12831100, 836217, 1, 618, 2256, 4480.261, -4109.891, 935.459, 0.186, 0.092866, 0.9956786, 60, 255, 1),
(12831101, 836217, 1, 618, 2256, 4505.646, -4119.743, 934.017, 0.706, 0.3457144, 0.9383398, 60, 255, 1),
(12831102, 836217, 1, 618, 2256, 4524.861, -4079.004, 934.193, 4.994, 0.6008729, -0.7993446, 60, 255, 1),
(12831103, 836217, 1, 618, 2256, 4506.569, -4029.748, 935.27, 1.295, 0.6031943, 0.7975943, 60, 255, 1),
(12831104, 836217, 1, 618, 2256, 4546.196, -4051.172, 937.121, 3.841, 0.9394743, -0.3426194, 60, 255, 1),
(12831105, 836217, 1, 618, 2256, 4555.01, -4260.886, 903.513, 0.57, 0.2811575, 0.9596617, 60, 255, 1),
(12831106, 836217, 1, 618, 2256, 4498.805, -4317.743, 899.313, 3.712, 0.9596044, -0.2813529, 60, 255, 1),
(12831107, 836217, 1, 618, 2256, 4442.796, -4373.358, 902.665, 0.933, 0.449763, 0.8931479, 60, 255, 1),
(12831108, 836217, 1, 618, 2256, 4407.51, -4425.388, 896.924, 3.092, 0.9996926, 0.0247938, 60, 255, 1),
(12831109, 836217, 1, 618, 2256, 4376.509, -4369.756, 897.653, 5.57, 0.3490833, -0.9370917, 60, 255, 1),
(12831110, 836217, 1, 618, 2256, 4346.866, -4408.716, 897.412, 0.764, 0.3727771, 0.9279209, 60, 255, 1),
(12831111, 836217, 1, 618, 2256, 4355.243, -4457.652, 898.702, 2.923, 0.9940331, 0.1090789, 60, 255, 1),
(12831112, 836217, 1, 618, 2256, 4408.593, -4514.026, 900.145, 2.409, 0.9336603, 0.3581599, 60, 255, 1),
(12831113, 836217, 1, 618, 2256, 4599.175, -4575.457, 886.555, 6.17, 0.0565624, -0.9983991, 60, 255, 1),
(12831114, 836217, 1, 618, 2256, 4630.055, -4612.167, 881.784, 5.868, 0.2061048, -0.9785299, 60, 255, 1),
(12831115, 836217, 1, 618, 2256, 4594.516, -4643.134, 881.748, 1.023, 0.4894858, 0.8720113, 60, 255, 1),
(12831116, 836217, 1, 618, 2256, 4569.697, -4685.503, 881.255, 3.907, 0.9276584, -0.3734299, 60, 255, 1),
(12831117, 836217, 1, 618, 2256, 4633.39, -4684.54, 883.379, 1.57, 0.7068252, 0.7073883, 60, 255, 1),
(12831118, 836217, 1, 618, 2256, 4588.557, -4733.312, 883.801, 2.382, 0.9287402, 0.3707313, 60, 255, 1),
(12831200, 936217, 1, 618, 2256, 4480.261, -4109.891, 935.359, 0.186, 0.092866, 0.9956786, 60, 255, 1),
(12831201, 936217, 1, 618, 2256, 4505.646, -4119.743, 933.917, 0.706, 0.3457144, 0.9383398, 60, 255, 1),
(12831202, 936217, 1, 618, 2256, 4524.861, -4079.004, 934.093, 4.994, 0.6008729, -0.7993446, 60, 255, 1),
(12831203, 936217, 1, 618, 2256, 4506.569, -4029.748, 935.17, 1.295, 0.6031943, 0.7975943, 60, 255, 1),
(12831204, 936217, 1, 618, 2256, 4546.196, -4051.172, 937.021, 3.841, 0.9394743, -0.3426194, 60, 255, 1),
(12831205, 936217, 1, 618, 2256, 4555.01, -4260.886, 903.413, 0.57, 0.2811575, 0.9596617, 60, 255, 1),
(12831206, 936217, 1, 618, 2256, 4498.805, -4317.743, 899.213, 3.712, 0.9596044, -0.2813529, 60, 255, 1),
(12831207, 936217, 1, 618, 2256, 4442.796, -4373.358, 902.565, 0.933, 0.449763, 0.8931479, 60, 255, 1),
(12831208, 936217, 1, 618, 2256, 4407.51, -4425.388, 896.824, 3.092, 0.9996926, 0.0247938, 60, 255, 1),
(12831209, 936217, 1, 618, 2256, 4376.509, -4369.756, 897.553, 5.57, 0.3490833, -0.9370917, 60, 255, 1),
(12831210, 936217, 1, 618, 2256, 4346.866, -4408.716, 897.312, 0.764, 0.3727771, 0.9279209, 60, 255, 1),
(12831211, 936217, 1, 618, 2256, 4355.243, -4457.652, 898.602, 2.923, 0.9940331, 0.1090789, 60, 255, 1),
(12831212, 936217, 1, 618, 2256, 4408.593, -4514.026, 900.045, 2.409, 0.9336603, 0.3581599, 60, 255, 1),
(12831213, 936217, 1, 618, 2256, 4599.175, -4575.457, 886.455, 6.17, 0.0565624, -0.9983991, 60, 255, 1),
(12831214, 936217, 1, 618, 2256, 4630.055, -4612.167, 881.684, 5.868, 0.2061048, -0.9785299, 60, 255, 1),
(12831215, 936217, 1, 618, 2256, 4594.516, -4643.134, 881.648, 1.023, 0.4894858, 0.8720113, 60, 255, 1),
(12831216, 936217, 1, 618, 2256, 4569.697, -4685.503, 881.155, 3.907, 0.9276584, -0.3734299, 60, 255, 1),
(12831217, 936217, 1, 618, 2256, 4633.39, -4684.54, 883.283, 1.57, 0.7068252, 0.7073883, 60, 255, 1),
(12831218, 936217, 1, 618, 2256, 4588.557, -4733.312, 883.701, 2.382, 0.9287402, 0.3707313, 60, 255, 1);

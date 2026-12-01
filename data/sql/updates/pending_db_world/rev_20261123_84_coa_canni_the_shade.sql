-- Canni the Shade (502890), Shadowglen trainer: a night elf woman with the look and scythe set in game with World Edit,
-- scythe sheathed (the earlier hooded man was an inferred stand-in)
DELETE FROM `creature_template_model` WHERE `CreatureID` = 502890;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(502890, 0, 56, 1, 1);

DELETE FROM `creature_display_preset` WHERE `entry` = 502890;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502890, 56, 4, 1, 1, 16, 4, 5, 24, 2, 0, 65887, 0, 3564, 142426, 142424, 142428, 83951, 0, 136352, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 502890;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(502890, 1, 484324, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` = 9004116;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004116, 0, 0, 0, 0, 0, 0, '');

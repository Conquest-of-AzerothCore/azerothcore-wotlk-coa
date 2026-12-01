-- Exodite Telusaara (9300350): look and Sunkeeper's Reach set in game with World Edit, weapon sheathed
DELETE FROM `creature_display_preset` WHERE `entry` = 9300350 AND `display_id` = 16126;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(9300350, 16126, 11, 1, 1, 8, 5, 3, 3, 0, 0, 126827, 126828, 0, 126811, 0, 0, 143310, 0, 126821, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 9300350;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(9300350, 1, 106103, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` = 9004113;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004113, 0, 0, 0, 0, 0, 0, '');

-- Hydriel Featherflight (50341): look and Keeshan's Bow set in game with World Edit, bow drawn
DELETE FROM `creature_display_preset` WHERE `entry` = 50341 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50341, 55, 4, 0, 1, 0, 2, 8, 0, 1, 0, 83178, 83179, 83182, 83175, 83174, 83173, 83176, 83171, 83172, 83177, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 50341;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(50341, 1, 0, 0, 60727);

DELETE FROM `creature_addon` WHERE `guid` = 9004108;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004108, 0, 0, 0, 2, 0, 0, '');

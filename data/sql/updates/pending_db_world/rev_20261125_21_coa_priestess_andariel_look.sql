-- Priestess Andariel (82339): look and Ebonstone Staff from World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 82339 AND `display_id` = 50;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(82339, 50, 1, 1, 1, 1, 2, 4, 2, 0, 0, 0, 146148, 0, 144305, 144307, 0, 166155, 0, 11471, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 82339;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(82339, 1, 2559, 0, 0);

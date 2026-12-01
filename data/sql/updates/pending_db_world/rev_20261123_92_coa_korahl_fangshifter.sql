-- Ko'rahl Fangshifter (50343): look and Infester's Reach set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 50343 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50343, 55, 4, 0, 1, 9, 7, 2, 3, 1, 0, 79602, 67600, 0, 75712, 62462, 77582, 75711, 75652, 67597, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 50343;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(50343, 1, 107800, 35719, 0);

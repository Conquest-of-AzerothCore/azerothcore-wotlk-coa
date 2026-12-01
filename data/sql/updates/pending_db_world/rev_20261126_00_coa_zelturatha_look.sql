-- Zeltur'atha the Exile (602780): look and Haunting Blade set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 602780 AND `display_id` = 16126;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(602780, 16126, 11, 1, 1, 27, 3, 6, 0, 2, 0, 0, 146382, 0, 149070, 36038, 25522, 21267, 0, 157804, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 602780;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(602780, 1, 6641, 0, 0, 0);

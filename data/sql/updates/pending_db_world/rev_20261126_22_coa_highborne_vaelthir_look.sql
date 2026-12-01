-- Highborne Vaelthir (162930): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 162930 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162930, 55, 4, 0, 1, 10, 1, 0, 4, 3, 0, 0, 0, 0, 9397, 38212, 0, 20638, 20635, 61781, 0, 0);

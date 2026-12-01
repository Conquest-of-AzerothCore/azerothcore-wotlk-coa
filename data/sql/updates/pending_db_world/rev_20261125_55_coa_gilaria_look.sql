-- Gilaria Duskwalker (256299): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 256299 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256299, 56, 4, 1, 1, 15, 0, 3, 28, 9, 0, 0, 0, 0, 22021, 8590, 4208, 154532, 0, 0, 0, 0);

-- Vendariss Amberbloom (256290): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 256290 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256290, 56, 4, 1, 1, 5, 2, 1, 24, 0, 0, 0, 7265, 0, 20158, 0, 13184, 13330, 0, 0, 42873, 0);

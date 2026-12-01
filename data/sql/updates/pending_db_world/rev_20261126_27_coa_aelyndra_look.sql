-- Aelyndra (162868): look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 162868 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162868, 56, 4, 1, 1, 28, 6, 0, 19, 0, 0, 0, 0, 0, 9654, 0, 127693, 0, 0, 0, 0, 0);

-- Shayla Runewander (602911): updated look set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 602911 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(602911, 56, 4, 1, 1, 2, 7, 3, 6, 0, 0, 0, 146379, 0, 15532, 13209, 153821, 155950, 65576, 157682, 0, 64198);

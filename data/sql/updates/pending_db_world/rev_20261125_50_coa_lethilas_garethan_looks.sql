-- Lethilas Verdantheart (256292) and Garethan Carewind (256291): looks set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` IN (256291, 256292) AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256291, 55, 4, 0, 11, 1, 2, 0, 2, 0, 0, 0, 0, 0, 7064, 57018, 13298, 13330, 0, 0, 0, 0),
(256292, 55, 4, 0, 1, 5, 4, 4, 6, 2, 0, 0, 0, 0, 0, 4306, 152573, 0, 156714, 0, 0, 0);

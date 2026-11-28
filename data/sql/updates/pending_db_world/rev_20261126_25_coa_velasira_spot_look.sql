-- Velasira (162954): spot and look set in game with World Edit
UPDATE `creature` SET `position_x` = 9915.603, `position_y` = 832.264, `position_z` = 1316.669, `orientation` = 1.1511 WHERE `guid` = 9007733 AND `id` = 162954;

DELETE FROM `creature_display_preset` WHERE `entry` = 162954 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162954, 56, 4, 1, 1, 18, 4, 5, 19, 0, 0, 0, 0, 0, 40378, 0, 166028, 166027, 0, 144306, 0, 0);

-- Injured Sentinel (255175): bandaged Sentinel asleep on Taldren's bed (AscenSS 072426-180312); Sentinel plate legs and
-- boots, bloody and dirty bandage wraps, braids with green clasps. Skin and face are guesses (her face is hidden).
DELETE FROM `creature_display_preset` WHERE `entry` = 255175 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255175, 56, 4, 1, 1, 14, 1, 4, 7, 0, 0, 0, 0, 7482, 0, 0, 152485, 155134, 0, 0, 0, 0);

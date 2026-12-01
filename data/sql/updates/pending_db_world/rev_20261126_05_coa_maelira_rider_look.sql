-- Maelira Rider <Traveling Mount Merchant> (449168): night elf look set in game with World Edit
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 449168 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 449168 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(449168, 56, 4, 1, 1, 0, 0, 1, 5, 0, 0, 0, 0, 0, 5970, 4355, 11166, 7034, 13476, 4152, 0, 0);

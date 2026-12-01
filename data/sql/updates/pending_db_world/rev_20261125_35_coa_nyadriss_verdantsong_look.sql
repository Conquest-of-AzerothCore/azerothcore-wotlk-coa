-- Nyadriss Verdantsong (256302): look and Frosty Spell Stick set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 256302 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256302, 56, 4, 1, 11, 15, 2, 0, 4, 0, 0, 20710, 0, 0, 20707, 20697, 20705, 20698, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 256302;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(256302, 1, 503, 0, 0);

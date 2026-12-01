-- Lorekeeper Halea (255172): look and Out-of-Date Manual set in game with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 255172 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(255172, 56, 4, 1, 1, 19, 1, 7, 22, 0, 0, 0, 0, 0, 9698, 11402, 0, 0, 59547, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 255172;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(255172, 1, 0, 59547, 0);

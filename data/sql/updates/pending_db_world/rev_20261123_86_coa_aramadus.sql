-- Aramadus (502920), Shadowglen trainer: look set in game with World Edit, empty-handed (his earlier look was a
-- stand-in)
DELETE FROM `creature_display_preset` WHERE `entry` = 502920 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502920, 55, 4, 0, 1, 5, 8, 1, 9, 1, 0, 113320, 64337, 0, 138440, 67098, 152092, 67093, 0, 48388, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 502920;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(502920, 1, 0, 0, 0);

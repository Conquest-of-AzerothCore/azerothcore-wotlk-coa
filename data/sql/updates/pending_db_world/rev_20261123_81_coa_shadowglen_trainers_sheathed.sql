-- Flowzie the Fel-Touched (50344) and Aheravara (502780) carry their weapons sheathed, and Aheravara takes the look and
-- sword set in game with World Edit
DELETE FROM `creature_template_addon` WHERE `entry` IN (50344, 502780);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(50344, 0, 0, 0, 0, 0, 0, ''),
(502780, 0, 0, 0, 0, 0, 0, '');

DELETE FROM `creature_display_preset` WHERE `entry` = 502780 AND `display_id` = 16126;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502780, 16126, 11, 1, 1, 14, 2, 10, 19, 2, 0, 0, 0, 0, 34258, 0, 21221, 18802, 0, 157442, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 502780;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(502780, 1, 202424, 0, 0);

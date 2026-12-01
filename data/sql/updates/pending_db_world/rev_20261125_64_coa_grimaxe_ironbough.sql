-- Grimaxe Ironbough (4928): spot by the Dolanaar rune stone (Redthedeer footage), axe drawn, look and axe set in game
-- with World Edit
UPDATE `creature` SET `position_x` = 9866.105, `position_y` = 980.963, `position_z` = 1309.271, `orientation` = 3.6576, `Comment` = 'CoA Grimaxe Ironbough: by the Dolanaar rune stone (Redthedeer footage)' WHERE `guid` = 9007739 AND `id` = 4928;

DELETE FROM `creature_addon` WHERE `guid` = 9007739;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9007739, 0, 0, 0, 1, 0, 0, '');

DELETE FROM `creature_display_preset` WHERE `entry` = 4928 AND `display_id` = 53;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(4928, 53, 3, 0, 1, 2, 2, 3, 16, 4, 0, 0, 0, 45675, 0, 0, 7062, 7034, 0, 8195, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 4928;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(4928, 1, 4965, 0, 0, 0);

-- Baarelam of the Auchenai (50294): look and Soultwister's Scythe set in game with World Edit, kneeling
DELETE FROM `creature_display_preset` WHERE `entry` = 50294 AND `display_id` = 16125;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(50294, 16125, 11, 0, 1, 31, 7, 12, 2, 3, 0, 0, 36165, 0, 19574, 151638, 153325, 133278, 0, 158067, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 50294;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(50294, 1, 180164, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` = 9004110;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004110, 0, 0, 8, 1, 0, 0, '');

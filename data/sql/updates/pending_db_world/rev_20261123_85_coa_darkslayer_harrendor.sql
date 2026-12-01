-- Darkslayer Harrendor (503250), Shadowglen trainer: look, crossbow, facing, ready stance and sheath set in game with
-- World Edit (his earlier look was a stand-in)
UPDATE `creature` SET `orientation` = 4.7794 WHERE `guid` = 9004102 AND `id` = 503250;

DELETE FROM `creature_display_preset` WHERE `entry` = 503250 AND `display_id` = 49;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(503250, 49, 1, 0, 1, 1, 3, 5, 0, 4, 0, 65258, 136067, 147121, 136063, 86265, 136061, 136064, 0, 136060, 136065, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 503250;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(503250, 1, 0, 0, 182437);

DELETE FROM `creature_addon` WHERE `guid` = 9004102;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(9004102, 0, 0, 0, 0, 376, 0, '');

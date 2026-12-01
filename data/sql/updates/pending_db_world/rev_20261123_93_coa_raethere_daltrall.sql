-- Raethere Daltrall (502911): look, Sentinel's Greatblade and spot set in game with World Edit
UPDATE `creature` SET `position_x` = 10462.492, `position_y` = 826.364, `position_z` = 1380.938, `orientation` = 2.3038
WHERE `guid` = 9004118 AND `id` = 502911;

DELETE FROM `creature_display_preset` WHERE `entry` = 502911 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502911, 56, 4, 1, 1, 5, 3, 1, 3, 6, 0, 67143, 0, 7851, 67147, 67139, 67138, 67141, 67136, 67137, 67142, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 502911;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(502911, 1, 165632, 0, 0);

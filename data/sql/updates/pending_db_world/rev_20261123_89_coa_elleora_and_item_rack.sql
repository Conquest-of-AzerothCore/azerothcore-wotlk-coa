-- Elleora (502801), Shadowglen trainer: look, Bringer of Light and spot set in game with World Edit (her earlier look
-- was a stand-in), and the Eye-Catching Item Rack (1344803) beside her moved
UPDATE `creature` SET `position_x` = 10461.09, `position_y` = 794.553, `position_z` = 1346.755, `orientation` = 2.1938
WHERE `guid` = 9004106 AND `id` = 502801;
UPDATE `gameobject` SET `position_x` = 10465.799, `position_y` = 800.704, `position_z` = 1346.754, `orientation` = 2.1321,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.875297, `rotation3` = 0.483585
WHERE `guid` = 6941716 AND `id` = 1344803;

DELETE FROM `creature_display_preset` WHERE `entry` = 502801 AND `display_id` = 16126;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502801, 16126, 11, 1, 1, 5, 0, 9, 1, 0, 0, 145809, 67265, 148047, 67266, 67270, 67268, 67269, 67271, 67267, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 502801;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(502801, 1, 97299, 24331, 0);

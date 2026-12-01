-- Twilight Summoner (82338): one look from World Edit for all of them (the random hair/skin variety row is dropped)
DELETE FROM `creature_display_preset` WHERE `entry` = 82338 AND `display_id` = 50;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(82338, 50, 1, 1, 8, 1, 3, 4, 0, 0, 0, 0, 0, 148271, 148679, 10005, 152283, 156023, 0, 157538, 0, 0);
DELETE FROM `creature_display_preset_variety` WHERE `entry` = 82338;

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 82338;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(82338, 1, 2077334, 0, 118586);

-- Dusty Tome (515398) moved in game with World Edit
UPDATE `gameobject` SET `position_x` = 7177.819, `position_y` = -739.149, `position_z` = 94.992, `orientation` = 4.0242,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.904196, `rotation3` = 0.427119
WHERE `guid` = 6941401 AND `id` = 515398;

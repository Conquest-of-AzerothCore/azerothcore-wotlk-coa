-- Corinthia the Templar (602801): Dolanaar spot, night elf look and paired weapons set in game with World Edit
UPDATE `creature` SET `position_x` = 9879.021, `position_y` = 850.305, `position_z` = 1311.775, `orientation` = 2.3546 WHERE `guid` = 12142443 AND `id` = 602801;
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 602801 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 602801 AND `display_id` IN (50, 56);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(602801, 56, 4, 1, 1, 2, 7, 10, 4, 2, 0, 0, 146491, 0, 149077, 151240, 15550, 155361, 36213, 13373, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 602801;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(602801, 1, 415144, 415144, 0, 0);

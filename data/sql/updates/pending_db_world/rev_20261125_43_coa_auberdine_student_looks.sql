-- Unsettled Adventurer (256281), Neophyte Windbranch (256283) and Novice Esdareth (256391): looks set in game with World Edit
UPDATE `creature_template_model` SET `CreatureDisplayID` = 55 WHERE `CreatureID` = 256281 AND `Idx` = 0;
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 256283 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` IN (256281, 256283, 256391) AND `display_id` IN (55, 56);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256281, 55, 4, 0, 1, 15, 0, 0, 26, 0, 0, 0, 0, 0, 0, 79756, 143973, 0, 79761, 0, 0, 0),
(256283, 56, 4, 1, 1, 35, 0, 0, 15, 0, 0, 0, 0, 147279, 0, 0, 22147, 1979, 0, 21720, 0, 0),
(256391, 55, 4, 0, 1, 3, 0, 2, 18, 0, 0, 0, 10561, 7889, 9699, 11062, 24847, 10033, 11368, 0, 0, 0);

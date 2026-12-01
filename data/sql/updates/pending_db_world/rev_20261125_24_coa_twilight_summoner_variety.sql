-- Twilight Summoners (82338): mixed human and night elf, male and female, in the same World Edit outfit; each spawn
-- also varies skin, face and hair (ranges valid for both races; night elf face 5 is a blindfold and is left out)
DELETE FROM `creature_template_model` WHERE `CreatureID` = 82338;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(82338, 0, 50, 1, 1, 0),
(82338, 1, 49, 1, 1, 0),
(82338, 2, 56, 1, 1, 0),
(82338, 3, 55, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` = 82338 AND `display_id` IN (49, 50, 55, 56);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(82338, 50, 1, 1, 8, 1, 3, 4, 0, 0, 0, 0, 0, 148271, 148679, 10005, 152283, 156023, 0, 157538, 0, 0),
(82338, 49, 1, 0, 8, 1, 2, 3, 0, 1, 0, 0, 0, 148271, 148679, 10005, 152283, 156023, 0, 157538, 0, 0),
(82338, 56, 4, 1, 8, 2, 1, 2, 1, 0, 0, 0, 0, 148271, 148679, 10005, 152283, 156023, 0, 157538, 0, 0),
(82338, 55, 4, 0, 8, 2, 2, 3, 2, 1, 0, 0, 0, 148271, 148679, 10005, 152283, 156023, 0, 157538, 0, 0);

DELETE FROM `creature_display_preset_variety` WHERE `entry` = 82338;
INSERT INTO `creature_display_preset_variety` (`entry`, `gender`, `skins`, `faces`, `hair_styles`, `hair_colors`, `facial_hairs`) VALUES
(82338, 0, '0-7', '0-4 6-8', '0-6', '0-7', '0-4'),
(82338, 1, '0-7', '0-4 6-8', '0-6', '0-7', '0');

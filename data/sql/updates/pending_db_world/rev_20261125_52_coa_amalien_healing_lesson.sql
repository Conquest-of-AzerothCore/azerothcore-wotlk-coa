-- Taldren's healing lesson: every 60 seconds Novice Amalien (256293) casts Regrowth on the Injured Sentinel and
-- Archdruid Taldren (256294) answers with his two live lines (AscenSS 072426-180312), one after each attempt.
-- Taleia Featherroot (256289): look set in game with World Edit.
UPDATE `creature_template` SET `unit_class` = 2, `AIName` = 'SmartAI' WHERE `entry` = 256293;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 256294;

DELETE FROM `creature_text` WHERE `CreatureID` = 256294;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(256294, 0, 0, 'Again.', 12, 0, 100, 0, 0, 0, 0, 0, 'Archdruid Taldren Featherroot - after the first attempt'),
(256294, 1, 0, 'Not horrible, but not great. Take a breath and try again.', 12, 0, 100, 0, 0, 0, 0, 0, 'Archdruid Taldren Featherroot - after the second attempt');

DELETE FROM `smart_scripts` WHERE (`entryorguid` = 256294 AND `source_type` = 0) OR (`entryorguid` = 256293 AND `source_type` = 0) OR (`entryorguid` = 25629300 AND `source_type` = 9);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(256293, 0, 0, 0, 1, 0, 100, 0, 10000, 10000, 60000, 60000, 0, 0, 80, 25629300, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Novice Amalien - Out of Combat - Run Healing Lesson'),
(25629300, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 8936, 0, 0, 0, 0, 0, 10, 12142415, 255175, 0, 0, 0, 0, 0, 0, 'Novice Amalien - Healing Lesson - Cast Regrowth on Injured Sentinel'),
(25629300, 9, 1, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 10, 12140142, 256294, 0, 0, 0, 0, 0, 0, 'Novice Amalien - Healing Lesson - Archdruid Taldren Says Line 0'),
(25629300, 9, 2, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 0, 11, 8936, 0, 0, 0, 0, 0, 10, 12142415, 255175, 0, 0, 0, 0, 0, 0, 'Novice Amalien - Healing Lesson - Cast Regrowth on Injured Sentinel'),
(25629300, 9, 3, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 10, 12140142, 256294, 0, 0, 0, 0, 0, 0, 'Novice Amalien - Healing Lesson - Archdruid Taldren Says Line 1');

DELETE FROM `creature_display_preset` WHERE `entry` = 256289 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256289, 56, 4, 1, 1, 6, 3, 10, 27, 26, 0, 0, 0, 0, 32393, 5028, 7075, 2083, 13249, 0, 21952, 0);

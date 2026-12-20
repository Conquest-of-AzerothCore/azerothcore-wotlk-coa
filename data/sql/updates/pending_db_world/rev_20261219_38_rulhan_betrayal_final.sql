-- Rul'han's Plan (255039). Keep the original accept cast, kill objective and
-- clickable necklace. The hut scene and additional combat lines are reconstructed.
START TRANSACTION;

-- Three empty passages in cave 152963. Use the camp's existing equipment and AI.
DELETE FROM `creature` WHERE (`guid`, `id`) IN ((12826007, 255324), (12826008, 255323), (12826009, 255322));
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`,
 `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12826007, 255324, 0, 45, 5019, 1, -2131, -3254, 141.824, 2.30, 105, 0, 0),
(12826008, 255323, 0, 45, 45,   1, -2114, -3206, 154.336, 4.24, 105, 0, 0),
(12826009, 255322, 0, 45, 45,   1, -2179, -3178, 145.909, 4.73, 105, 0, 0);
UPDATE `creature` SET `spawntimesecs` = 150 WHERE `guid` = 12826005 AND `id` = 255320 AND `spawntimesecs` = 65;

DELETE FROM `creature_text` WHERE (`CreatureID`, `GroupID`, `ID`) IN ((449392, 0, 0), (255320, 2, 0), (255320, 3, 0));
INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(449392, 0, 0, 'Kill de High Shaman? Mon, ya just made me a necklace!', 12, 0, 100, 0, 'Rul''han - At the hut - Betrayal'),
(255320, 2, 0, 'How ya like dat burnin'' core now?', 12, 0, 100, 0, 'Rul''han - Combat - Core Power'),
(255320, 3, 0, 'Ya want de necklace? Come take it!', 12, 0, 100, 0, 'Rul''han - Combat - Challenge');

-- Invisible, non-selectable quest ender. The normal reward status is per player.
-- The item on the ground remains the only interaction target. Use the helper as
-- its timed owner so looting the boss cannot remove either early.
INSERT INTO `creature_template`
(`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags`, `type`, `flags_extra`, `AIName`) VALUES
(1842600, 'Rul''han''s Necklace', 1, 1, 35, 2, 1, 2000, 2000, 33555202, 10, 2, 'SmartAI')
ON DUPLICATE KEY UPDATE `entry` = IF(`name` = 'Rul''han''s Necklace' AND `AIName` = 'SmartAI', 1842600, NULL);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1842600 AND `Idx` = 0 AND `CreatureDisplayID` = 11686;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(1842600, 0, 11686, 1, 1);
DELETE FROM `creature_questender` WHERE `id` = 1842600 AND `quest` = 255039;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (1842600, 255039);
-- Style 1 for this single-purpose helper also sends the status reset after reward.
DELETE FROM `ascension_quest_marker_style` WHERE `CreatureEntry` = 1842600 AND `QuestId` = 0;
INSERT INTO `ascension_quest_marker_style` (`CreatureEntry`, `QuestId`, `Style`, `Priority`) VALUES (1842600, 0, 1, 0);

-- Start the walk only after the hex lands. Allow 1.6 seconds for the reveal
-- and 7.4 for a 16 yard walk through the doorway and down the ramp.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (-12826003, -12826005, 1842600);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-12826005, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Aggro - Reveal'),
(-12826005, 0, 1, 0, 0, 0, 100, 0, 0, 200, 4800, 6900, 0, 0, 11, 355586, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Lightning Bolt'),
(-12826005, 0, 2, 0, 0, 0, 100, 0, 5500, 7800, 13100, 15500, 0, 0, 11, 355588, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Lava Burst'),
(-12826005, 0, 3, 0, 0, 0, 100, 0, 3300, 5000, 10100, 11900, 0, 0, 11, 355587, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Earth Shock'),
(-12826005, 0, 4, 0, 2, 0, 100, 1, 0, 31, 0, 0, 0, 0, 11, 355589, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Low health - Healing Wave'),
(-12826005, 0, 5, 6, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 1842600, 3, 120000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Death - Drop the necklace'),
(-12826005, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Death - Last words'),
(-12826005, 0, 7, 0, 0, 0, 100, 1, 7000, 7000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Burning Core once'),
(-12826005, 0, 8, 0, 0, 0, 100, 1, 15500, 15500, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Combat - Challenge once'),
(-12826003, 0, 0, 0, 19, 0, 100, 0, 255039, 0, 0, 0, 0, 0, 11, 355594, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Accept Plan - Protective Spell?'),
(-12826003, 0, 1, 2, 31, 0, 100, 0, 355594, 0, 0, 0, 0, 0, 83, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Hex lands - Close hut interactions during departure'),
(-12826003, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1600, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Hex lands - Reveal betrayal'),
(-12826003, 0, 3, 4, 52, 0, 100, 0, 0, 449392, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - After reveal - Walk'),
(-12826003, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, -2087.58, -3707.7, 150.85, 0.43, 'Rul\'han - Walk out of the hut and down the ramp'),
(-12826003, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 7400, 15, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han - Leave before the hex expires - Return after 15 seconds'),
(1842600, 0, 0, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 50, 255041, 120, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rul\'han\'s Necklace - Summoned - Place the quest object for two minutes');

-- Replace the fixed 60-second drop from 355601. Keep the link to her last words.

COMMIT;

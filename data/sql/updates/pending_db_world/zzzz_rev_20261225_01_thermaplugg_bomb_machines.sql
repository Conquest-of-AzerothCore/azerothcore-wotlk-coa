-- Mekgineer Thermaplugg (7800), issue #16628. Live combat logs from 2026-07-25 to 2026-08-07 show the bomb machines
-- on every difficulty: the first lights about 7 s into the fight, one more every 20 s, and each lit one drops a
-- Walking Bomb (7915) every 20 s. Those logs hold no Knock Away and no bombs from Jackhammer.
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 7800 AND `source_type` = 0 AND `id` = 9001;
DELETE FROM `smart_scripts`
WHERE `entryorguid` = 7800 AND `source_type` = 0 AND `id` IN (3, 7, 8, 9002, 9010, 9011, 9012);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`,
    `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
    `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`,
    `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(7800, 0, 7, 0, 0, 0, 100, 0, 7000, 7000, 20000, 20000, 0, 0, 11, 11511, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Mekgineer Thermaplugg - In Combat - Cast Activate Bomb A'),
(7800, 0, 8, 0, 2, 0, 100, 1, 0, 20, 0, 0, 0, 0, 11, 11511, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Mekgineer Thermaplugg - Below 20% Health - Cast Activate Bomb A (No Repeat)');

-- A lit face drops a bomb on its next update and then every 20 s in SmartAI event phase 1.
-- Button presses and encounter resets clear the event phase and reset the timer immediately.
DELETE FROM `smart_scripts` WHERE `entryorguid` BETWEEN 142208 AND 142213 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`,
    `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
    `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`,
    `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(142208, 1, 0, 1, 8, 0, 100, 0, 11518, 0, 0, 0, 0, 0, 118, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 04 - On Spell Hit - Set GO State'),
(142208, 1, 1, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 04 - On Spell Hit - Set Phase Mask'),
(142208, 1, 2, 3, 38, 0, 100, 0, 1, 0, 0, 0, 0, 0, 118, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 04 - On Data Set - Set GO State'),
(142208, 1, 3, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 04 - On Data Set - Set Phase Mask'),
(142208, 1, 4, 0, 60, 1, 100, 0, 0, 0, 20000, 20000, 0, 0, 12, 7915, 6, 16000, 0, 0, 0, 8, 0, 0, 0, 0, -501.87, 655.21,
    -315.75, 2.62, 'Gnome Face 04 - On Update (Event Phase 1) - Summon Walking Bomb'),
(142208, 1, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 04 - On Spell Hit - Enable Bomb Timer'),
(142208, 1, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 04 - On Data Set - Reset Bomb Timer and Event Phase'),
(142209, 1, 0, 1, 8, 0, 100, 0, 11518, 0, 0, 0, 0, 0, 118, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 03 - On Spell Hit - Set GO State'),
(142209, 1, 1, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 03 - On Spell Hit - Set Phase Mask'),
(142209, 1, 2, 3, 38, 0, 100, 0, 1, 0, 0, 0, 0, 0, 118, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 03 - On Data Set - Set GO State'),
(142209, 1, 3, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 03 - On Data Set - Set Phase Mask'),
(142209, 1, 4, 0, 60, 1, 100, 0, 0, 0, 20000, 20000, 0, 0, 12, 7915, 6, 16000, 0, 0, 0, 8, 0, 0, 0, 0, -501.4, 683.53,
    -315.77, 3.55, 'Gnome Face 03 - On Update (Event Phase 1) - Summon Walking Bomb'),
(142209, 1, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 03 - On Spell Hit - Enable Bomb Timer'),
(142209, 1, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 03 - On Data Set - Reset Bomb Timer and Event Phase'),
(142210, 1, 0, 1, 8, 0, 100, 0, 11518, 0, 0, 0, 0, 0, 118, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 02 - On Spell Hit - Set GO State'),
(142210, 1, 1, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 02 - On Spell Hit - Set Phase Mask'),
(142210, 1, 2, 3, 38, 0, 100, 0, 1, 0, 0, 0, 0, 0, 118, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 02 - On Data Set - Set GO State'),
(142210, 1, 3, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 02 - On Data Set - Set Phase Mask'),
(142210, 1, 4, 0, 60, 1, 100, 0, 0, 0, 20000, 20000, 0, 0, 12, 7915, 6, 16000, 0, 0, 0, 8, 0, 0, 0, 0, -522.94, 701.96,
    -315.95, 4.48, 'Gnome Face 02 - On Update (Event Phase 1) - Summon Walking Bomb'),
(142210, 1, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 02 - On Spell Hit - Enable Bomb Timer'),
(142210, 1, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 02 - On Data Set - Reset Bomb Timer and Event Phase'),
(142211, 1, 0, 1, 8, 0, 100, 0, 11518, 0, 0, 0, 0, 0, 118, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 01 - On Spell Hit - Set GO State'),
(142211, 1, 1, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 01 - On Spell Hit - Set Phase Mask'),
(142211, 1, 2, 3, 38, 0, 100, 0, 1, 0, 0, 0, 0, 0, 118, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 01 - On Data Set - Set GO State'),
(142211, 1, 3, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 01 - On Data Set - Set Phase Mask'),
(142211, 1, 4, 0, 60, 1, 100, 0, 0, 0, 20000, 20000, 0, 0, 12, 7915, 6, 16000, 0, 0, 0, 8, 0, 0, 0, 0, -550.36, 695.84,
    -316.64, 5.29, 'Gnome Face 01 - On Update (Event Phase 1) - Summon Walking Bomb'),
(142211, 1, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 01 - On Spell Hit - Enable Bomb Timer'),
(142211, 1, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 01 - On Data Set - Reset Bomb Timer and Event Phase'),
(142212, 1, 0, 1, 8, 0, 100, 0, 11518, 0, 0, 0, 0, 0, 118, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 06 - On Spell Hit - Set GO State'),
(142212, 1, 1, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 06 - On Spell Hit - Set Phase Mask'),
(142212, 1, 2, 3, 38, 0, 100, 0, 1, 0, 0, 0, 0, 0, 118, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 06 - On Data Set - Set GO State'),
(142212, 1, 3, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 06 - On Data Set - Set Phase Mask'),
(142212, 1, 4, 0, 60, 1, 100, 0, 0, 0, 20000, 20000, 0, 0, 12, 7915, 6, 16000, 0, 0, 0, 8, 0, 0, 0, 0, -552.53, 645.29,
    -314.61, 1, 'Gnome Face 06 - On Update (Event Phase 1) - Summon Walking Bomb'),
(142212, 1, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 06 - On Spell Hit - Enable Bomb Timer'),
(142212, 1, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 06 - On Data Set - Reset Bomb Timer and Event Phase'),
(142213, 1, 0, 1, 8, 0, 100, 0, 11518, 0, 0, 0, 0, 0, 118, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 05 - On Spell Hit - Set GO State'),
(142213, 1, 1, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 05 - On Spell Hit - Set Phase Mask'),
(142213, 1, 2, 3, 38, 0, 100, 0, 1, 0, 0, 0, 0, 0, 118, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 05 - On Data Set - Set GO State'),
(142213, 1, 3, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 05 - On Data Set - Set Phase Mask'),
(142213, 1, 4, 0, 60, 1, 100, 0, 0, 0, 20000, 20000, 0, 0, 12, 7915, 6, 16000, 0, 0, 0, 8, 0, 0, 0, 0, -524.9, 638.13,
    -315.07, 1.79, 'Gnome Face 05 - On Update (Event Phase 1) - Summon Walking Bomb'),
(142213, 1, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 05 - On Spell Hit - Enable Bomb Timer'),
(142213, 1, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Gnome Face 05 - On Data Set - Reset Bomb Timer and Event Phase');

-- The bomb runs at a player and casts Kaboom! (2102784, on Heroic 2102785, on Mythic 2102786) within 5 yards, or at the
-- latest 8 s after it lands. It dies with the explosion; its body stays while the 15 s fire pool burns.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 7915 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`,
    `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
    `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`,
    `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(7915, 0, 0, 0, 60, 0, 100, 769, 0, 0, 0, 0, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Update - Move Fall'),
(7915, 0, 1, 2, 60, 0, 100, 1, 1500, 1500, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 100, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Update - Attack Start'),
(7915, 0, 2, 3, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 123, 1000000, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Update - Add Threat'),
(7915, 0, 3, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Update - Set Event Phase 1'),
(7915, 0, 4, 0, 9, 1, 100, 512, 0, 0, 2000, 2000, 0, 5, 11, 2102784, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - Within Range 0-5yd - Cast Kaboom! (Phase 1)'),
(7915, 0, 5, 0, 60, 1, 100, 512, 6500, 6500, 2000, 2000, 0, 0, 11, 2102784, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Update - Cast Kaboom! (Phase 1)'),
(7915, 0, 6, 9, 8, 1, 100, 512, 2102784, 0, 0, 0, 0, 0, 37, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Kaboom! (Normal) - Die (Phase 1)'),
(7915, 0, 7, 9, 8, 1, 100, 512, 2102785, 0, 0, 0, 0, 0, 37, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Kaboom! (Heroic) - Die (Phase 1)'),
(7915, 0, 8, 9, 8, 1, 100, 512, 2102786, 0, 0, 0, 0, 0, 37, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Kaboom! (Mythic) - Die (Phase 1)'),
(7915, 0, 9, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Walking Bomb - On Kaboom! - Set Event Phase 2');

-- Bomb health in the same logs: 683 on Normal, 5326 on Heroic (2026-07-31) and 3871 on Mythic (2026-08-07).
UPDATE `creature_template` SET `HealthModifier` = 0.9107 WHERE `entry` = 7915;
DELETE FROM `coa_dungeon_health` WHERE `map_id` = 90 AND `creature_entry` = 7915;
INSERT INTO `coa_dungeon_health` (`map_id`, `difficulty`, `creature_entry`, `max_health`, `evidence`, `source`) VALUES
(90, 1, 7915, 5326, 'source', 'Live Heroic combat log 2026-07-31; Walking Bomb'),
(90, 2, 7915, 3871, 'source', 'Live Mythic combat log 2026-08-07; Walking Bomb');

DELETE FROM `spell_script_names` WHERE `spell_id` = 11518 AND `ScriptName` = 'spell_gnomeregan_activate_bomb';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(11518, 'spell_gnomeregan_activate_bomb');

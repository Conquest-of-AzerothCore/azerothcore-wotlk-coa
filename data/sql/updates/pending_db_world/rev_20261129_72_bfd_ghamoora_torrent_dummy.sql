-- Ghamoo-ra (4887) channels Torrent (2102687) at his own dummy, Ghomoo-ra Dummy (300206), as on live. The name, type,
-- display 100003, health and mana modifiers and movement 998 come from the captured client cache (WDB, 2026-09-08);
-- faction 35 matches the friendly reaction of the dummy in the live combat logs.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`,
    `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `AIName`, `MovementType`, `HealthModifier`,
    `ManaModifier`, `movementId`, `RegenHealth`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(300206, 'Ghomoo-ra Dummy', '', 1, 1, 35, 0, 0, 1, 33554432, 2048, 10, 0, 'NullCreatureAI', 0, 1000, 1000, 998, 1, 0,
    '', 0)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `minlevel` = VALUES(`minlevel`),
    `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`),
    `rank` = VALUES(`rank`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`),
    `unit_flags2` = VALUES(`unit_flags2`),
    `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `AIName` = VALUES(`AIName`),
    `MovementType` = VALUES(`MovementType`), `HealthModifier` = VALUES(`HealthModifier`),
    `ManaModifier` = VALUES(`ManaModifier`), `movementId` = VALUES(`movementId`), `RegenHealth` = VALUES(`RegenHealth`),
    `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 300206;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(300206, 0, 100003, 1, 1, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 4887 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
    `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
    `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4887, 0, 0, 0, 0, 0, 100, 16, 3000, 6000, 7000, 12000, 0, 0, 11, 5568, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ghamoo-ra - In Combat - Cast Trample'),
(4887, 0, 9000, 0, 0, 0, 100, 0, 8000, 10000, 8000, 9000, 0, 0, 218, 975011, 0, 100, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
    0, 'Ghamoo-ra - Ascension kit - In Combat (first 8-10 s, then every 8-9 s) - Custom Cast ''Fierce Blow'' (200)'),
(4887, 0, 9010, 0, 0, 0, 100, 0, 3000, 5000, 20000, 22000, 0, 0, 218, 2102619, 2, 100, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
    0, 0,
    'Ghamoo-ra - Ascension kit - In Combat (first 3-5 s, then every 20-22 s) - Custom Cast ''Thunder Clap'' (100)'),
(4887, 0, 9011, 9012, 0, 0, 100, 0, 8000, 10000, 45000, 47000, 0, 0, 11, 5568, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
    0, 'Ghamoo-ra - Ascension kit - In Combat (first 8-10 s, then every 45-47 s) - Cast ''Trample'''),
(4887, 0, 9012, 9013, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 2102687, 1, 0, 0, 0, 0, 19, 300206, 100, 0, 0, 0, 0, 0, 0,
    'Ghamoo-ra - Ascension kit - Linked - Cast ''Torrent'' at Ghomoo-ra Dummy'),
(4887, 0, 9013, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 1, 24000, 24000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ghamoo-ra - Ascension kit - Linked - Create Timed Event'),
(4887, 0, 9014, 0, 59, 0, 100, 0, 1, 0, 0, 0, 0, 0, 11, 5568, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ghamoo-ra - Ascension kit - On Timed Event 1 - Cast ''Trample'''),
(4887, 0, 9015, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 300206, 8, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ghamoo-ra - On Aggro - Summon Ghomoo-ra Dummy'),
(4887, 0, 9016, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 9, 300206, 0, 200, 0, 0, 0, 0, 0,
    'Ghamoo-ra - On Evade - Despawn Ghomoo-ra Dummy'),
(4887, 0, 9017, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 9, 300206, 0, 200, 0, 0, 0, 0, 0,
    'Ghamoo-ra - On Death - Despawn Ghomoo-ra Dummy');

START TRANSACTION;

INSERT INTO `creature_template` (
    `entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`,
    `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`,
    `unit_flags2`, `type`, `lootid`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`,
    `RegenHealth`) VALUES
(110941, 'Fashionable Necromancer', NULL, 55, 55, 0, 21, 1, 1.14286, 20, 1, 1, 2000, 2000, 8,
    32768, 2048, 6, 110941, 367, 2067, 'SmartAI', 6.0, 8.0, 1)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`), `minlevel` = VALUES(`minlevel`),
    `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`),
    `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
    `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`),
    `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
    `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`),
    `ManaModifier` = VALUES(`ManaModifier`), `RegenHealth` = VALUES(`RegenHealth`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 110941;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(110941, 0, 11154, 1, 1, 0);

DELETE FROM `creature_loot_template` WHERE `Entry` = 110941 AND `Item` = 970000 AND `Reference` = 970000;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(110941, 970000, 970000, 27.69, 0, 1, 0, 1, 1, 'Fashionable Necromancer - Blackmarket recipes');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 110941 AND `source_type` = 0 AND `id` BETWEEN 0 AND 7;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(110941, 0, 0, 3, 0, 1, 100, 0, 0, 0, 2200, 2200, 0, 0, 11, 992972, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - In Combat - Cast \'Shadow Bolt\''),
(110941, 0, 1, 4, 0, 2, 100, 0, 2700, 2700, 2700, 2700, 0, 0, 11, 992972, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - In Combat - Cast \'Shadow Bolt\''),
(110941, 0, 2, 5, 0, 4, 100, 0, 2700, 2700, 2700, 2700, 0, 0, 11, 992973, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - In Combat - Cast \'Corruption\''),
(110941, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - In Combat - Set Event Phase 2'),
(110941, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - In Combat - Set Event Phase 3'),
(110941, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - In Combat - Set Event Phase 1'),
(110941, 0, 6, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - On Reset - Set Event Phase 1'),
(110941, 0, 7, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fashionable Necromancer - On Death - Say Line 0');

DELETE FROM `creature_text` WHERE `CreatureID` = 110941 AND `GroupID` = 0 AND `ID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
    `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(110941, 0, 0, 'The loom... slips from my grasp.', 14, 0, 100, 0, 0, 0, 0, 0, 'Fashionable Necromancer - On Death');

DELETE FROM `creature` WHERE `guid` = 12101164;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12101164, 110941, 0, 28, 0, 1, 1, 0, 1148.054, -2555.013, 60.060, 5.763894, 2700, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Fashionable Necromancer (High-Risk elite)');

COMMIT;

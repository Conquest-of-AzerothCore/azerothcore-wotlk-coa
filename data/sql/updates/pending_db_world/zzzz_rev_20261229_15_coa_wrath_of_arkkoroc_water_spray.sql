-- White water spray under The Wrath of Arkkoroc in the Temple of Arkkoran: a creature with the Water_State.m2 display
-- that cannot be selected or attacked
DELETE FROM `creature_model_info` WHERE `DisplayID` = 130275;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES
(130275, 0, 0, 2);

INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `BaseAttackTime`,
    `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `AIName`, `flags_extra`) VALUES
(9560100, 'Water Spray', 1, 1, 35, 2000, 2000, 1, 33555202, 10, 'NullCreatureAI', 66)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
    `faction` = VALUES(`faction`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `type` = VALUES(`type`), `AIName` = VALUES(`AIName`),
    `flags_extra` = VALUES(`flags_extra`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 9560100;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(9560100, 0, 130275, 0.7, 1);

DELETE FROM `creature` WHERE `guid` = 15390048;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
    `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(15390048, 9560100, 1, 1, 1, 0, 3875.6946, -7179.1396, 22.057053, 6.2160954, 60, 0, 0);

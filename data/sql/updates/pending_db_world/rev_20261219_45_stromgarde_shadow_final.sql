-- Can You Hear the Shadows? Reconstructed from a player's recollection.
-- Keep the personal death scene and visit credit. No kill objective or shared spawn.
START TRANSACTION;

INSERT INTO `creature_template`
(`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `type`, `flags_extra`, `AIName`) VALUES
(1843403, 'Shadow Elemental', 37, 37, 7, 1, 2000, 2000, 4, 64, 'SmartAI')
ON DUPLICATE KEY UPDATE `entry` = IF(`name` = 'Shadow Elemental' AND `AIName` = 'SmartAI', 1843403, NULL);

-- Use the shadow elemental display from 19206 without the dungeon creature's abilities.
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1843403 AND `Idx` = 0 AND `CreatureDisplayID` = 1130;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(1843403, 0, 1130, 1, 1);

-- Summon at Stephana's position. Flags 3 give each visitor their own attacker.
-- The elemental only targets its summoner, after a beat for the fall. Remove
-- it on death or after eight seconds outside combat if the visitor leaves.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (255382, 1843403);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255382, 0, 0, 1, 62, 0, 100, 0, 184341, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - On selection - Close the conversation'),
(255382, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 355654, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - Linked - Stephana Death Anim'),
(255382, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1843420, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - Linked - Credit the visitor and change the scene'),
(255382, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 1843403, 2, 8000, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stephana Fryth - After visit credit - Summon a personal shadow'),
(1843403, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadow Elemental - On summon - Do not seek nearby targets'),
(1843403, 0, 1, 0, 60, 0, 100, 1, 1300, 1300, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadow Elemental - After Stephana falls - Attack the visitor');

COMMIT;

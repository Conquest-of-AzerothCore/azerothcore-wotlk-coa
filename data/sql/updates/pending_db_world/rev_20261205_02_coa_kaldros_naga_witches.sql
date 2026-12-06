-- Kaldros Depthbreaker: three Naga Witches stand around the arena and cast Chain Lightning (700140) and Siren
-- Synapse (700142) while he is engaged; his crab (978083) is called on his right side and attacks the tank.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`,
  `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`,
  `unit_class`, `unit_flags`, `type`, `type_flags`, `AIName`, `HealthModifier`, `ManaModifier`, `ArmorModifier`,
  `ScriptName`, `VerifiedBuild`) VALUES
(978084, 'Naga Witch', '', 63, 63, 14, 0, 1, 1.14286, 40, 0, 2, 2000, 2000, 2, 0, 7, 0, '', 1, 1, 1,
  'npc_kaldros_witch_coa', 12340)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`),
  `DamageModifier` = VALUES(`DamageModifier`), `unit_class` = VALUES(`unit_class`), `type` = VALUES(`type`),
  `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 978084;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
  `VerifiedBuild`) VALUES
(978084, 0, 18392, 1, 1, 12340);

DELETE FROM `coa_world_boss_level` WHERE `entry` = 978084;
INSERT INTO `coa_world_boss_level` (`entry`, `difficulty`, `health`, `damage_pct`, `note`) VALUES
(978084, 0, 12000, 100, 'per player; Kaldros Naga Witch, designed');

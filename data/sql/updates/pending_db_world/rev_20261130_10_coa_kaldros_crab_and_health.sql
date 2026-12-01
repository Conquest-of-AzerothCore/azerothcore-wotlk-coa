-- Kaldros Depthbreaker: 11,385,000 health for a 31-player raid, so 367,258 per player in his map (10 to 40), the way
-- Setis and Soggoth count it; his heroic level keeps the ratio of his old rows (1.2732). The crab he calls helps him
-- with Carapace Crusher (700139), and the debuff of his Tidal Crash (700137) is Eroding Armor (700145), which a
-- dispel removes (coa_kaldros_dispellable_debuff).
DELETE FROM `coa_world_boss_level` WHERE `entry` = 978080;
INSERT INTO `coa_world_boss_level` (`entry`, `difficulty`, `health`, `damage_pct`, `note`) VALUES
(978080, 0, 367258, 100, 'per player; 11385k in a 31-player raid (video)'),
(978080, 2, 467583, 100, 'per player; the normal one times 1.2732');

INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`,
  `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`,
  `unit_class`, `unit_flags`, `type`, `type_flags`, `AIName`, `HealthModifier`, `ManaModifier`, `ArmorModifier`,
  `ScriptName`, `VerifiedBuild`) VALUES
(978083, 'Kaldros'' Crab', '', 63, 63, 14, 0, 1, 1.14286, 40, 0, 4, 2000, 2000, 1, 0, 1, 0, '', 1, 1, 1.3,
  'npc_kaldros_crab_coa', 12340)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`),
  `DamageModifier` = VALUES(`DamageModifier`), `type` = VALUES(`type`), `ScriptName` = VALUES(`ScriptName`);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 978083;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
  `VerifiedBuild`) VALUES
(978083, 0, 10922, 2, 1, 12340);

DELETE FROM `coa_world_boss_level` WHERE `entry` = 978083;
INSERT INTO `coa_world_boss_level` (`entry`, `difficulty`, `health`, `damage_pct`, `note`) VALUES
(978083, 0, 18000, 100, 'per player; Kaldros crab, designed');

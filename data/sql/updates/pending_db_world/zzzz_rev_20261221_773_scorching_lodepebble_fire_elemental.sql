-- #14462: Scorching Lodepebble 515253 (304210) summons the guardian 304210, which had no creature_template, so nothing
-- appeared. Name, type, family, display and modifiers: AscensionDB creature cache of 2026-09-04.
INSERT INTO `creature_template`
(`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`,
 `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`,
 `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `HealthModifier`,
 `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RegenHealth`, `flags_extra`) VALUES
(304210, 'Fire Elemental', 1, 1, 0, 35, 0, 1, 1.14286, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 0, 0, 382, 4, 1, 0.9, 1, 1,
 1, 1, 0)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `family` = VALUES(`family`), `type` = VALUES(`type`),
`type_flags` = VALUES(`type_flags`), `HealthModifier` = VALUES(`HealthModifier`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 304210;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(304210, 0, 5488, 1, 1);

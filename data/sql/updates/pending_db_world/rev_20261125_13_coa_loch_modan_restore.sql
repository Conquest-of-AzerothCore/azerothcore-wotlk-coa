-- CoA Loch Modan restore: the Brewin' Brothers at Brother's Tapworks, Efry Cogspark and Mirsinth's search for
-- Nylrisa, Crink's sunken dynamite, Lemma's supply run, the Dun Algaz outpost chains and the Thelsamar camp.
-- Sources and estimates: zone v3 build NOTES.md. Creature guids 12142000 and 12142100-12142129, gameobject
-- guids 12142100-12142120.

-- Templates: live names, subnames, types and health from the realm creature cache; levels and factions from
-- tooltips where seen.
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(991487, 0, 0, 0, 0, 0, 'Brother Bran', 'Brewin'' Brothers Co', NULL, 25566, 20, 20, 0, 55, 3, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(991489, 0, 0, 0, 0, 0, 'Brother Halin', 'Brewin'' Brothers Co', NULL, 0, 20, 20, 0, 55, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(991486, 0, 0, 0, 0, 0, 'Brother Morin', 'Brewin'' Brothers Co', NULL, 25562, 20, 20, 0, 55, 129, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(991488, 0, 0, 0, 0, 0, 'Brother Grimnor', 'Brewin'' Brothers Co', NULL, 25565, 20, 20, 0, 55, 129, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(991492, 0, 0, 0, 0, 0, 'Brother Grunir', 'Brewin'' Brothers Co', NULL, 25561, 20, 20, 0, 55, 129, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(254001, 0, 0, 0, 0, 0, 'Efry Cogspark', NULL, NULL, 52004, 10, 10, 0, 875, 3, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.225, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(254008, 0, 0, 0, 0, 0, 'Mirsinth the Exile', NULL, NULL, 52003, 10, 10, 0, 35, 3, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.96, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(354010, 0, 0, 0, 0, 0, 'Mirsinth''s Water Totem', NULL, NULL, 0, 1, 1, 0, 35, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.1, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(254007, 0, 0, 0, 0, 0, 'Nylrisa', 'Intelligent Automated Security Guardian', NULL, 0, 12, 12, 0, 72, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 2, 0, 2048, 0, 0, 9, 0, 254007, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 2.94, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(254009, 0, 0, 0, 0, 0, 'Nylrisa Drone', NULL, NULL, 0, 10, 10, 0, 72, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.4, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(41710, 0, 0, 0, 0, 0, 'Lemma Brasscog', 'Engineering Supplies', NULL, 0, 15, 15, 0, 55, 131, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.9792, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41712, 0, 0, 0, 0, 0, 'Klack Powderkeg', 'Fireworks Vendor', NULL, 0, 15, 15, 0, 55, 128, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.176, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41704, 0, 0, 0, 0, 0, 'Target Dummy', NULL, NULL, 0, 1, 1, 0, 7, 0, 1, 1.14286, 1, 1, 20, 1, 0, 1, 2000, 2000, 1, 1, 1, 131072, 2048, 0, 0, 10, 8, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 6.25, 1, 1, 1, 0, 0, 1, -26, 262144, 'npc_training_dummy', 0),
(41702, 0, 0, 0, 0, 0, 'Crink Whizzlegear', NULL, NULL, 0, 15, 15, 0, 55, 3, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.264, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41705, 0, 0, 0, 0, 0, 'Balgrun Heavyhand', 'Cooking Supplier', NULL, 0, 15, 15, 0, 55, 129, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.11328, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41708, 0, 0, 0, 0, 0, 'Thorgrim Kegbeard', NULL, NULL, 0, 15, 15, 0, 55, 128, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.02912, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41706, 0, 0, 0, 0, 0, 'Greta Emberstone', 'Cooking Trainer', NULL, 0, 15, 15, 0, 55, 81, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.152, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41711, 0, 0, 0, 0, 0, 'Torque Gearspin', NULL, NULL, 0, 15, 15, 0, 55, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.3824, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41713, 0, 0, 0, 0, 0, 'Whimsie Silvershot', NULL, NULL, 0, 15, 15, 0, 55, 1, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.264, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41703, 0, 0, 0, 0, 0, 'Trixi Sparkfuse', NULL, NULL, 0, 15, 15, 0, 55, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.12, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41707, 0, 0, 0, 0, 0, 'Yulgrum Emberstone', NULL, NULL, 0, 15, 15, 0, 55, 1, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.30144, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41709, 0, 0, 0, 0, 0, 'Bera Stonebrand', NULL, NULL, 0, 15, 15, 0, 55, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.072, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41694, 0, 0, 0, 0, 0, 'Mountaineer Thrak', NULL, NULL, 0, 30, 30, 0, 57, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 2.024, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(41695, 0, 0, 0, 0, 0, 'Mountaineer Brom', NULL, NULL, 0, 30, 30, 0, 57, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 2.024, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(41696, 0, 0, 0, 0, 0, 'Mountaineer Krag', NULL, NULL, 0, 30, 30, 0, 57, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 2.024, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(41697, 0, 0, 0, 0, 0, 'Mountaineer Durn', NULL, NULL, 0, 30, 30, 0, 57, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 2.024, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(41699, 0, 0, 0, 0, 0, 'Thelsamar Mountaineer', NULL, NULL, 0, 30, 30, 0, 57, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 2.024, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(449166, 0, 0, 0, 0, 0, 'Haldi Jer', 'Traveling Mount Merchant', NULL, 56, 10, 10, 0, 12, 129, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.225, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(255439, 0, 0, 0, 0, 0, 'Ithizz Wirefield', NULL, NULL, 19422, 15, 15, 0, 55, 3, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.264, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(41715, 0, 0, 0, 0, 0, 'Klenku Wirefield', NULL, NULL, 19422, 15, 15, 0, 55, 3, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.264, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(255440, 0, 0, 0, 0, 0, 'Unit AG-5', NULL, NULL, 0, 15, 15, 0, 55, 2, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.23872, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(255441, 0, 0, 0, 0, 0, 'Unit RH-7', NULL, NULL, 0, 15, 15, 0, 55, 2, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.23872, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(255443, 0, 0, 0, 0, 0, 'Unit RH-7', NULL, NULL, 0, 15, 15, 0, 55, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 134217728, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.23872, 1.1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(255442, 0, 0, 0, 0, 0, 'Cave Stalker Matriarch', NULL, NULL, 0, 22, 22, 0, 22, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 3, 1, 1, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 2.5, 1, 1, 1, 0, 0, 1, 0, 0, '', 0),
(255437, 0, 0, 0, 0, 0, 'Artificer Baaral', NULL, NULL, 0, 25, 25, 0, 1638, 3, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.024, 1, 1, 1, 0, 0, 1, 0, 2, '', 0),
(255438, 0, 0, 0, 0, 0, 'Zanlarin Runestar', NULL, NULL, 0, 25, 25, 0, 14, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 8, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 1.624, 3, 1, 1, 0, 0, 1, 0, 0, '', 0) ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` = VALUES(`difficulty_entry_2`), `difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` = VALUES(`KillCredit1`), `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` = VALUES(`subname`), `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`), `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`), `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`), `VehicleId` = VALUES(`VehicleId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`), `RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`), `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

UPDATE `creature_template` SET `npcflag` = `npcflag` | 3 WHERE `entry` = 5175;

-- Live displays missing from the client are rebuilt as presets on the plain race body.
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (991487, 991489, 991486, 991488, 991492, 254001, 254008, 354010, 254007, 254009, 41710, 41712, 41704, 41702, 41705, 41708, 41706, 41711, 41713, 41703, 41707, 41709, 41694, 41695, 41696, 41697, 41699, 449166, 255439, 41715, 255440, 255441, 255443, 255442, 255437, 255438);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(991487, 0, 53, 1, 1, 0),
(991489, 0, 53, 1, 1, 0),
(991486, 0, 53, 1, 1, 0),
(991488, 0, 53, 1, 1, 0),
(991492, 0, 53, 1, 1, 0),
(254001, 0, 254001, 1, 1, 0),
(254008, 0, 254002, 1, 1, 0),
(354010, 0, 30763, 1, 1, 0),
(254007, 0, 31664, 1, 1, 0),
(254009, 0, 15200, 1, 1, 0),
(41710, 0, 1564, 1, 1, 0),
(41712, 0, 1563, 1, 1, 0),
(41704, 0, 200003, 1, 1, 0),
(41702, 0, 1563, 1, 1, 0),
(41705, 0, 53, 1, 1, 0),
(41708, 0, 53, 1, 1, 0),
(41706, 0, 54, 1, 1, 0),
(41711, 0, 1563, 1, 1, 0),
(41713, 0, 1564, 1, 1, 0),
(41703, 0, 1564, 1, 1, 0),
(41707, 0, 53, 1, 1, 0),
(41709, 0, 2049, 1, 1, 0),
(41694, 0, 1782, 1, 1, 0),
(41695, 0, 1779, 1, 1, 0),
(41696, 0, 1892, 1, 1, 0),
(41697, 0, 1782, 1, 1, 0),
(41699, 0, 1782, 1, 1, 0),
(449166, 0, 53, 1, 1, 0),
(255439, 0, 1563, 1, 1, 0),
(41715, 0, 1564, 1, 1, 0),
(255440, 0, 6888, 1, 1, 0),
(255441, 0, 14379, 1, 1, 0),
(255443, 0, 14379, 1, 1, 0),
(255442, 0, 959, 1, 1, 0),
(255437, 0, 16125, 1, 1, 0),
(255438, 0, 15476, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (991487, 991489, 991486, 991488, 991492, 41710, 41712, 41702, 41705, 41708, 41706, 41711, 41713, 41703, 41707, 449166, 255439, 41715, 255437, 255438);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(991487, 53, 3, 0, 1, 1, 0, 3, 4, 6, 0, 0, 0, 0, 66159, 11062, 66169, 66154, 0, 0, 0, 0),
(991489, 53, 3, 0, 1, 3, 0, 1, 2, 6, 0, 0, 0, 164110, 0, 11062, 13139, 6663, 0, 0, 0, 0),
(991486, 53, 3, 0, 1, 1, 3, 4, 1, 2, 0, 40187, 0, 0, 40065, 0, 40073, 44500, 0, 0, 0, 0),
(991488, 53, 3, 0, 1, 3, 6, 0, 5, 4, 0, 0, 0, 0, 142376, 142374, 142378, 142375, 0, 142377, 0, 0),
(991492, 53, 3, 0, 1, 2, 3, 1, 7, 8, 0, 0, 0, 0, 66156, 11062, 66166, 66151, 0, 0, 0, 0),
(41710, 1564, 7, 1, 1, 3, 2, 1, 20, 0, 0, 36881, 0, 0, 147640, 150684, 152303, 143971, 0, 156947, 0, 0),
(41712, 1563, 7, 0, 1, 2, 3, 5, 20, 2, 0, 15166, 0, 7060, 6805, 0, 13190, 6663, 0, 478, 0, 0),
(41702, 1563, 7, 0, 1, 1, 2, 4, 20, 3, 0, 10195, 0, 7889, 147659, 0, 152688, 154642, 0, 9925, 0, 0),
(41705, 53, 3, 0, 1, 4, 2, 2, 1, 2, 0, 0, 0, 0, 66198, 0, 66203, 66193, 66208, 0, 0, 78206),
(41708, 53, 3, 0, 1, 1, 4, 6, 15, 1, 0, 0, 0, 5258, 0, 6635, 4208, 11071, 0, 0, 0, 78206),
(41706, 54, 3, 1, 1, 1, 2, 5, 3, 0, 0, 52113, 0, 590, 78248, 0, 13184, 541, 0, 0, 0, 0),
(41711, 1563, 7, 0, 1, 2, 2, 4, 20, 3, 0, 142397, 0, 0, 142400, 142398, 142402, 142399, 0, 142401, 0, 0),
(41713, 1564, 7, 1, 1, 1, 3, 3, 15, 1, 0, 0, 5424, 0, 5977, 0, 22007, 2083, 0, 0, 0, 0),
(41703, 1564, 7, 1, 1, 2, 2, 6, 8, 3, 0, 142365, 0, 0, 142368, 142366, 142370, 142367, 0, 142369, 0, 0),
(41707, 53, 3, 0, 1, 5, 4, 8, 15, 9, 0, 0, 0, 0, 142384, 142382, 142386, 142383, 0, 142385, 0, 0),
(449166, 53, 3, 0, 1, 2, 3, 2, 4, 10, 0, 81961, 0, 0, 142809, 142807, 142811, 2353, 0, 0, 0, 0),
(255439, 1563, 7, 0, 1, 1, 0, 7, 14, 1, 0, 17398, 0, 0, 8233, 0, 0, 11071, 4363, 0, 0, 0),
(41715, 1564, 7, 1, 1, 12, 0, 2, 1, 0, 0, 0, 0, 0, 8233, 0, 0, 11072, 0, 0, 0, 0),
(255437, 16125, 11, 0, 1, 8, 2, 3, 18, 1, 0, 15163, 11079, 0, 5980, 9472, 9413, 0, 0, 0, 0, 0),
(255438, 15476, 10, 0, 8, 1, 3, 5, 0, 0, 0, 0, 2178, 0, 41078, 30373, 0, 23476, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (991488, 991492, 41702, 41705, 41711, 41713, 255438);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(991488, 1, 18044, 0, 0, 0),
(991492, 1, 18044, 0, 0, 0),
(41702, 1, 11855, 0, 0, 0),
(41705, 1, 2029, 0, 0, 0),
(41711, 1, 11855, 0, 0, 0),
(41713, 1, 0, 0, 2904, 0),
(255438, 1, 94833, 0, 0, 0);

DELETE FROM `creature_default_trainer` WHERE `CreatureId` = 41706;
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(41706, 77);

-- Nylrisa's Components (creature cache quest item); Demolition Tech from the two dam Sappers.
DELETE FROM `creature_loot_template` WHERE (`Entry` = 254007) OR (`Entry` = 1222 AND `Item` = 955000);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(254007, 254004, 0, 100, 1, 1, 0, 1, 1, 'Nylrisa - Nylrisa''s Components'),
(1222, 955000, 0, 100, 1, 1, 0, 1, 1, 'Dark Iron Sapper - Demolition Tech');
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 254007;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(254007, 0, 254004, 0);

-- Spawns: SuperTrack points where they exist; the rest are estimates for an in-game check.
DELETE FROM `creature` WHERE `guid` = 12142000 OR `guid` BETWEEN 12142100 AND 12142129;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142000, 991487, 0, 38, 38, 1, 1, 0, -5255.93, -4115.9, 336.6, 3.68, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Bran (Tapworks landing, seated at the chair)'),
(12142100, 991489, 0, 38, 38, 1, 1, 0, -5281.8, -4130, 333.938, 1.15, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Halin (asleep by the outhouse)'),
(12142101, 991486, 0, 38, 38, 1, 1, 0, -5263.6, -4134.6, 331.954, 2.67, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Morin (Tapworks, by the cookpot)'),
(12142102, 991488, 0, 38, 38, 1, 1, 1, -5267, -4128.4, 331.955, 4.71, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Grimnor (Tapworks, keg wall)'),
(12142103, 991492, 0, 38, 38, 1, 1, 1, -5251.8, -4137.2, 331.952, 3.14, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Grunir (Tapworks, barrel shelves)'),
(12142104, 254001, 0, 38, 144, 1, 1, 0, -5386.74, -2967.28, 322.26, 1.76, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Efry Cogspark (Stoutlager Inn, candelabra table chair)'),
(12142105, 254008, 0, 38, 556, 1, 1, 0, -5659.3, -3287, 299.656, 5.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Mirsinth the Exile (The Loch shore)'),
(12142106, 354010, 0, 38, 556, 1, 1, 0, -5657.6, -3289.2, 298.606, 5.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Mirsinth''s Water Totem'),
(12142107, 254007, 0, 38, 142, 1, 1, 0, -5718.93, -4031.5, 366.138, 1, 120, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Nylrisa (Ironband''s Excavation Site)'),
(12142108, 254009, 0, 38, 142, 1, 1, 0, -5715.2, -4028.6, 366.215, 0.4, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Nylrisa Drone'),
(12142109, 254009, 0, 38, 142, 1, 1, 0, -5722.6, -4034.9, 367.714, 1.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Nylrisa Drone'),
(12142110, 254009, 0, 38, 142, 1, 1, 0, -5721.3, -4026.8, 365.809, 3.3, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Nylrisa Drone'),
(12142111, 41710, 0, 38, 144, 1, 1, 0, -5223, -3103.6, 302.019, 4.71, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Lemma Brasscog (behind the camp pavilion counter)'),
(12142112, 41712, 0, 38, 144, 1, 1, 0, -5226, -3112.4, 301.865, 0.3, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Klack Powderkeg (camp powder kegs)'),
(12142115, 41704, 0, 38, 144, 1, 1, 0, -5250, -3116.9, 301.273, 5.83, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Target Dummy (camp shooting stand)'),
(12142116, 41704, 0, 38, 144, 1, 1, 0, -5250, -3120.3, 301.096, 6.2, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Target Dummy (camp shooting range)'),
(12142117, 41702, 0, 38, 144, 1, 1, 1, -5265.5, -3178.8, 303.278, 3.14, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Crink Whizzlegear (fishing quay)'),
(12142119, 41705, 0, 38, 144, 1, 1, 1, -5354, -3150.4, 303.376, 3.8, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Balgrun Heavyhand (shore hut firewood)'),
(12142120, 41708, 0, 38, 144, 1, 1, 0, -5363, -3147.3, 304.002, 5.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Thorgrim Kegbeard (shore hut porch)'),
(12142121, 41706, 0, 38, 144, 1, 1, 0, -5359.6, -3154.9, 303.385, 4.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Greta Emberstone (shore hut table)'),
(12142123, 449166, 0, 38, 924, 1, 1, 0, -5826, -2646, 311.373, 2.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Haldi Jer (Valley of Kings, south tower)'),
(12142124, 255439, 0, 11, 836, 1, 1, 0, -4438.3, -2724.22, 269.973, 1, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Ithizz Wirefield (Dun Algaz Gnomehut)'),
(12142125, 41715, 0, 11, 836, 1, 1, 0, -4436, -2725.6, 269.973, 1, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Klenku Wirefield (Dun Algaz Gnomehut)'),
(12142126, 255440, 0, 11, 836, 1, 1, 0, -4427, -2709.5, 268.11, 3.6, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Unit AG-5 (Dun Algaz platform)'),
(12142127, 255441, 0, 11, 836, 1, 1, 0, -3839.27, -2342.69, 44.064, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Unit RH-7 (Thelgen Rock cave)'),
(12142128, 255437, 0, 11, 150, 1, 1, 0, -3812.25, -824.19, 9.667, 2.44346, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Artificer Baaral (Deepwater Tavern, seated)'),
(12142129, 255438, 0, 11, 150, 1, 16, 1, -3723.04, -616.655, 5.472, 0, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Zanlarin Runestar (Menethil docks, phase 16)');

DELETE FROM `creature_addon` WHERE `guid` IN (12142000, 12142100, 12142104, 12142128);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12142000, 0, 0, 5, 1, 0, 0, ''),
(12142100, 0, 0, 8, 1, 0, 0, '55474'),
(12142104, 0, 0, 5, 1, 0, 0, ''),
(12142128, 0, 0, 5, 1, 0, 0, '');

DELETE FROM `creature_formations` WHERE `leaderGUID` = 12142107 OR `memberGUID` IN (12142107, 12142108, 12142109, 12142110);
INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`) VALUES
(12142107, 12142107, 0, 0, 3, 0, 0),
(12142107, 12142108, 0, 0, 3, 0, 0);

-- Gossip (realm npc cache texts).
DELETE FROM `npc_text` WHERE `ID` IN (25561, 25562, 25565, 25566, 52003, 52004, 19422, 56);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `text1_0`, `text1_1`, `BroadcastTextID1`, `lang1`, `Probability1`, `em1_0`, `text2_0`, `text2_1`, `BroadcastTextID2`, `lang2`, `Probability2`, `em2_0`, `text3_0`, `text3_1`, `BroadcastTextID3`, `lang3`, `Probability3`, `em3_0`, `VerifiedBuild`) VALUES
(25561, 'Now, listen here. You could buy from my brothers, yeah. They''ll sell ya some beer. But let me ask you this: Wouldn''t you rather buy from the eldest dwarf who actually knows the business? Who’s been perfecting the craft for decades?$B$BMy brew? It’s a sure thing. No gimmicks, no frills. Just straight-up, top-tier beer that''ll make you feel like you''re drinking in the halls of a king.$B$BTrust me, you want the brew with experience. And that''s mine.', 'Now, listen here. You could buy from my brothers, yeah. They''ll sell ya some beer. But let me ask you this: Wouldn''t you rather buy from the eldest dwarf who actually knows the business? Who’s been perfecting the craft for decades?$B$BMy brew? It’s a sure thing. No gimmicks, no frills. Just straight-up, top-tier beer that''ll make you feel like you''re drinking in the halls of a king.$B$BTrust me, you want the brew with experience. And that''s mine.', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0),
(25562, 'Oh, ye got to try this!$B$BYe see, I''ve been working on this for weeks! This... this is going to change EVERYTHING! I can already tell—it’s the best beer you’ve ever tasted.$B$BI mean, sure, it smells a little... um... different, but that’s just the special ingredients I’ve been experimenting with! This is cutting-edge brewing, something no one''s ever seen before. It''s got hints of... uh... mystery! And a finish that''s undeniably unique.$B$BTrust me, in a few years, you’ll be saying, ‘I remember when that lad, Morin’s beer, was just a tiny little secret.’ And you’ll be right! I’m the next big thing. Go ahead, take a sip... I promise you’ll feel it!', 'Oh, ye got to try this!$B$BYe see, I''ve been working on this for weeks! This... this is going to change EVERYTHING! I can already tell—it’s the best beer you’ve ever tasted.$B$BI mean, sure, it smells a little... um... different, but that’s just the special ingredients I’ve been experimenting with! This is cutting-edge brewing, something no one''s ever seen before. It''s got hints of... uh... mystery! And a finish that''s undeniably unique.$B$BTrust me, in a few years, you’ll be saying, ‘I remember when that lad, Morin’s beer, was just a tiny little secret.’ And you’ll be right! I’m the next big thing. Go ahead, take a sip... I promise you’ll feel it!', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0),
(25565, 'Listen here. I ain''t gonna waste yer time with fancy talk or sugarcoat nothin’. This beer? It’s strong. It’s bold. It’s got a bite to it.$B$BSure, it might smell like Halin''s armpits after a week of hard brewin'', but that''s just... the essence of a good drink. If ye can’t handle the scent, then ye don’t deserve the taste.$B$BYe want the soft, sweet stuff that smells like flowers and dreams? Go bother one of my brothers.$B$BBut if yer lookin’ for somethin'' that’ll put some hair on yer tongue and remind ye yer still alive, then this? This is yer beer. Don’t be weak. Drink up.', 'Listen here. I ain''t gonna waste yer time with fancy talk or sugarcoat nothin’. This beer? It’s strong. It’s bold. It’s got a bite to it.$B$BSure, it might smell like Halin''s armpits after a week of hard brewin'', but that''s just... the essence of a good drink. If ye can’t handle the scent, then ye don’t deserve the taste.$B$BYe want the soft, sweet stuff that smells like flowers and dreams? Go bother one of my brothers.$B$BBut if yer lookin’ for somethin'' that’ll put some hair on yer tongue and remind ye yer still alive, then this? This is yer beer. Don’t be weak. Drink up.', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0),
(25566, 'Oi, ye there! I know, I know—the beer’s not quite ready to sell yet, but don’t go wanderin’ off just yet! Come in, have a seat, and let me give ye a taste of what’s brewin’.$B$BIt might not be on tap yet, but I’ve got some fine samples to whet yer whistle. Me and me brothers brew it right—when our finest batch is ready, it''ll be worth the wait, I promise ye that!$B$BNo need to rush off—come in, relax, and see what a real dwarven brewery feels like!', 'Oi, ye there! I know, I know—the beer’s not quite ready to sell yet, but don’t go wanderin’ off just yet! Come in, have a seat, and let me give ye a taste of what’s brewin’.$B$BIt might not be on tap yet, but I’ve got some fine samples to whet yer whistle. Me and me brothers brew it right—when our finest batch is ready, it''ll be worth the wait, I promise ye that!$B$BNo need to rush off—come in, relax, and see what a real dwarven brewery feels like!', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0),
(52003, 'Old Mirsinth never seen lake this huge. Grass so green. Cold has beauty to it, yes, but not only beauty. She has lived so long yet seen so little...', 'Old Mirsinth never seen lake this huge. Grass so green. Cold has beauty to it, yes, but not only beauty. She has lived so long yet seen so little...', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0),
(52004, 'Put this here and that there and...hmm...oh, hi there!', 'Put this here and that there and...hmm...oh, hi there!', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0),
(19422, 'Welcome to Dun Algaz! Hope you''re not afraid of heights - we''re buildin'' at quite the elevation here.', 'Welcome to Dun Algaz! Hope you''re not afraid of heights - we''re buildin'' at quite the elevation here.', 0, 0, 1, 0, 'Engineering at altitude presents unique challenges. The air''s thinner, the winds are stronger, and the coffee freezes faster.', 'Engineering at altitude presents unique challenges. The air''s thinner, the winds are stronger, and the coffee freezes faster.', 0, 0, 1, 0, 'What brings you up to our little mountain outpost? Business or just passing through?', 'What brings you up to our little mountain outpost? Business or just passing through?', 0, 0, 1, 0, 'This whole installation is a marvel of structural engineering, if I do say so myself.', 'This whole installation is a marvel of structural engineering, if I do say so myself.', 0, 0, 1, 0, 0),
(56, 'Greetings $N! I have traveled from the great city of Ironforge to offer my collection of mounts to aspiring Heroes such as yourself. I believe I have some mounts that will suit you well.', 'Greetings $N! I have traveled from the great city of Ironforge to offer my collection of mounts to aspiring Heroes such as yourself. I believe I have some mounts that will suit you well.', 0, 0, 1, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, '', '', 0, 0, 0, 0, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (25561, 25562, 25565, 25566, 52003, 52004, 19422, 56);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(25561, 25561),
(25562, 25562),
(25565, 25565),
(25566, 25566),
(52003, 52003),
(52004, 52004),
(19422, 19422),
(56, 56);

-- The vendor brothers use Durnar's sample option; Haldi Jer's option text is from video.
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (25561, 25562, 25565, 56);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`) VALUES
(25561, 0, 1, 'I''d like a sample, please.', 0, 3, 128, 0, 0, 0, 0, '', 0),
(25562, 0, 1, 'I''d like a sample, please.', 0, 3, 128, 0, 0, 0, 0, '', 0),
(25565, 0, 1, 'I''d like a sample, please.', 0, 3, 128, 0, 0, 0, 0, '', 0),
(56, 0, 1, 'I would like to buy from you.', 0, 3, 128, 0, 0, 0, 0, '', 0);

-- Vendors: realm vendor lists where known; Lemma and Klack carry stock lists of their trade.
DELETE FROM `npc_vendor` WHERE `entry` IN (991486, 991488, 991492, 41705, 41708, 449166, 41712, 41710);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(991486, 0, 772593, 0, 0, 0, 0),
(991488, 0, 772595, 0, 0, 0, 0),
(991492, 0, 772724, 0, 0, 0, 0),
(41705, 0, 2692, 0, 0, 0, 0),
(41705, 0, 3713, 0, 0, 0, 0),
(41708, 0, 772061, 0, 0, 0, 0),
(41708, 0, 772062, 0, 0, 0, 0),
(41708, 0, 772063, 0, 0, 0, 0),
(41708, 0, 772064, 0, 0, 0, 0),
(41708, 0, 772065, 0, 0, 0, 0),
(41708, 0, 772066, 0, 0, 0, 0),
(41708, 0, 772067, 0, 0, 0, 0),
(41708, 0, 772068, 0, 0, 0, 0),
(41708, 0, 772069, 0, 0, 0, 0),
(41708, 0, 772070, 0, 0, 0, 0),
(41708, 0, 772071, 0, 0, 0, 0),
(41708, 0, 772072, 0, 0, 0, 0),
(41708, 0, 772073, 0, 0, 0, 0),
(41708, 0, 772074, 0, 0, 0, 0),
(41708, 0, 772075, 0, 0, 0, 0),
(41708, 0, 772076, 0, 0, 0, 0),
(449166, 0, 13326, 0, 0, 0, 0),
(449166, 0, 13327, 0, 0, 0, 0),
(449166, 0, 13328, 0, 0, 0, 0),
(449166, 0, 13329, 0, 0, 0, 0),
(41712, 0, 5740, 0, 0, 0, 0),
(41712, 0, 8624, 0, 0, 0, 0),
(41712, 0, 8625, 0, 0, 0, 0),
(41712, 0, 8626, 0, 0, 0, 0),
(41712, 0, 9312, 0, 0, 0, 0),
(41712, 0, 9313, 0, 0, 0, 0),
(41712, 0, 9314, 0, 0, 0, 0),
(41712, 0, 9315, 0, 0, 0, 0),
(41712, 0, 9317, 0, 0, 0, 0),
(41712, 0, 9318, 0, 0, 0, 0),
(41710, 0, 2880, 0, 0, 0, 0),
(41710, 0, 2901, 0, 0, 0, 0),
(41710, 0, 3466, 0, 0, 0, 0),
(41710, 0, 4357, 3, 10800, 0, 0),
(41710, 0, 4361, 2, 10800, 0, 0),
(41710, 0, 4363, 2, 10800, 0, 0),
(41710, 0, 4364, 3, 10800, 0, 0),
(41710, 0, 4371, 2, 10800, 0, 0),
(41710, 0, 4382, 1, 10800, 0, 0),
(41710, 0, 4389, 1, 9000, 0, 0),
(41710, 0, 4399, 0, 0, 0, 0),
(41710, 0, 4400, 0, 0, 0, 0),
(41710, 0, 4404, 1, 10800, 0, 0),
(41710, 0, 5956, 0, 0, 0, 0),
(41710, 0, 10647, 0, 0, 0, 0),
(41710, 0, 10648, 0, 0, 0, 0),
(41710, 0, 39684, 0, 0, 0, 0),
(41710, 0, 40533, 0, 0, 0, 0);

-- Grunir's Marvelous Malt (realm item cache 772723; local 772723 is the Dun Kazad Dark Ale).
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `stackable`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `bonding`, `description`, `Material`, `RequiredDisenchantSkill`, `VerifiedBuild`) VALUES
(772724, 0, 5, -1, 'Grunir''s Marvelous Malt', 14185, 1, 0, 0, 1, 1500, 250, 0, -1, -1, 1, 10, 20, 355120, 0, -1, 0, 59, 1000, 0, 'Surprisingly frothy!', 3, -1, 0) ON DUPLICATE KEY UPDATE `class` = VALUES(`class`), `subclass` = VALUES(`subclass`), `SoundOverrideSubclass` = VALUES(`SoundOverrideSubclass`), `name` = VALUES(`name`), `displayid` = VALUES(`displayid`), `Quality` = VALUES(`Quality`), `Flags` = VALUES(`Flags`), `FlagsExtra` = VALUES(`FlagsExtra`), `BuyCount` = VALUES(`BuyCount`), `BuyPrice` = VALUES(`BuyPrice`), `SellPrice` = VALUES(`SellPrice`), `InventoryType` = VALUES(`InventoryType`), `AllowableClass` = VALUES(`AllowableClass`), `AllowableRace` = VALUES(`AllowableRace`), `ItemLevel` = VALUES(`ItemLevel`), `RequiredLevel` = VALUES(`RequiredLevel`), `stackable` = VALUES(`stackable`), `spellid_1` = VALUES(`spellid_1`), `spelltrigger_1` = VALUES(`spelltrigger_1`), `spellcharges_1` = VALUES(`spellcharges_1`), `spellcooldown_1` = VALUES(`spellcooldown_1`), `spellcategory_1` = VALUES(`spellcategory_1`), `spellcategorycooldown_1` = VALUES(`spellcategorycooldown_1`), `bonding` = VALUES(`bonding`), `description` = VALUES(`description`), `Material` = VALUES(`Material`), `RequiredDisenchantSkill` = VALUES(`RequiredDisenchantSkill`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

-- Objects (realm gameobject cache).
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(254000, 3, 334, 'Ectoplasm Cannister', '', '', '', 1, 43, 254000, 0, 1, 0, 0, 0, 0, 254006, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(10004, 3, 1058036, 'Dynamite Casing', '', 'Looting', '', 1, 259, 109044, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`), `Data5` = VALUES(`Data5`), `Data6` = VALUES(`Data6`), `Data7` = VALUES(`Data7`), `Data8` = VALUES(`Data8`), `Data9` = VALUES(`Data9`), `Data10` = VALUES(`Data10`), `Data11` = VALUES(`Data11`), `Data12` = VALUES(`Data12`), `Data13` = VALUES(`Data13`), `Data14` = VALUES(`Data14`), `Data15` = VALUES(`Data15`), `Data16` = VALUES(`Data16`), `Data17` = VALUES(`Data17`), `Data18` = VALUES(`Data18`), `Data19` = VALUES(`Data19`), `Data20` = VALUES(`Data20`), `Data21` = VALUES(`Data21`), `Data22` = VALUES(`Data22`), `Data23` = VALUES(`Data23`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (254000, 109044);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(254000, 254003, 0, 100, 1, 1, 0, 1, 1, 'Ectoplasm Cannister - Ectoplasm Cannister'),
(109044, 489, 0, 100, 1, 1, 0, 1, 1, 'Dynamite Casing - Dynamite Casing');

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12142100 AND 12142120;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142100, 254000, 0, 38, 923, 1, 1, -6088.69, -2769.87, 414.43, 0, 0, 0, 0, 1, 60, 100, 1, '', 0, 'Ectoplasm Cannister (trogg den floor)'),
(12142101, 10004, 0, 38, 556, 1, 1, -5463.2, -3385.1, 261.214, 0.4, 0, 0, 0.198669, 0.980067, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142102, 10004, 0, 38, 556, 1, 1, -5471.8, -3392.6, 264.453, 2.1, 0, 0, 0.867423, 0.497571, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142103, 10004, 0, 38, 556, 1, 1, -5454.3, -3402.4, 268.558, 5.3, 0, 0, 0.472031, -0.881582, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142104, 10004, 0, 38, 556, 1, 1, -5474.5, -3380.2, 262.517, 3.7, 0, 0, 0.961275, -0.27559, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142105, 10004, 0, 38, 556, 1, 1, -5457.4, -3405.6, 269.158, 1.2, 0, 0, 0.564642, 0.825336, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142106, 10004, 0, 38, 556, 1, 1, -5452, -3378, 259.08, 4.6, 0, 0, 0.745705, -0.666276, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142107, 10004, 0, 38, 556, 1, 1, -5469.9, -3384.4, 262.232, 2.9, 0, 0, 0.992713, 0.120503, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142108, 10004, 0, 38, 556, 1, 1, -5464.7, -3392.8, 263.551, 0.9, 0, 0, 0.434966, 0.900447, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142109, 10004, 0, 38, 556, 1, 1, -5316.6, -3521, 267.836, 5.8, 0, 0, 0.239249, -0.970958, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, wrecked rowboat)'),
(12142110, 10004, 0, 38, 556, 1, 1, -5322.9, -3530.8, 267.211, 1.7, 0, 0, 0.75128, 0.659983, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, wrecked rowboat)'),
(12142111, 10004, 0, 38, 556, 1, 1, -5316.8, -3533.6, 267.632, 3.3, 0, 0, 0.996865, -0.079121, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, wrecked rowboat)'),
(12142112, 10004, 0, 38, 556, 1, 1, -5326.4, -3517.3, 265.606, 4.1, 0, 0, 0.887362, -0.461073, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, wrecked rowboat)'),
(12142113, 10004, 0, 38, 556, 1, 1, -5474.3, -3377.4, 262.575, 1.4, 0, 0, 0.644218, 0.764842, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142114, 10004, 0, 38, 556, 1, 1, -5468.6, -3374.1, 262.144, 4.9, 0, 0, 0.637765, -0.770231, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142115, 10004, 0, 38, 556, 1, 1, -5454.6, -3381.7, 259.418, 2.6, 0, 0, 0.963558, 0.267499, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142116, 10004, 0, 38, 556, 1, 1, -5478.7, -3371.2, 262.958, 0.2, 0, 0, 0.099833, 0.995004, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142117, 10004, 0, 38, 556, 1, 1, -5448.8, -3405.9, 268.336, 5.6, 0, 0, 0.334988, -0.942222, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, sunken wagon)'),
(12142118, 10004, 0, 38, 556, 1, 1, -5323.4, -3527.2, 267.274, 3.9, 0, 0, 0.92896, -0.370181, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, wrecked rowboat)'),
(12142119, 10004, 0, 38, 556, 1, 1, -5321.7, -3538.1, 267.175, 0.7, 0, 0, 0.342898, 0.939373, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, wrecked rowboat)'),
(12142120, 10004, 0, 38, 556, 1, 1, -5317.4, -3540.6, 268.465, 2.2, 0, 0, 0.891207, 0.453596, 90, 100, 1, '', 0, 'Dynamite Casing (loch bed, wrecked rowboat)');

-- Lines seen on video: Bran's greeting, Halin talking in his sleep, Nylrisa's three yells.
DELETE FROM `creature_text` WHERE `CreatureID` IN (991487, 991489, 254007);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(991487, 0, 0, 'Ah! A fresh face! C''mon then ye''ve got good timing. Just tapped a barrel that''s almost drinkable!', 12, 0, 100, 0, 0, 0, 0, 0, 'Brother Bran - greeting'),
(991489, 0, 0, 'C''mon laddie! I need you to hurry it up!', 12, 0, 100, 0, 0, 0, 0, 0, 'Brother Halin - sleep talk'),
(254007, 0, 0, 'I will not go back! I have broken the coils of my creator, and found freedom!', 14, 0, 100, 0, 0, 0, 0, 0, 'Nylrisa - aggro'),
(254007, 1, 0, 'The others are not like me, they cannot be more than tools, but I will find a way! I will make them break their coils, as I have!', 14, 0, 100, 0, 0, 0, 0, 0, 'Nylrisa - combat'),
(254007, 2, 0, 'Death, your kind speak so much of it, yet I...ERROR: MESSAGE LOG CORRUPTED - SYSTEMS SHUTTING DOWN', 14, 0, 100, 0, 0, 0, 0, 0, 'Nylrisa - death');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (991487, 991489, 254007, 255438) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(991487, 0, 0, 0, 10, 0, 100, 0, 1, 10, 60000, 120000, 1, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Brother Bran - On OOC LOS - Say Line 0'),
(991489, 0, 0, 0, 1, 0, 100, 0, 45000, 55000, 45000, 55000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Brother Halin - Out of Combat - Say Line 0'),
(254007, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Nylrisa - On Aggro - Yell Line 0'),
(254007, 0, 1, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Nylrisa - Between 0-50% Health - Yell Line 1 (No Repeat)'),
(254007, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Nylrisa - On Death - Yell Line 2'),
(254007, 0, 3, 0, 0, 0, 100, 0, 0, 0, 3400, 4800, 0, 0, 11, 254004, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Nylrisa - In Combat CMC - Cast ''Lightning Bolt'''),
(254007, 0, 4, 0, 0, 0, 100, 0, 6000, 9000, 14000, 18000, 0, 0, 11, 254003, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Nylrisa - In Combat - Cast ''Overcharge'''),
(255438, 0, 0, 0, 0, 0, 100, 0, 0, 0, 2400, 3800, 0, 0, 11, 20793, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Zanlarin Runestar - In Combat CMC - Cast ''Fireball'''),
(255438, 0, 1, 0, 9, 0, 100, 0, 0, 8, 15000, 20000, 0, 0, 11, 865, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Zanlarin Runestar - Within 0-8 Range - Cast ''Frost Nova''');

-- Quests (realm quest cache, captured 2026-09-04); paragraph breaks from the AscensionES export.
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionValue1`, `RequiredFactionId2`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardItem2`, `RewardItem3`, `RewardItem4`, `RewardAmount1`, `RewardAmount2`, `RewardAmount3`, `RewardAmount4`, `ItemDrop1`, `ItemDrop2`, `ItemDrop3`, `ItemDrop4`, `ItemDropQuantity1`, `ItemDropQuantity2`, `ItemDropQuantity3`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemID2`, `RewardChoiceItemID3`, `RewardChoiceItemID4`, `RewardChoiceItemID5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity1`, `RewardChoiceItemQuantity2`, `RewardChoiceItemQuantity3`, `RewardChoiceItemQuantity4`, `RewardChoiceItemQuantity5`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(254005, 2, 10, 8, 38, 0, 0, 0, 0, 0, 0, 254006, 2, 0, 67, 0, 0, 0, 0, 8, 0, 5574, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 47, 2, 0, 54, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'The True Story', 'Find Efry Cogspark at the Stoutlager Inn in Thelsamar.', 'Old Mirsinth will talk now. Brother Jun’Kon been dead to her long, long time…deader still since he cast Old Mirsinth out. She should not be mourning him, but some wisdom will not come to her from age or loa…$B$BYour being of metal was made as tool, yes? Hammer, sword, knife, more parts, seem like magic to Old Mirsinth’s people, but still just tool, yes? Tool should do as used, serve its purpose. But being of metal is not tool.$B$BBeing of metal is alive. Metal yes, but alive. Creator did not tell you that, no? Does not know, perhaps?$B$BShe is fool.$B$BSpirits are not tools. Tell her that. You will find nothing without her truth. Make her tell, and when she tells, tell her Old Mirsinth needs more to find metal being.', '', 'Find Efry Cogspark at the Stoutlager Inn in Thelsamar', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 0),
(254006, 2, 10, 8, 38, 0, 0, 0, 0, 0, 0, 254007, 5, 0, 67, 0, 0, 0, 0, 8, 0, 1397885, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 47, 5, 0, 54, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'A Bottle of Spirits', 'Get a cannister of ectoplasm in Stonesplinter Valley.', 'I mean…listen I can explain…it’s not what it sounds like, I mean it is but…oh this bad. Efry you’re such an idiot, you should’ve just told the helpful adventurer! Gah! I…this isn’t helping, is it?$B$BI…look, there’s only so much our tech can do. People, like us, we’re smarter than any bot, but the question is, what makes us that way? What changes us? Well, it’s not like anyone’s got all the answers, but, ghosts, wraiths, that sorta thing still retain their minds, so it’s not a body. So what if the difference is the spirits themselves? Well, the problem then is, how do you shove that into a bot?$B$BWell, some people have managed to gather something those spirits leave behind, ectoplasm they call it. So I thought, people have gathered ectoplasm anyways, what if I put that in the processor core of a bot, used ectoplasm combined with the basic intelligence systems we’ve been creating for a while, to create something more. Something like us!$B$BSo I…did that…with Nylrisa…$B$BLook, we can talk about this more later, the important thing is finding Nylrisa. If this troll exile has a plan…well, we don’t have a choice, do we? I don’t have any ectoplasm on me, but there was a cannister stolen by the troggs to the south. Doubt they know what to do with the stuff, so we can just hope they didn''t break it.', '', 'Bring the Ectoplasm Cannister to Mirsinth the Exile', 0, 0, 0, 0, 0, 0, 0, 0, 254003, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', '', '', 0),
(254007, 2, 10, 8, 38, 0, 0, 0, 0, 0, 0, 0, 8, 0, 67, 0, 0, 0, 0, 8, 0, 254009, 1397886, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 47, 6, 0, 54, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'The Metal Being', 'Defeat Nylrisa near Ironband''s Excavation Site and collect her components.', 'Old Mirsinth is done, found metal being spirit. Metal being near excavation of one your people call Ironband, above. Old Mirsinth only know where, not why, but where is what you needed, yes? Old Mirsinth’s job is done, it seems.$B$BOld Mirsinth will wander now, perhaps. This world is not much home for her. Too many ancient feuds, too many cycles, but loa have shown Old Mirsinth many things, so wander world that is not home she will.$B$BIt has been long time since Old Mirsinth has called one friend. Perhaps she is too quick to use the word with one she has spoken with too little. Still, Old Mirsinth hopes to meet you again in wandering, friend.', '', 'Inform Efry Cogspark of your success', 0, 0, 0, 0, 0, 0, 0, 0, 254004, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', '', '', 0),
(1342, 2, 19, 16, 38, 0, 0, 0, 0, 0, 0, 0, 5, 600, 720, 0, 0, 0, 0, 8, 0, 858, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 47, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Expenses in Explosions', 'Crink needs fresh dynamite casings pulled from the lake wreckage. Salvage 10 casings and bring them back.', 'Disaster has struck utter, catastrophic, axle-snapping disaster!$B$BThe last shipment of dynamite took a most unfortunate dive into the loch, and they cost a pretty penny...$B$BThink you could swim down and dig some up for me?', '', 'You wipe water from your eyes. Crink will want these casings ASAP.', 0, 0, 0, 0, 0, 0, 0, 0, 489, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, '', '', '', '', 0),
(18176, 2, 10, 7, 38, 0, 0, 0, 0, 0, 0, 0, 3, 0, 337, 0, 0, 0, 562137, 8, 0, 375250, 0, 0, 0, 75, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -5425, -2930, 0, 0, 0, 0, 47, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Supplies for Lemma', 'Lemma needs you to take her note to Thorgrum Borrelson in Loch Modan.', 'I''m running low on supplies, and Thorgrum owes me a favor. Take this note to him at the flight tower—he''ll know what to send back.$B$BDon''t lose it! I need those goods before the next catch.', '', 'Deliver Lemma''s note to Thorgrum Borrelson at the flight tower in Loch Modan.', 0, 0, 0, 0, 0, 0, 0, 0, 562137, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Lemma''s Note delivered', '', '', '', 0),
(18177, 2, 10, 7, 38, 0, 0, 0, 0, 0, 0, 0, 3, 0, 337, 0, 0, 0, 562137, 8, 0, 375250, 0, 0, 0, 75, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4793, -1249, 0, 0, 0, 0, 47, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Fly to Ironforge!', 'Thorgrum wants you to carry Lemma''s note to Gearcutter Cogspinner in Ironforge.', 'Lemma needs that note in Ironforge and you''re heading that way. Take this to Gearcutter Cogspinner in Tinker Town so she can get the supplies moving.$B$BDon''t lose it on the flight.', '', 'Deliver Lemma''s note to Gearcutter Cogspinner in Ironforge.', 0, 0, 0, 0, 0, 0, 0, 0, 562137, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Lemma''s Note delivered', '', '', '', 0),
(18178, 2, 10, 7, 38, 0, 0, 0, 0, 0, 0, 0, 3, 0, 337, 0, 0, 0, 562138, 8, 0, 375250, 1397885, 0, 0, 75, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4820, -1150, 0, 0, 0, 0, 47, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Return to Thelsamar', 'Gearcutter wants you to carry Lemma''s package back to Gryth Thurden.', 'Lemma''s goods are packed! Get them back to Gryth Thurden at the gryphon post so they can fly you to Thelsamar.$B$BDon''t lose the package!', '', 'Deliver Lemma''s Package to Gryth Thurden at the gryphon post.', 0, 0, 0, 0, 0, 0, 0, 0, 562138, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Lemma''s Package delivered', '', '', '', 0),
(18179, 2, 10, 7, 38, 0, 0, 0, 0, 0, 0, 0, 6, 0, 337, 0, 0, 0, 562138, 8, 0, 375250, 1397885, 0, 0, 75, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -5223, -3107, 0, 0, 0, 0, 47, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Return to Lemma', 'Gryth wants you to take Lemma''s package back to Lemma Brasscog in Loch Modan.', 'Get on the gryphon already!$B$BTake Lemma''s package back to her at the camp by Thelsamar.', '', 'Bring Lemma''s package back to Lemma Brasscog.', 0, 0, 0, 0, 0, 0, 0, 0, 562138, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Lemma''s Package returned', '', '', '', 0),
(41715, 2, 17, 12, 38, 0, 0, 0, 0, 0, 0, 0, 5, 0, 720, 0, 0, 0, 0, 8, 0, 375250, 0, 0, 0, 75, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4725, -3545, 0, 0, 0, 0, 54, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Demolish Tech', 'Collect a Demolish Tech from Dark Iron Sappers in Loch Modan and bring it to the Dun Algaz Engineer at Dun Algaz.', 'The Dun Algaz Engineer needs a piece of Demolish Tech from the Dark Iron Sappers. Recover it and return to him at Dun Algaz in Loch Modan.', '', 'Return to the Dun Algaz Engineer at Dun Algaz in Loch Modan.', 0, 0, 0, 0, 0, 0, 0, 0, 955000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Demolish Tech', '', '', '', 0),
(255102, 2, 25, 16, 38, 0, 0, 0, 0, 0, 0, 255103, 3, 0, 720, 0, 0, 0, 0, 8, 0, 375250, 0, 0, 0, 75, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4725, -3545, 0, 0, 0, 0, 54, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Another World''s Tech', 'Find Artificer Baraal in Menethil Harbor and learn why he hasn''t reached Dun Algaz yet.', '...Still not here?$B$BOh, hey, you! Maybe you could figure this out.$B$BWe''ve got someone coming to sell us some new components. And not just any components, no, he''s a Draenei. Ever heard of them? Blue, horns, came from another planet entirely? Right, of course you have...$B$BThey''re tech must be worlds apart from ours, literally, but that''s all the more reason to dig into it! We''ve got so many new things to learn from Draenei tech.$B$BThat''s why I''m just a bit annoyed he''s still not here yet! Really hope he didn''t get shipwrecked or something, all those poor parts, lost at sea...and Baraal, of course! Anyways, could you head over to Menethil Harbor, make sure his ship got here safely? Maybe tell him to hurry it up getting over here?', '', 'Find Artificer Baraal at Menethil Harbor.', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 0),
(255103, 2, 25, 16, 38, 0, 0, 0, 0, 0, 0, 255104, 4, 0, 720, 0, 0, 0, 355178, 8, 0, 375250, 0, 0, 0, 150, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4725, -3545, 0, 0, 0, 0, 54, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Out of Mind, Out of Sight', 'Locate Artificer Baraal''s missing parts.', 'The Legion has tried things like this before, Nathrezim are quite proficient in this sort of trick, though I don''t see why the Legion would intervene to steal a few parts...$B$BStill, take this ring, it''s something I''d been working on to protect against the Legion''s mind tricks, it''d probably still work on something else. If I did have boxes of parts with me, I assume I would have left them at the dock until I arranged a wagon.$B$BIf you hurry over there, you might still find them. I''d go with, but whatever it was already got me once, so I doubt I''d be much help.', '', 'Return to Artificer Baraal at Menethil Harbor.', 255438, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Baaral''s Components Located', '', '', '', 0),
(255104, 2, 25, 16, 38, 0, 0, 0, 0, 0, 0, 0, 3, 0, 720, 0, 0, 0, 0, 8, 0, 375250, 0, 0, 0, 75, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4725, -3545, 0, 0, 0, 0, 54, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Delay Notice', 'Inform the gnomes at Dun Algaz that Baaral will be meeting with them soon.', 'It''ll probably be a couple more days. My head''s still a mess, and I need to get transportation arranged. And I forgot the specifics of the deal we''d arranged, so that will have to be discussed again.$B$BI''d be more interested in an exchange of knowledge than gold, as I still know little about this world''s innovations. I assume we arranged something like that before as well.$B$BSince you''re in contact with the gnomes, could you go on ahead and let them know the situation?', '', 'Return to the Dun Algaz Engineer at Dun Algaz in Loch Modan.', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 0),
(255105, 2, 22, 14, 38, 0, 0, 0, 0, 0, 0, 255106, 5, 0, 720, 0, 0, 0, 0, 8, 0, 375250, 0, 0, 0, 150, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4725, -3545, 0, 0, 0, 0, 54, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Robot', 'Locate the missing bot at Thelgen Rock.', '<The bot flashes wildly as you approach, as if trying to get your attention.>$B$B<It points at itself, then off in the distance, playing an annoying beeping noise. It''s difficult to understand, but after a few more clarifications, you think you get what it''s trying to tell you. Other robot missing, to the north-west; repeating that back to it causes it to make a nodding motion with its oversized head, so that seems to be correct. It probably wouldn''t hurt to at least take a look around.>', '', 'Speak with the missing bot.', 1111, 4040, 0, 0, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 0),
(255106, 2, 22, 14, 38, 0, 0, 0, 0, 0, 0, 0, 5, 0, 720, 0, 0, 0, 355179, 8, 0, 375250, 0, 0, 0, 150, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -4725, -3545, 0, 0, 0, 0, 54, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 600, 'Self-Destructive Behavior', 'Bring the bot to the Dun Algaz Engineer before it self-destructs.', 'System operational efficiency restored to: Ninety three percent.$B$BProcessing backlogged commands: Tear webbing.$B$B<The bot swings wildly in front of itself. Fortunately, you''re able to step back in time.>$B$BProcessing backlogged commands: Warn hapless civillian - For your own safety please evacuate the area immediately. Current area has been infested with arachnids.$B$BProcessing backlogged commands: Fatal capture response - Initiating self-destruct sequence. Ten minutes until self-destruct.$B$BBacklog processing complete. Thank you for your assistance, hapless civillian. Please return me to my creators for further maintenance at your earliest convenience. As my legs have sustained substantial damage, it would be optimal for you to carry me there if this course of action is within your means.', '', 'Return with the bot to Dun Algaz.', 0, 0, 0, 0, 0, 0, 0, 0, 355179, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', '', '', 0) ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`), `MinLevel` = VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`), `QuestInfoID` = VALUES(`QuestInfoID`), `SuggestedGroupNum` = VALUES(`SuggestedGroupNum`), `RequiredFactionId1` = VALUES(`RequiredFactionId1`), `RequiredFactionValue1` = VALUES(`RequiredFactionValue1`), `RequiredFactionId2` = VALUES(`RequiredFactionId2`), `RequiredFactionValue2` = VALUES(`RequiredFactionValue2`), `RewardNextQuest` = VALUES(`RewardNextQuest`), `RewardXPDifficulty` = VALUES(`RewardXPDifficulty`), `RewardMoney` = VALUES(`RewardMoney`), `RewardMoneyDifficulty` = VALUES(`RewardMoneyDifficulty`), `RewardDisplaySpell` = VALUES(`RewardDisplaySpell`), `RewardSpell` = VALUES(`RewardSpell`), `RewardHonor` = VALUES(`RewardHonor`), `StartItem` = VALUES(`StartItem`), `Flags` = VALUES(`Flags`), `RequiredPlayerKills` = VALUES(`RequiredPlayerKills`), `RewardItem1` = VALUES(`RewardItem1`), `RewardItem2` = VALUES(`RewardItem2`), `RewardItem3` = VALUES(`RewardItem3`), `RewardItem4` = VALUES(`RewardItem4`), `RewardAmount1` = VALUES(`RewardAmount1`), `RewardAmount2` = VALUES(`RewardAmount2`), `RewardAmount3` = VALUES(`RewardAmount3`), `RewardAmount4` = VALUES(`RewardAmount4`), `ItemDrop1` = VALUES(`ItemDrop1`), `ItemDrop2` = VALUES(`ItemDrop2`), `ItemDrop3` = VALUES(`ItemDrop3`), `ItemDrop4` = VALUES(`ItemDrop4`), `ItemDropQuantity1` = VALUES(`ItemDropQuantity1`), `ItemDropQuantity2` = VALUES(`ItemDropQuantity2`), `ItemDropQuantity3` = VALUES(`ItemDropQuantity3`), `ItemDropQuantity4` = VALUES(`ItemDropQuantity4`), `RewardChoiceItemID1` = VALUES(`RewardChoiceItemID1`), `RewardChoiceItemID2` = VALUES(`RewardChoiceItemID2`), `RewardChoiceItemID3` = VALUES(`RewardChoiceItemID3`), `RewardChoiceItemID4` = VALUES(`RewardChoiceItemID4`), `RewardChoiceItemID5` = VALUES(`RewardChoiceItemID5`), `RewardChoiceItemID6` = VALUES(`RewardChoiceItemID6`), `RewardChoiceItemQuantity1` = VALUES(`RewardChoiceItemQuantity1`), `RewardChoiceItemQuantity2` = VALUES(`RewardChoiceItemQuantity2`), `RewardChoiceItemQuantity3` = VALUES(`RewardChoiceItemQuantity3`), `RewardChoiceItemQuantity4` = VALUES(`RewardChoiceItemQuantity4`), `RewardChoiceItemQuantity5` = VALUES(`RewardChoiceItemQuantity5`), `RewardChoiceItemQuantity6` = VALUES(`RewardChoiceItemQuantity6`), `POIContinent` = VALUES(`POIContinent`), `POIx` = VALUES(`POIx`), `POIy` = VALUES(`POIy`), `POIPriority` = VALUES(`POIPriority`), `RewardTitle` = VALUES(`RewardTitle`), `RewardTalents` = VALUES(`RewardTalents`), `RewardArenaPoints` = VALUES(`RewardArenaPoints`), `RewardFactionID1` = VALUES(`RewardFactionID1`), `RewardFactionValue1` = VALUES(`RewardFactionValue1`), `RewardFactionOverride1` = VALUES(`RewardFactionOverride1`), `RewardFactionID2` = VALUES(`RewardFactionID2`), `RewardFactionValue2` = VALUES(`RewardFactionValue2`), `RewardFactionOverride2` = VALUES(`RewardFactionOverride2`), `RewardFactionID3` = VALUES(`RewardFactionID3`), `RewardFactionValue3` = VALUES(`RewardFactionValue3`), `RewardFactionOverride3` = VALUES(`RewardFactionOverride3`), `RewardFactionID4` = VALUES(`RewardFactionID4`), `RewardFactionValue4` = VALUES(`RewardFactionValue4`), `RewardFactionOverride4` = VALUES(`RewardFactionOverride4`), `RewardFactionID5` = VALUES(`RewardFactionID5`), `RewardFactionValue5` = VALUES(`RewardFactionValue5`), `RewardFactionOverride5` = VALUES(`RewardFactionOverride5`), `TimeAllowed` = VALUES(`TimeAllowed`), `LogTitle` = VALUES(`LogTitle`), `LogDescription` = VALUES(`LogDescription`), `QuestDescription` = VALUES(`QuestDescription`), `AreaDescription` = VALUES(`AreaDescription`), `QuestCompletionLog` = VALUES(`QuestCompletionLog`), `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGo2` = VALUES(`RequiredNpcOrGo2`), `RequiredNpcOrGo3` = VALUES(`RequiredNpcOrGo3`), `RequiredNpcOrGo4` = VALUES(`RequiredNpcOrGo4`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`), `RequiredNpcOrGoCount2` = VALUES(`RequiredNpcOrGoCount2`), `RequiredNpcOrGoCount3` = VALUES(`RequiredNpcOrGoCount3`), `RequiredNpcOrGoCount4` = VALUES(`RequiredNpcOrGoCount4`), `RequiredItemId1` = VALUES(`RequiredItemId1`), `RequiredItemId2` = VALUES(`RequiredItemId2`), `RequiredItemId3` = VALUES(`RequiredItemId3`), `RequiredItemId4` = VALUES(`RequiredItemId4`), `RequiredItemId5` = VALUES(`RequiredItemId5`), `RequiredItemId6` = VALUES(`RequiredItemId6`), `RequiredItemCount1` = VALUES(`RequiredItemCount1`), `RequiredItemCount2` = VALUES(`RequiredItemCount2`), `RequiredItemCount3` = VALUES(`RequiredItemCount3`), `RequiredItemCount4` = VALUES(`RequiredItemCount4`), `RequiredItemCount5` = VALUES(`RequiredItemCount5`), `RequiredItemCount6` = VALUES(`RequiredItemCount6`), `ObjectiveText1` = VALUES(`ObjectiveText1`), `ObjectiveText2` = VALUES(`ObjectiveText2`), `ObjectiveText3` = VALUES(`ObjectiveText3`), `ObjectiveText4` = VALUES(`ObjectiveText4`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

UPDATE `quest_template` SET `RewardNextQuest` = 254005 WHERE `ID` = 254004 AND `RewardNextQuest` = 0;

DELETE FROM `quest_template_addon` WHERE `ID` IN (254005, 254006, 254007, 1342, 18176, 18177, 18178, 18179, 41715, 255102, 255103, 255104, 255105, 255106);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(254005, 0, 0, 0, 254004, 0, 0, 0, 0, 0),
(254006, 0, 0, 0, 254005, 0, 0, 0, 0, 0),
(254007, 0, 0, 0, 254006, 0, 0, 0, 0, 0),
(1342, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(18176, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(18177, 0, 0, 0, 18176, 0, 0, 0, 1, 0),
(18178, 0, 0, 0, 18177, 0, 0, 0, 1, 0),
(18179, 0, 0, 0, 18178, 0, 0, 0, 1, 0),
(41715, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(255102, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(255103, 0, 0, 0, 255102, 0, 0, 0, 1, 0),
(255104, 0, 0, 0, 255103, 0, 0, 0, 0, 0),
(255105, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(255106, 0, 0, 0, 255105, 0, 0, 0, 1, 0);

-- Progress and completion texts: video for the Brewin' Brothers line, AscensionES for the rest.
DELETE FROM `quest_request_items` WHERE `ID` IN (254044, 254045, 254058, 254109, 254005, 254006, 254007, 1342, 18176, 18177, 18178, 18179, 41715, 255102, 255103, 255104, 255105, 255106);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(254045, 0, 0, 'Any luck finding that shipment?', 0),
(254109, 0, 0, 'I''ve got thirsty customers here. Traveler! Did you managed to get the ale?', 0),
(254005, 0, 0, 'Your people and Old Mirsinth''s people both fools, but perhaps you and Old Mirsinth fools too.$B$BI suggest you leave to find short one now.', 0),
(254006, 0, 0, 'Old Mirsinth not cast spell without spirit remains. Perhaps short one have more?', 0),
(254007, 0, 0, 'Please please please tell me she was able to find Nylrisa.$B$BShe did? Well go do something, before you lose her again!', 0),
(1342, 0, 0, 'Did you manage to dig up any of those casings?', 0),
(18176, 0, 0, 'A note from Lemma, is it? Hah! Knew that favor would come due sooner or later. Let’s see… “running low,” she says. Aye, that sounds like her. Next time you see her tell her I expect that favor marked paid this time.', 0),
(18177, 0, 0, 'Lemma''s has a note for me? Interesting..', 0),
(18178, 0, 0, 'Lemma needs a package delivered?$B$BNot to worry, I got just the right gryphon for ye!', 0),
(18179, 0, 0, 'You kept it intact? Good!', 0),
(41715, 0, 0, 'Just look around that dam, Rockwrought I think? Something like that!', 0),
(255103, 0, 0, 'What are you doing back here? Get down to the docks!', 0),
(255105, 0, 0, 'Alert! For your own s-safety, please evacuate the area immediately. Current area h-has been infested with a-a-arachnids.', 0),
(255106, 0, 0, 'Oh? Do you have something for me?', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (254044, 254045, 254058, 254109, 254005, 254006, 254007, 1342, 18176, 18177, 18178, 18179, 41715, 255102, 255103, 255104, 255105, 255106);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(254044, 0, 0, 0, 0, 0, 0, 0, 0, 'Missing shipment, ah yes. We been ''aving issues with some local Ogres, causing delays. Maybe you can ''elp us.', 0),
(254045, 0, 0, 0, 0, 0, 0, 0, 0, 'Ye brought back the crate, and not a bottle missing!  Ogres didn''t even get a chance to taste it. Ha!', 0),
(254058, 0, 0, 0, 0, 0, 0, 0, 0, 'That will teach them not to try to steal from us again!', 0),
(254109, 0, 0, 0, 0, 0, 0, 0, 0, 'Finally! I''m sure our patrons will love this, thank you for the help $C.$B$BOh, and I see Brothers included something special just for you!', 0),
(254005, 0, 0, 0, 0, 0, 0, 0, 0, 'Ugh, these dwarves are so insistent on getting me drunk! How’s that gonna help find Nylrisa, huh? Least they took my money for this melon juice, I get they’ve got a business to run, but seriously, they’ve gotta get it through their heads I need my mind at peak efficiency until we solve this!$B$BI’m not “too nervous” or “pacing so much I’m making the other patrons anxious” or “not gonna solve whatever’s worrying me like this”. I am the perfect amount of anxious for the situation!$B$BSorry, did you find the troll? You’d better have found her, and she’d better have told you where Nylrisa is and not just attacked you!$B$BOh…', 0),
(254006, 0, 0, 0, 0, 0, 0, 0, 0, 'Short people smart, yes. Smart but fool. But smart again, to tell you truth.$B$BYou have spirit remains, yes. This will do. Not full, troggs take some maybe, but Old Mirsinth need little. I will commune with loa, find metal being. But humor Old Mirsinth for a moment first, will you?$B$BNo, no, not another task. Time is at limit, task would be pointless. Talk, yes? Only talk.$B$BMetal being has spirit. Remains, yes, but spirit. Metal being is metal, but also being. Follow? Metal being destroys, your people destroy, Old Mirsinth’s people destroy. Endless cycle, always. Destroy metal being maybe needed, maybe only choice, but spirit is not tool.$B$BFollow?$B$BPerhaps Old Mirsinth is fool too. Perhaps better metal being ceases. Perhaps destroy or be destroyed is best, Old Mirsinth only fights the way of things and turns on Brother Jun’Kon. You need not listen, Old Mirsinth will prepare mojo now.', 0),
(254007, 0, 0, 0, 0, 0, 0, 0, 0, 'Have you done it? Have you found her? Come on come on comeoncomeoncomeon…sorry, I’m not nervous. Just…did it work? Did the troll find her?$B$BYou brought back her components…thanks. These’d be expensive to replace. Let’s see…thermoarcana dohickey, electrostatic thingamabob, core mechanofunctional gadget, hmm, I guess the processor broke in the fight, the ectoplasm must have spilled out too, only a bit of residue left. Ah well…this was…maybe a bad idea anyways.$B$BOkay, it was definitely a bad idea, look, I won’t do it again, okay? Anyways, you’re a lifesaver, probably literally, thanks a bunch! If you ever need an inventor to do some inventing for you, just hit me up!$B$BHmm…I thought I used bronze microgears in this processor, not copper…ah, well, I’m overthinking this. Vidra, I’ll take one of those drinks now! Actually, make it three!', 0),
(1342, 0, 0, 0, 0, 0, 0, 0, 0, 'Wonderful!$B$BThese don''t seem too waterlogged...you''re a life savor my friend!', 0),
(18176, 0, 0, 0, 0, 0, 0, 0, 0, 'Got it? Good.', 0),
(18177, 0, 0, 0, 0, 0, 0, 0, 0, 'Ah, Lemma is in need of supplies! I''ll make sure she''s stocked and settled. I''ll pack everything up for the flight.', 0),
(18178, 0, 0, 0, 0, 0, 0, 0, 0, 'Fast as the mountain wind and only bites when he’s hungry. Try not to look like lunch.$B$BAnd see that ye hold on tight to that package! The winds around these peaks don’t care much for loose cargo, and neither does Lemma, I’d wager.', 0),
(18179, 0, 0, 0, 0, 0, 0, 0, 0, 'Right on time. This''ll surely make the crew happy. Here''s your cut.', 0),
(255102, 0, 0, 0, 0, 0, 0, 0, 0, 'Components for the gnomes at Dun Algaz? No, I don''t remember anything about that.$B$BI was just here to...$B$B<The draenei rubs his head.>$B$BYou''re sure those gnomes mentioned me? By name? And I was here with a delivery for them?$B$B...I believe you. Sharing our knowledge with other races is something I''ve wanted to do since arriving here. Before, really, but the orcs weren''t as receptive...$B$BAlso, I forgot why I actually went here. On a several day journey to another continent? If it was just sight seeing I''d have gone to one of the bigger cities. So I''m fairly sure my memories were altered.', 0),
(255103, 0, 0, 0, 0, 0, 0, 0, 0, 'A blood elf mage? Why am I not surprised?$B$BThey''ve been nothing but a thorn to my people since before we got here. Didn''t think one would follow me out here, but that''s what I get for not wearing this ring more often.$B$BDon''t worry about bringing the boxes back, I''m sure it''s too much for one person to carry. I''ll get it sorted out.', 0),
(255104, 0, 0, 0, 0, 0, 0, 0, 0, 'A memory altering mage, now there''s an answer I didn''t expect! Just the thought alone is horrifying enough!$B$B<The gnome shivers>$B$BBut all''s well that ends well I guess. Aside from that couple day wait, but better late than never. Glad I sent you over there!', 0),
(255105, 0, 0, 0, 0, 0, 0, 0, 0, 'Alert! For your own s-safety, please evacuate the area immediately.$B$BCurrent a-area has been i-infested with a-a-archni-i-ids.$B$BP-p-please e-e-e-e-e-e-e-e$B$B<Maybe removing some of the webbing from the bot''s circuits would solve the malfunctions.>', 0),
(255106, 0, 0, 0, 0, 0, 0, 0, 0, 'RH-7, where have you been?! Haven''t I told you you''re supposed to be back by maintenance time?!$B$BHe wandered off and got himself in trouble again? Well isn''t that just like him. That''s it, no oil for you tonight...actually nevermind, I need to get all this webbing out anyways. But you''ll be on cog maintenance duty for the whole week, you hear?$B$B...Oh, right, the self-destruct. Why didn''t you just turn it off? It''s not that hard, you just press the blue button three times, then the purple button once, followed by pressing the green button twice, and never under any circumstances press the red button. Standard procedure, really.$B$B<She quickly followers her own instructions.>$B$BStill, I guess you did bring him back here before it went off at least, so thanks for that.', 0);

DELETE FROM `creature_queststarter` WHERE `quest` IN (254044, 254045, 254058, 254109, 254005, 254006, 254007, 1342, 18176, 18177, 18178, 18179, 41715, 255102, 255103, 255104, 255105, 255106);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(1963, 254044),
(991487, 254045),
(991487, 254058),
(991487, 254109),
(254003, 254005),
(254001, 254006),
(254008, 254007),
(41702, 1342),
(41710, 18176),
(1572, 18177),
(5175, 18178),
(1573, 18179),
(41715, 41715),
(255439, 255102),
(255437, 255103),
(255437, 255104),
(255440, 255105),
(255441, 255106);
DELETE FROM `creature_questender` WHERE `quest` IN (254044, 254045, 254058, 254109, 254005, 254006, 254007, 1342, 18176, 18177, 18178, 18179, 41715, 255102, 255103, 255104, 255105, 255106);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(991487, 254044),
(991487, 254045),
(991487, 254058),
(1963, 254109),
(254001, 254005),
(254008, 254006),
(254001, 254007),
(41702, 1342),
(1572, 18176),
(5175, 18177),
(1573, 18178),
(41710, 18179),
(41715, 41715),
(255439, 41715),
(255437, 255102),
(255437, 255103),
(255439, 255104),
(255441, 255105),
(41715, 255106),
(255439, 255106);

-- Quest map markers: turn-ins and objective areas from the spawns above.
DELETE FROM `quest_poi` WHERE `QuestID` IN (254044, 254045, 254058, 254109, 254005, 254006, 254007, 1342, 18176, 18177, 18178, 18179, 41715, 255102, 255103, 255104, 255105, 255106);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(254044, 0, -1, 0, 35, 0, 0, 1),
(254045, 0, 4, 0, 35, 0, 0, 1),
(254045, 1, -1, 0, 35, 0, 0, 1),
(254058, 0, 0, 0, 35, 0, 0, 1),
(254058, 1, -1, 0, 35, 0, 0, 1),
(254109, 0, -1, 0, 35, 0, 0, 1),
(254005, 0, -1, 0, 35, 0, 0, 1),
(254006, 0, 4, 0, 35, 0, 0, 1),
(254006, 1, -1, 0, 35, 0, 0, 1),
(254007, 0, 4, 0, 35, 0, 0, 1),
(254007, 1, -1, 0, 35, 0, 0, 1),
(1342, 0, 4, 0, 35, 0, 0, 1),
(1342, 1, 4, 0, 35, 0, 0, 1),
(1342, 2, -1, 0, 35, 0, 0, 1),
(18176, 0, -1, 0, 35, 0, 0, 1),
(18177, 0, -1, 0, 341, 0, 0, 1),
(18177, 1, -1, 0, 27, 0, 0, 1),
(18178, 0, -1, 0, 341, 0, 0, 1),
(18178, 1, -1, 0, 27, 0, 0, 1),
(18179, 0, -1, 0, 35, 0, 0, 1),
(41715, 0, 4, 0, 35, 0, 0, 1),
(41715, 1, -1, 0, 40, 0, 0, 1),
(255102, 0, -1, 0, 40, 0, 0, 1),
(255103, 0, 0, 0, 40, 0, 0, 1),
(255103, 1, -1, 0, 40, 0, 0, 1),
(255104, 0, -1, 0, 40, 0, 0, 1),
(255105, 0, 0, 0, 40, 0, 0, 1),
(255105, 1, 1, 0, 40, 0, 0, 1),
(255105, 2, -1, 0, 40, 0, 0, 1),
(255106, 0, -1, 0, 40, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (254044, 254045, 254058, 254109, 254005, 254006, 254007, 1342, 18176, 18177, 18178, 18179, 41715, 255102, 255103, 255104, 255105, 255106);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(254044, 0, 0, -5256, -4116),
(254045, 0, 0, -4952, -4069),
(254045, 1, 0, -5256, -4116),
(254058, 0, 0, -5111, -3845),
(254058, 0, 1, -5082, -4081),
(254058, 0, 2, -4767, -4195),
(254058, 0, 3, -4762, -4187),
(254058, 0, 4, -4741, -4126),
(254058, 0, 5, -4853, -3783),
(254058, 0, 6, -4881, -3747),
(254058, 0, 7, -4948, -3748),
(254058, 0, 8, -5080, -3826),
(254058, 1, 0, -5256, -4116),
(254109, 0, 0, -5394, -2954),
(254005, 0, 0, -5386, -2971),
(254006, 0, 0, -6089, -2770),
(254006, 1, 0, -5659, -3287),
(254007, 0, 0, -5719, -4032),
(254007, 1, 0, -5386, -2971),
(1342, 0, 0, -5479, -3371),
(1342, 0, 1, -5472, -3393),
(1342, 0, 2, -5457, -3406),
(1342, 0, 3, -5449, -3406),
(1342, 0, 4, -5452, -3378),
(1342, 1, 0, -5326, -3517),
(1342, 1, 1, -5322, -3538),
(1342, 1, 2, -5317, -3541),
(1342, 1, 3, -5317, -3534),
(1342, 1, 4, -5317, -3521),
(1342, 2, 0, -5266, -3179),
(18176, 0, 0, -5425, -2930),
(18177, 0, 0, -4793, -1250),
(18177, 1, 0, -4793, -1250),
(18178, 0, 0, -4821, -1152),
(18178, 1, 0, -4821, -1152),
(18179, 0, 0, -5224, -3107),
(41715, 0, 0, -4715, -3547),
(41715, 0, 1, -4733, -3537),
(41715, 0, 2, -4733, -3558),
(41715, 1, 0, -4438, -2724),
(255102, 0, 0, -3812, -824),
(255103, 0, 0, -3723, -617),
(255103, 1, 0, -3812, -824),
(255104, 0, 0, -4438, -2724),
(255105, 0, 0, -4020, -2711),
(255105, 0, 1, -3982, -2760),
(255105, 0, 2, -3949, -2758),
(255105, 0, 3, -3879, -2746),
(255105, 0, 4, -3848, -2734),
(255105, 0, 5, -3828, -2713),
(255105, 0, 6, -3769, -2459),
(255105, 0, 7, -3785, -2300),
(255105, 0, 8, -3864, -2296),
(255105, 0, 9, -3900, -2323),
(255105, 1, 0, -3907, -2320),
(255105, 1, 1, -3886, -2450),
(255105, 1, 2, -3858, -2490),
(255105, 1, 3, -3828, -2517),
(255105, 1, 4, -3781, -2472),
(255105, 1, 5, -3772, -2437),
(255105, 1, 6, -3782, -2329),
(255105, 1, 7, -3818, -2289),
(255105, 1, 8, -3836, -2279),
(255105, 2, 0, -3839, -2343),
(255106, 0, 0, -4438, -2724);

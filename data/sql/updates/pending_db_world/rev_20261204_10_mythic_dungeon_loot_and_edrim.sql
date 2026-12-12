-- Fix Heroic and Mythic dungeon loot gaps, rebuild Dungeon Spoils pools, add missing
-- Maraudos / Veng (Heroic) / Gahz'rilla difficulty templates, and add 80 missing Epic
-- Mythic items to Edrim Skysong.

-- 1. coa_dungeon_loot_variant: map 14 missing Dire Maul North Gordok Tribute items
-- (Heroic + Mythic) and 4 Sever / Lady Falther'ess Mythic items.
DELETE FROM `coa_dungeon_loot_variant` WHERE `base_item` IN (
    18476, 18478, 18480, 18481, 18482, 18495, 18499, 18500, 18529, 18531, 18532, 18534, 18537, 18538,
    23171, 23173, 23177, 23178
);
INSERT INTO `coa_dungeon_loot_variant` (`base_item`, `heroic_item`, `mythic_item`) VALUES
(18476, 248219, 248221), -- Mud Stained Boots
(18478, 248245, 248247), -- Hyena Hide Jerkin
(18480, 248271, 248273), -- Scarab Plate Helm
(18481, 248284, 248286), -- Skullcracking Mace
(18482, 248297, 248299), -- Ogre Toothpick Shooter
(18495, 248406, 248407), -- Redoubt Cloak
(18499, 248454, 248455), -- Barrier Shield
(18500, 248466, 248467), -- Tarnished Elven Ring
(18529, 248706, 248707), -- Elemental Plate Girdle
(18531, 248730, 248731), -- Unyielding Maul
(18532, 248742, 248743), -- Mindsurge Robe
(18534, 248766, 248767), -- Rod of the Ogre Magi
(18537, 248802, 248803), -- Counterattack Lodestone
(18538, 248814, 248815), -- Treant's Bane
(23171, 1523171, 1623171), -- The Axe of Severing
(23173, 1523173, 1623173), -- Abomination Skin Leggings
(23177, 1523177, 1623177), -- Lady Falther'ess' Finger
(23178, 1523178, 1623178); -- Mantle of Lady Falther'ess

-- 2. Rebuild Dungeon Spoils (Heroic 1202039) and (Mythic 1027965) from coa_dungeon_loot_variant
-- (Epic items only, including Vaults, Road, Blackrock Caverns, Shared Loot, Gordok Tribute, Sever/Falther'ess).
DELETE FROM `reference_loot_template` WHERE `Entry` = 1202039;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT DISTINCT 1202039, `v`.`heroic_item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon Spoils (Heroic) - Heroic dungeon item'
FROM `coa_dungeon_loot_variant` `v`
JOIN `item_template` `i` ON `i`.`entry` = `v`.`heroic_item`
WHERE `v`.`heroic_item` > 0 AND `i`.`Quality` >= 4;

DELETE FROM `reference_loot_template` WHERE `Entry` = 1027965;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT DISTINCT 1027965, `v`.`mythic_item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon Spoils (Mythic) - Mythic dungeon item'
FROM `coa_dungeon_loot_variant` `v`
JOIN `item_template` `i` ON `i`.`entry` = `v`.`mythic_item`
WHERE `v`.`mythic_item` > 0 AND `i`.`Quality` >= 4;

-- 3. Stormwind Stockade Mythic bosses (Dextren Ward, Targorr the Dread, Hamhock): roll Mythic dungeon item pool
DELETE FROM `creature_loot_template` WHERE `Entry` IN (201663, 201696, 201717) AND `Item` = 1027965;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(201663, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Dextren Ward (Mythic) - (ReferenceTable) Mythic dungeon item'),
(201696, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Targorr the Dread (Mythic) - (ReferenceTable) Mythic dungeon item'),
(201717, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Hamhock (Mythic) - (ReferenceTable) Mythic dungeon item');

-- 4. Missing Heroic/Mythic creature_template entries (Veng Heroic, Maraudos, Gahz'rilla)

-- Veng (Heroic)
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
SELECT 113738, 0, 0, 0, `b`.`KillCredit1`, `b`.`KillCredit2`, `b`.`name`, `b`.`subname`, `b`.`IconName`, `b`.`gossip_menu_id`, 63, 63, `b`.`exp`, `b`.`faction`, `b`.`npcflag`, `b`.`speed_walk`, `b`.`speed_run`, `b`.`speed_swim`, `b`.`speed_flight`, `b`.`detection_range`, `b`.`rank`, `b`.`dmgschool`, 20.95, `b`.`BaseAttackTime`, `b`.`RangeAttackTime`, `b`.`BaseVariance`, `b`.`RangeVariance`, `b`.`unit_class`, `b`.`unit_flags`, `b`.`unit_flags2`, `b`.`dynamicflags`, `b`.`family`, `b`.`type`, `b`.`type_flags`, 113738, `b`.`pickpocketloot`, `b`.`skinloot`, `b`.`PetSpellDataId`, `b`.`VehicleId`, `b`.`mingold`, `b`.`maxgold`, '', `b`.`MovementType`, `b`.`HoverHeight`, `b`.`HealthModifier`, `b`.`ManaModifier`, `b`.`ArmorModifier`, `b`.`ExperienceModifier`, `b`.`RacialLeader`, `b`.`movementId`, `b`.`RegenHealth`, `b`.`CreatureImmunitiesId`, `b`.`flags_extra`, '', `b`.`VerifiedBuild`
FROM `creature_template` `b` WHERE `b`.`entry` = 13738
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `minlevel` = 63, `maxlevel` = 63, `DamageModifier` = 20.95, `lootid` = 113738, `AIName` = '', `ScriptName` = '';

-- Maraudos (Heroic)
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
SELECT 113739, 0, 0, 0, `b`.`KillCredit1`, `b`.`KillCredit2`, `b`.`name`, `b`.`subname`, `b`.`IconName`, `b`.`gossip_menu_id`, 63, 63, `b`.`exp`, `b`.`faction`, `b`.`npcflag`, `b`.`speed_walk`, `b`.`speed_run`, `b`.`speed_swim`, `b`.`speed_flight`, `b`.`detection_range`, `b`.`rank`, `b`.`dmgschool`, 20.81, `b`.`BaseAttackTime`, `b`.`RangeAttackTime`, `b`.`BaseVariance`, `b`.`RangeVariance`, `b`.`unit_class`, `b`.`unit_flags`, `b`.`unit_flags2`, `b`.`dynamicflags`, `b`.`family`, `b`.`type`, `b`.`type_flags`, 113739, `b`.`pickpocketloot`, `b`.`skinloot`, `b`.`PetSpellDataId`, `b`.`VehicleId`, `b`.`mingold`, `b`.`maxgold`, '', `b`.`MovementType`, `b`.`HoverHeight`, `b`.`HealthModifier`, `b`.`ManaModifier`, `b`.`ArmorModifier`, `b`.`ExperienceModifier`, `b`.`RacialLeader`, `b`.`movementId`, `b`.`RegenHealth`, `b`.`CreatureImmunitiesId`, `b`.`flags_extra`, '', `b`.`VerifiedBuild`
FROM `creature_template` `b` WHERE `b`.`entry` = 13739
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `minlevel` = 63, `maxlevel` = 63, `DamageModifier` = 20.81, `lootid` = 113739, `AIName` = '', `ScriptName` = '';

-- Maraudos (Mythic)
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
SELECT 213739, 0, 0, 0, `b`.`KillCredit1`, `b`.`KillCredit2`, `b`.`name`, `b`.`subname`, `b`.`IconName`, `b`.`gossip_menu_id`, 63, 63, `b`.`exp`, `b`.`faction`, `b`.`npcflag`, `b`.`speed_walk`, `b`.`speed_run`, `b`.`speed_swim`, `b`.`speed_flight`, `b`.`detection_range`, `b`.`rank`, `b`.`dmgschool`, 44.87, `b`.`BaseAttackTime`, `b`.`RangeAttackTime`, `b`.`BaseVariance`, `b`.`RangeVariance`, `b`.`unit_class`, `b`.`unit_flags`, `b`.`unit_flags2`, `b`.`dynamicflags`, `b`.`family`, `b`.`type`, `b`.`type_flags`, 213739, `b`.`pickpocketloot`, `b`.`skinloot`, `b`.`PetSpellDataId`, `b`.`VehicleId`, `b`.`mingold`, `b`.`maxgold`, '', `b`.`MovementType`, `b`.`HoverHeight`, `b`.`HealthModifier`, `b`.`ManaModifier`, `b`.`ArmorModifier`, `b`.`ExperienceModifier`, `b`.`RacialLeader`, `b`.`movementId`, `b`.`RegenHealth`, `b`.`CreatureImmunitiesId`, `b`.`flags_extra`, '', `b`.`VerifiedBuild`
FROM `creature_template` `b` WHERE `b`.`entry` = 13739
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `minlevel` = 63, `maxlevel` = 63, `DamageModifier` = 44.87, `lootid` = 213739, `AIName` = '', `ScriptName` = '';

-- Gahz'rilla (Heroic)
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
SELECT 107273, 0, 0, 0, `b`.`KillCredit1`, `b`.`KillCredit2`, `b`.`name`, `b`.`subname`, `b`.`IconName`, `b`.`gossip_menu_id`, 63, 63, `b`.`exp`, `b`.`faction`, `b`.`npcflag`, `b`.`speed_walk`, `b`.`speed_run`, `b`.`speed_swim`, `b`.`speed_flight`, `b`.`detection_range`, `b`.`rank`, `b`.`dmgschool`, 18.38, `b`.`BaseAttackTime`, `b`.`RangeAttackTime`, `b`.`BaseVariance`, `b`.`RangeVariance`, `b`.`unit_class`, `b`.`unit_flags`, `b`.`unit_flags2`, `b`.`dynamicflags`, `b`.`family`, `b`.`type`, `b`.`type_flags`, 107273, `b`.`pickpocketloot`, `b`.`skinloot`, `b`.`PetSpellDataId`, `b`.`VehicleId`, `b`.`mingold`, `b`.`maxgold`, '', `b`.`MovementType`, `b`.`HoverHeight`, `b`.`HealthModifier`, `b`.`ManaModifier`, `b`.`ArmorModifier`, `b`.`ExperienceModifier`, `b`.`RacialLeader`, `b`.`movementId`, `b`.`RegenHealth`, `b`.`CreatureImmunitiesId`, `b`.`flags_extra`, '', `b`.`VerifiedBuild`
FROM `creature_template` `b` WHERE `b`.`entry` = 7273
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `minlevel` = 63, `maxlevel` = 63, `DamageModifier` = 18.38, `lootid` = 107273, `AIName` = '', `ScriptName` = '';

-- Gahz'rilla (Mythic)
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
SELECT 207273, 0, 0, 0, `b`.`KillCredit1`, `b`.`KillCredit2`, `b`.`name`, `b`.`subname`, `b`.`IconName`, `b`.`gossip_menu_id`, 63, 63, `b`.`exp`, `b`.`faction`, `b`.`npcflag`, `b`.`speed_walk`, `b`.`speed_run`, `b`.`speed_swim`, `b`.`speed_flight`, `b`.`detection_range`, `b`.`rank`, `b`.`dmgschool`, 39.32, `b`.`BaseAttackTime`, `b`.`RangeAttackTime`, `b`.`BaseVariance`, `b`.`RangeVariance`, `b`.`unit_class`, `b`.`unit_flags`, `b`.`unit_flags2`, `b`.`dynamicflags`, `b`.`family`, `b`.`type`, `b`.`type_flags`, 207273, `b`.`pickpocketloot`, `b`.`skinloot`, `b`.`PetSpellDataId`, `b`.`VehicleId`, `b`.`mingold`, `b`.`maxgold`, '', `b`.`MovementType`, `b`.`HoverHeight`, `b`.`HealthModifier`, `b`.`ManaModifier`, `b`.`ArmorModifier`, `b`.`ExperienceModifier`, `b`.`RacialLeader`, `b`.`movementId`, `b`.`RegenHealth`, `b`.`CreatureImmunitiesId`, `b`.`flags_extra`, '', `b`.`VerifiedBuild`
FROM `creature_template` `b` WHERE `b`.`entry` = 7273
ON DUPLICATE KEY UPDATE `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `minlevel` = 63, `maxlevel` = 63, `DamageModifier` = 39.32, `lootid` = 207273, `AIName` = '', `ScriptName` = '';

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (113738, 113739, 107273);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT `m`.`CreatureID` + 100000, `m`.`Idx`, `m`.`CreatureDisplayID`, `m`.`DisplayScale`, `m`.`Probability`, `m`.`VerifiedBuild`
FROM `creature_template_model` `m` WHERE `m`.`CreatureID` IN (13738, 13739, 7273);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (213739, 207273);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT `m`.`CreatureID` + 200000, `m`.`Idx`, `m`.`CreatureDisplayID`, `m`.`DisplayScale`, `m`.`Probability`, `m`.`VerifiedBuild`
FROM `creature_template_model` `m` WHERE `m`.`CreatureID` IN (13739, 7273);

DELETE FROM `creature_template_addon` WHERE `entry` IN (113738, 113739, 107273);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT `a`.`entry` + 100000, `a`.`path_id`, `a`.`mount`, `a`.`bytes1`, `a`.`bytes2`, `a`.`emote`, `a`.`visibilityDistanceType`, `a`.`auras`
FROM `creature_template_addon` `a` WHERE `a`.`entry` IN (13738, 13739, 7273);

DELETE FROM `creature_template_addon` WHERE `entry` IN (213739, 207273);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT `a`.`entry` + 200000, `a`.`path_id`, `a`.`mount`, `a`.`bytes1`, `a`.`bytes2`, `a`.`emote`, `a`.`visibilityDistanceType`, `a`.`auras`
FROM `creature_template_addon` `a` WHERE `a`.`entry` IN (13739, 7273);

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (113738, 113739, 107273);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`)
SELECT `s`.`CreatureID` + 100000, `s`.`Index`, `s`.`Spell`, `s`.`VerifiedBuild`
FROM `creature_template_spell` `s` WHERE `s`.`CreatureID` IN (13738, 13739, 7273);

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (213739, 207273);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`)
SELECT `s`.`CreatureID` + 200000, `s`.`Index`, `s`.`Spell`, `s`.`VerifiedBuild`
FROM `creature_template_spell` `s` WHERE `s`.`CreatureID` IN (13739, 7273);

UPDATE `creature_template` SET `difficulty_entry_1` = 113738 WHERE `entry` = 13738;
UPDATE `creature_template` SET `difficulty_entry_1` = 113739, `difficulty_entry_2` = 213739 WHERE `entry` = 13739;
UPDATE `creature_template` SET `difficulty_entry_1` = 107273, `difficulty_entry_2` = 207273 WHERE `entry` = 7273;

-- 5. Heroic and Mythic creature_loot_template for Bazzalan, Gahz'rilla, and the 9 bosses/rares
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (
    103872, 105708, 105912, 106168, 107273, 107797, 110080, 111519, 112902, 113738, 113739,
    203872, 205708, 205912, 206168, 207273, 207797, 210080, 211519, 212902, 213738, 213739
);
DELETE FROM `creature_loot_template` WHERE `Entry` IN (
    103872, 105708, 105912, 106168, 107273, 107797, 110080, 111519, 112902, 113738, 113739,
    203872, 205708, 205912, 206168, 207273, 207797, 210080, 211519, 212902, 213738, 213739
);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(103872, 1556641, 0, 0, 0, 1, 1, 1, 1, 'Captain Midwinter (Heroic) - Haunting Blade'),
(103872, 1556642, 0, 0, 0, 1, 1, 1, 1, 'Captain Midwinter (Heroic) - Phantom Armor'),
(103872, 57610, 0, 1, 0, 1, 0, 1, 1, 'Captain Midwinter (Heroic) - Sigil of Deathsworn Captain'),
(203872, 1656641, 0, 0, 0, 1, 1, 1, 1, 'Captain Midwinter (Mythic) - Haunting Blade'),
(203872, 1656642, 0, 0, 0, 1, 1, 1, 1, 'Captain Midwinter (Mythic) - Phantom Armor'),
(203872, 57610, 0, 1, 0, 1, 0, 1, 1, 'Captain Midwinter (Mythic) - Sigil of Deathsworn Captain'),
(105912, 1555243, 0, 0, 0, 1, 1, 1, 1, 'Brightwing (Heroic) - Firebelcher'),
(105912, 1556632, 0, 0, 0, 1, 1, 1, 1, 'Brightwing (Heroic) - Feyscale Cloak'),
(105912, 6443, 0, 80, 1, 1, 0, 1, 1, 'Brightwing (Heroic) - Deviate Hide'),
(105912, 58212, 0, 1, 0, 1, 0, 1, 1, 'Brightwing (Heroic) - Sigil of Deviate Faerie Dragon'),
(105912, 1180233, 0, 1, 0, 1, 0, 1, 1, 'Brightwing (Heroic) - Draconic Warhorn: Deviate Faerie Dragon'),
(205912, 1655243, 0, 0, 0, 1, 1, 1, 1, 'Brightwing (Mythic) - Firebelcher'),
(205912, 1656632, 0, 0, 0, 1, 1, 1, 1, 'Brightwing (Mythic) - Feyscale Cloak'),
(205912, 6443, 0, 80, 1, 1, 0, 1, 1, 'Brightwing (Mythic) - Deviate Hide'),
(205912, 58212, 0, 1, 0, 1, 0, 1, 1, 'Brightwing (Mythic) - Sigil of Deviate Faerie Dragon'),
(205912, 1180233, 0, 1, 0, 1, 0, 1, 1, 'Brightwing (Mythic) - Draconic Warhorn: Deviate Faerie Dragon'),
(107273, 1559467, 0, 0, 0, 1, 1, 1, 1, 'Gahz''rilla (Heroic) - Gahz''rilla Fang'),
(107273, 1559469, 0, 0, 0, 1, 1, 1, 1, 'Gahz''rilla (Heroic) - Gahz''rilla Scale Armor'),
(107273, 8707, 0, 100, 1, 1, 0, 1, 1, 'Gahz''rilla (Heroic) - Gahz''rilla''s Electrified Scale'),
(107273, 58863, 0, 1, 0, 1, 0, 1, 1, 'Gahz''rilla (Heroic) - Sigil of Gahz''rilla'),
(207273, 1659467, 0, 0, 0, 1, 1, 1, 1, 'Gahz''rilla (Mythic) - Gahz''rilla Fang'),
(207273, 1659469, 0, 0, 0, 1, 1, 1, 1, 'Gahz''rilla (Mythic) - Gahz''rilla Scale Armor'),
(207273, 8707, 0, 100, 1, 1, 0, 1, 1, 'Gahz''rilla (Mythic) - Gahz''rilla''s Electrified Scale'),
(207273, 58863, 0, 1, 0, 1, 0, 1, 1, 'Gahz''rilla (Mythic) - Sigil of Gahz''rilla'),
(111519, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Bazzalan (Heroic) - (ReferenceTable) Heroic dungeon item'),
(111519, 59970, 0, 1, 0, 1, 0, 1, 1, 'Bazzalan (Heroic) - Sigil of Bazzalan'),
(211519, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Bazzalan (Mythic) - (ReferenceTable) Mythic dungeon item'),
(211519, 59970, 0, 1, 0, 1, 0, 1, 1, 'Bazzalan (Mythic) - Sigil of Bazzalan'),
(106168, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Roogug (Heroic) - (ReferenceTable) Heroic dungeon item'),
(106168, 5825, 0, 10, 1, 1, 0, 1, 1, 'Roogug (Heroic) - Treshala''s Pendant'),
(106168, 6841, 0, 100, 1, 1, 0, 1, 1, 'Roogug (Heroic) - Vial of Phlogiston'),
(206168, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Roogug (Mythic) - (ReferenceTable) Mythic dungeon item'),
(206168, 5825, 0, 10, 1, 1, 0, 1, 1, 'Roogug (Mythic) - Treshala''s Pendant'),
(206168, 6841, 0, 100, 1, 1, 0, 1, 1, 'Roogug (Mythic) - Vial of Phlogiston'),
(112902, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Lorgus Jett (Heroic) - (ReferenceTable) Heroic dungeon item'),
(112902, 60010, 0, 1, 0, 1, 0, 1, 1, 'Lorgus Jett (Heroic) - Sigil of Lorgus Jett'),
(212902, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Lorgus Jett (Mythic) - (ReferenceTable) Mythic dungeon item'),
(212902, 60010, 0, 1, 0, 1, 0, 1, 1, 'Lorgus Jett (Mythic) - Sigil of Lorgus Jett'),
(105708, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Spawn of Hakkar (Heroic) - (ReferenceTable) Heroic dungeon item'),
(105708, 57660, 0, 1, 0, 1, 0, 1, 1, 'Spawn of Hakkar (Heroic) - Sigil of Spawn of Hakkar'),
(105708, 79818, 0, 1, 0, 1, 0, 1, 1, 'Spawn of Hakkar (Heroic) - Beastmaster''s Whistle: Spawn of Hakkar'),
(205708, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Spawn of Hakkar (Mythic) - (ReferenceTable) Mythic dungeon item'),
(205708, 57660, 0, 1, 0, 1, 0, 1, 1, 'Spawn of Hakkar (Mythic) - Sigil of Spawn of Hakkar'),
(205708, 79818, 0, 1, 0, 1, 0, 1, 1, 'Spawn of Hakkar (Mythic) - Beastmaster''s Whistle: Spawn of Hakkar'),
(107797, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Ruuzlu (Heroic) - (ReferenceTable) Heroic dungeon item'),
(107797, 8623, 0, 0.9, 0, 1, 0, 1, 1, 'Ruuzlu (Heroic) - OOX-17/TN Distress Beacon'),
(107797, 9523, 0, 55, 1, 1, 0, 2, 5, 'Ruuzlu (Heroic) - Troll Temper'),
(207797, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Ruuzlu (Mythic) - (ReferenceTable) Mythic dungeon item'),
(207797, 8623, 0, 0.9, 0, 1, 0, 1, 1, 'Ruuzlu (Mythic) - OOX-17/TN Distress Beacon'),
(207797, 9523, 0, 55, 1, 1, 0, 2, 5, 'Ruuzlu (Mythic) - Troll Temper'),
(110080, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Sandarr Dunereaver (Heroic) - (ReferenceTable) Heroic dungeon item'),
(110080, 8623, 0, 1, 0, 1, 0, 1, 1, 'Sandarr Dunereaver (Heroic) - OOX-17/TN Distress Beacon'),
(110080, 9523, 0, 55, 1, 1, 0, 1, 1, 'Sandarr Dunereaver (Heroic) - Troll Temper'),
(110080, 59866, 0, 1, 0, 1, 0, 1, 1, 'Sandarr Dunereaver (Heroic) - Sigil of Sandarr Dunereaver'),
(210080, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Sandarr Dunereaver (Mythic) - (ReferenceTable) Mythic dungeon item'),
(210080, 8623, 0, 1, 0, 1, 0, 1, 1, 'Sandarr Dunereaver (Mythic) - OOX-17/TN Distress Beacon'),
(210080, 9523, 0, 55, 1, 1, 0, 1, 1, 'Sandarr Dunereaver (Mythic) - Troll Temper'),
(210080, 59866, 0, 1, 0, 1, 0, 1, 1, 'Sandarr Dunereaver (Mythic) - Sigil of Sandarr Dunereaver'),
(113738, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Veng (Heroic) - (ReferenceTable) Heroic dungeon item'),
(113738, 17684, 0, 80, 1, 1, 0, 1, 1, 'Veng (Heroic) - Theradric Crystal Carving'),
(113738, 17765, 0, 100, 0, 1, 0, 1, 1, 'Veng (Heroic) - Gem of the Fifth Khan'),
(213738, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Veng (Mythic) - (ReferenceTable) Mythic dungeon item'),
(213738, 17684, 0, 80, 1, 1, 0, 1, 1, 'Veng (Mythic) - Theradric Crystal Carving'),
(213738, 17765, 0, 100, 0, 1, 0, 1, 1, 'Veng (Mythic) - Gem of the Fifth Khan'),
(113739, 1202039, 1202039, 100, 0, 1, 0, 1, 1, 'Maraudos (Heroic) - (ReferenceTable) Heroic dungeon item'),
(113739, 17684, 0, 80, 1, 1, 0, 1, 1, 'Maraudos (Heroic) - Theradric Crystal Carving'),
(113739, 17764, 0, 100, 0, 1, 0, 1, 1, 'Maraudos (Heroic) - Gem of the Fourth Khan'),
(213739, 1027965, 1027965, 100, 0, 1, 0, 1, 1, 'Maraudos (Mythic) - (ReferenceTable) Mythic dungeon item'),
(213739, 17684, 0, 80, 1, 1, 0, 1, 1, 'Maraudos (Mythic) - Theradric Crystal Carving'),
(213739, 17764, 0, 100, 0, 1, 0, 1, 1, 'Maraudos (Mythic) - Gem of the Fourth Khan');

-- 6. Edrim Skysong (npc_vendor 9416001-9416016): add the 80 missing Epic Mythic items
DELETE FROM `npc_vendor` WHERE `entry` BETWEEN 9416001 AND 9416016 AND `item` IN (
    248221, 248247, 248273, 248286, 248299, 248407, 248455, 248467, 248707, 248731,
    248743, 248767, 248803, 248815, 277945, 278091, 278151, 278211, 278797, 279033,
    279274, 279335, 279484, 280773, 281806, 282127, 282553, 283111, 283952, 283995,
    284201, 285161, 285269, 285342, 286461, 287868, 289304, 290013, 290557, 291950,
    291993, 292246, 292334, 292377, 292420, 292561, 292667, 292710, 292765, 292862,
    293564, 294231, 294813, 294921, 295372, 295415, 295458, 295501, 295544, 295587,
    295636, 295759, 295802, 297226, 297651, 297694, 298300, 298343, 298386, 298465,
    298903, 1623169, 1623170, 1623171, 1623173, 1623177, 1623178, 2248087, 2248299, 2448087
);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(9416014, 301, 248221, 0, 0, 11085, NULL), -- Mud Stained Boots
(9416005, 301, 248247, 0, 0, 11105, NULL), -- Hyena Hide Jerkin
(9416001, 301, 248273, 0, 0, 11105, NULL), -- Scarab Plate Helm
(9416008, 301, 248286, 0, 0, 11240, NULL), -- Skullcracking Mace
(9416010, 301, 248299, 0, 0, 11120, NULL), -- Ogre Toothpick Shooter
(9416004, 301, 248407, 0, 0, 11085, NULL), -- Redoubt Cloak
(9416009, 301, 248455, 0, 0, 11120, NULL), -- Barrier Shield
(9416015, 301, 248467, 0, 0, 11095, NULL), -- Tarnished Elven Ring
(9416012, 301, 248707, 0, 0, 11085, NULL), -- Elemental Plate Girdle
(9416008, 302, 248731, 0, 0, 11240, NULL), -- Unyielding Maul
(9416005, 302, 248743, 0, 0, 11105, NULL), -- Mindsurge Robe
(9416008, 303, 248767, 0, 0, 11240, NULL), -- Rod of the Ogre Magi
(9416016, 301, 248803, 0, 0, 11095, NULL), -- Counterattack Lodestone
(9416008, 304, 248815, 0, 0, 11240, NULL), -- Treant''s Bane
(9416001, 302, 277945, 0, 0, 11105, NULL), -- Withered Faith Cowl
(9416003, 301, 278091, 0, 0, 11105, NULL), -- Mantle of Caged Light
(9416005, 303, 278151, 0, 0, 11105, NULL), -- Hollow Glow Robe
(9416014, 302, 278211, 0, 0, 11085, NULL), -- Ancient Sandals
(9416006, 301, 278797, 0, 0, 11085, NULL), -- Faithful Servant''s Wristwraps
(9416001, 303, 279033, 0, 0, 11105, NULL), -- Hood of Remorse
(9416003, 302, 279274, 0, 0, 11105, NULL), -- Shoulders of the Mad Gleam
(9416005, 304, 279335, 0, 0, 11105, NULL), -- Broken Thought Jerkin
(9416012, 302, 279484, 0, 0, 11085, NULL), -- Dark Veil Girdle
(9416013, 301, 280773, 0, 0, 11105, NULL), -- Voodoo Edge Britches
(9416014, 303, 281806, 0, 0, 11085, NULL), -- Boots of the Rotting Throne
(9416006, 302, 282127, 0, 0, 11085, NULL), -- Bindings of the Broken Promise
(9416011, 301, 282553, 0, 0, 11085, NULL), -- Gloves of the Nocturnal Breath
(9416001, 304, 283111, 0, 0, 11105, NULL), -- Helm of Eternal Penance
(9416003, 303, 283952, 0, 0, 11105, NULL), -- Spaulders of the Whispering Flame
(9416005, 305, 283995, 0, 0, 11105, NULL), -- Vest of the Broken Horizon
(9416012, 303, 284201, 0, 0, 11085, NULL), -- Slumbering Voice Belt
(9416013, 302, 285161, 0, 0, 11105, NULL), -- Legguards of Spiritual Hunger
(9416014, 304, 285269, 0, 0, 11085, NULL), -- Greaves of the Funeral Judgement
(9416006, 303, 285342, 0, 0, 11085, NULL), -- Bracers of Reincarnation
(9416011, 302, 286461, 0, 0, 11085, NULL), -- Gauntlets of the Avid Spawn
(9416001, 305, 287868, 0, 0, 11105, NULL), -- Helm of Divine Silence
(9416003, 304, 289304, 0, 0, 11105, NULL), -- Hollow Ore Pauldrons
(9416005, 306, 290013, 0, 0, 11105, NULL), -- Breastplate of the Broken Echo
(9416012, 304, 290557, 0, 0, 11085, NULL), -- Belt of the Earthly Echo
(9416013, 303, 291950, 0, 0, 11105, NULL), -- Consumed Spirit Legplates
(9416014, 305, 291993, 0, 0, 11085, NULL), -- Sabatons of the Lost Dominion
(9416006, 304, 292246, 0, 0, 11085, NULL), -- Vambraces of Innate Hunger
(9416011, 303, 292334, 0, 0, 11085, NULL), -- Devourer''s Gauntlets
(9416015, 302, 292377, 0, 0, 11095, NULL), -- Band of the Three Voices
(9416015, 303, 292420, 0, 0, 11095, NULL), -- Ring of Tribal Whispers
(9416015, 304, 292561, 0, 0, 11095, NULL), -- Loop of the Ancient Pact
(9416015, 305, 292667, 0, 0, 11095, NULL), -- Seal of Silent Temptation
(9416002, 301, 292710, 0, 0, 11095, NULL), -- Amulet of the Inner Dusk
(9416002, 302, 292765, 0, 0, 11095, NULL), -- Gorget of the Broken Veil
(9416002, 303, 292862, 0, 0, 11095, NULL), -- Pendant of Shattered Prayers
(9416002, 304, 293564, 0, 0, 11095, NULL), -- Chain of Silent Hunger
(9416004, 302, 294231, 0, 0, 11085, NULL), -- Mutated Heart Cloak
(9416004, 303, 294813, 0, 0, 11085, NULL), -- Cloak of the Other Side
(9416004, 304, 294921, 0, 0, 11085, NULL), -- Cape of the Last Feast
(9416004, 305, 295372, 0, 0, 11085, NULL), -- Cloak of the Last Confessor
(9416007, 301, 295415, 0, 0, 11120, NULL), -- Deceiver''s Sigh
(9416008, 305, 295458, 0, 0, 11240, NULL), -- Mace of the Dauntless Jailer
(9416009, 302, 295501, 0, 0, 11120, NULL), -- Skull of the Former King
(9416008, 306, 295544, 0, 0, 11240, NULL), -- Excascepter of King Darkveil
(9416010, 302, 295587, 0, 0, 11120, NULL), -- Dark Instinct
(9416007, 302, 295636, 0, 0, 11120, NULL), -- Glaive of the Bat God
(9416007, 303, 295759, 0, 0, 11120, NULL), -- Edict of the Sinister King
(9416009, 303, 295802, 0, 0, 11120, NULL), -- Emblem of the Spider Goddess
(9416007, 304, 297226, 0, 0, 11120, NULL), -- Fang of the Chimeric Embryo
(9416004, 306, 297651, 0, 0, 11085, NULL), -- Ancient Sigh Cloak
(9416015, 306, 297694, 0, 0, 11095, NULL), -- Forgotten Sin Ring
(9416002, 305, 298300, 0, 0, 11095, NULL), -- Offered Flame Necklace
(9416008, 307, 298343, 0, 0, 11240, NULL), -- Cutter of the Spawn
(9416015, 307, 298386, 0, 0, 11095, NULL), -- Signet of Burning Shadows
(9416002, 306, 298465, 0, 0, 11095, NULL), -- Talisman of the Inner Echo
(9416004, 307, 298903, 0, 0, 11085, NULL), -- Cape of the Azure Whisper
(9416002, 307, 1623169, 0, 0, 11095, NULL), -- Scorn''s Icy Choker
(9416011, 304, 1623170, 0, 0, 11085, NULL), -- The Frozen Clutch
(9416008, 308, 1623171, 0, 0, 11240, NULL), -- The Axe of Severing
(9416013, 304, 1623173, 0, 0, 11105, NULL), -- Abomination Skin Leggings
(9416010, 303, 1623177, 0, 0, 11120, NULL), -- Lady Falther''ess'' Finger
(9416004, 308, 1623178, 0, 0, 11085, NULL), -- Mantle of Lady Falther''ess
(9416015, 308, 2248087, 0, 0, 11095, NULL), -- Gordok Knuckleband
(9416010, 304, 2248299, 0, 0, 11120, NULL), -- Oversimplified Stick Chucker
(9416015, 309, 2448087, 0, 0, 11095, NULL); -- Flattened Elven Ring

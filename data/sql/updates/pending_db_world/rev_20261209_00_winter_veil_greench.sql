INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `speed_walk`, `speed_run`, `speed_flight`, `rank`, `DamageModifier`, `BaseAttackTime`, `unit_class`, `unit_flags`, `type`,
  `HealthModifier`, `RegenHealth`, `type_flags`, `flags_extra`, `ScriptName`, `CreatureImmunitiesId`) VALUES
(9426000, 'The Abominable Greench', 'Thief of Winter Veil', 0, 63, 63, 0, 14, 0, 1.2, 1.14286, 1.5, 3, 18.4, 2000, 1, 0, 1, 1, 0, 44, 513, 'boss_winter_veil_greench', -346),
(9426001, 'Greatfather Winter', '', 0, 60, 60, 0, 35, 1, 1, 1.14286, 1, 0, 1, 2000, 1, 0, 7, 1, 1, 0, 2, 'npc_greench_greatfather_winter', 0),
(9426002, 'Stolen Sleigh', '', 0, 63, 63, 0, 35, 0, 1, 1.14286, 2.5, 0, 1, 2000, 1, 33554434, 10, 1, 1, 0, 2, 'npc_greench_sleigh', 0),
(9426003, 'Metzen the Reindeer', '', 0, 60, 60, 0, 35, 0, 1, 1.14286, 2.5, 0, 1, 2000, 1, 2, 1, 1, 1, 0, 2, 'npc_greench_reindeer', 0),
(9426004, 'Harnessed Reindeer', '', 0, 60, 60, 0, 35, 0, 1, 1.14286, 2.5, 0, 1, 2000, 1, 2, 1, 1, 1, 0, 2, 'npc_greench_reindeer', 0),
(9426005, 'Harnessed Reindeer', '', 0, 60, 60, 0, 35, 0, 1, 1.14286, 2.5, 0, 1, 2000, 1, 2, 1, 1, 1, 0, 2, 'npc_greench_reindeer', 0),
(9426006, 'Harnessed Reindeer', '', 0, 60, 60, 0, 35, 0, 1, 1.14286, 2.5, 0, 1, 2000, 1, 2, 1, 1, 1, 0, 2, 'npc_greench_reindeer', 0),
(9426007, 'Freed Reindeer', '', 0, 62, 62, 0, 250, 0, 1, 1.4, 1, 1, 4, 2000, 1, 0, 1, 20, 1, 0, 0, 'npc_greench_freed_reindeer', 0),
(9426008, 'Goblin Bomb-Bot', '', 0, 61, 61, 0, 14, 0, 0.48, 0.457143, 1, 0, 1, 2000, 1, 0, 9, 1, 0, 0, 0, 'npc_greench_bomb_bot', 0),
(9426009, 'Wrapped Present', '', 0, 61, 61, 0, 14, 0, 1, 1.14286, 0, 0, 0, 2000, 1, 0, 10, 8, 0, 0, 0, 'npc_greench_wrapped_present', 0),
(9426010, 'Little Greench', '', 0, 1, 1, 0, 188, 0, 1, 1.14286, 1, 0, 1, 2000, 1, 0, 12, 1, 1, 0, 0, '', 0),
(9426011, 'Present Bomb', '', 0, 61, 61, 0, 14, 0, 1, 1.14286, 0, 0, 0, 2000, 1, 33554434, 10, 1, 0, 0, 2, 'npc_greench_present_bomb', 0),
(9426012, 'Greench Gremlin', '', 0, 61, 61, 0, 14, 0, 1.2, 1.6, 1, 0, 1, 1500, 1, 0, 3, 1, 1, 0, 0, 'npc_greench_wave_mob', 0),
(9426013, 'Abominable Brute', '', 0, 62, 62, 0, 14, 0, 1, 1.14286, 1, 1, 1, 2000, 1, 0, 1, 1, 1, 0, 0, 'npc_greench_wave_mob', 0),
(9426014, 'Grumpy Snowman', '', 0, 61, 61, 0, 14, 0, 1, 1.14286, 1, 0, 1, 2000, 8, 0, 4, 1, 1, 0, 0, 'npc_greench_wave_mob', 0),
(9426016, 'Present Bomb Ring', '', 0, 61, 61, 0, 35, 0, 1, 1.14286, 0, 0, 0, 2000, 1, 33554434, 10, 1, 0, 0, 2, '', 0),
(9426015, 'Stolen Sleigh', '', 0, 63, 63, 0, 35, 0, 1, 1.14286, 2.5, 0, 1, 2000, 1, 33554434, 10, 1, 1, 0, 2, 'npc_greench_sleigh_body', 0) ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `speed_flight` = VALUES(`speed_flight`), `rank` = VALUES(`rank`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `type` = VALUES(`type`), `HealthModifier` = VALUES(`HealthModifier`), `RegenHealth` = VALUES(`RegenHealth`), `type_flags` = VALUES(`type_flags`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`);

DELETE FROM `npc_text` WHERE `ID` = 9426000;
INSERT INTO `npc_text` (`ID`, `text0_0`, `Probability0`) VALUES
(9426000, 'The Greench is circling over the lake in my stolen sleigh, with my reindeer in harness! Strike him out of the sky and his goons will come for you. When he swoops low, grab a Candy Cane Lasso and pull my reindeer free.', 1);

DELETE FROM `creature_display_preset` WHERE `entry` = 9426001;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(9426001, 49, 1, 0, 1, 1, 10, 5, 14, 4, 0, 68169, 0, 0, 68170, 68171, 68172, 68173, 0, 21720, 0, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 9426000 AND 9426099;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9426000, 0, 39224, 10, 1, 0),
(9426001, 0, 49, 1, 1, 0),
(9426002, 0, 126530, 1, 1, 0),
(9426003, 0, 126531, 1, 1, 0),
(9426004, 0, 126531, 1, 1, 0),
(9426005, 0, 126531, 1, 1, 0),
(9426006, 0, 126531, 1, 1, 0),
(9426007, 0, 126531, 1, 1, 0),
(9426008, 0, 49278, 1, 1, 0),
(9426009, 0, 38562, 2.5, 1, 0),
(9426011, 0, 406600, 1.2, 1, 0),
(9426010, 0, 39224, 1, 1, 0),
(9426012, 0, 10818, 1, 1, 0),
(9426013, 0, 10579, 1.2, 1, 0),
(9426014, 0, 13730, 1, 1, 0),
(9426015, 0, 126530, 1, 1, 0),
(9426016, 0, 9426001, 1, 1, 0);

DELETE FROM `creaturemodeldata_dbc` WHERE `ID` IN (9426000, 9426001);
INSERT INTO `creaturemodeldata_dbc` (`ID`, `Flags`, `ModelName`, `SizeClass`, `ModelScale`, `BloodID`, `FootprintTextureID`,
  `FootprintTextureLength`, `FootprintTextureWidth`, `FootprintParticleScale`, `FoleyMaterialID`, `FootstepShakeSize`,
  `DeathThudShakeSize`, `SoundID`, `CollisionWidth`, `CollisionHeight`, `MountHeight`, `GeoBoxMinX`, `GeoBoxMinY`, `GeoBoxMinZ`,
  `GeoBoxMaxX`, `GeoBoxMaxY`, `GeoBoxMaxZ`, `WorldEffectScale`, `AttachedEffectScale`, `MissileCollisionRadius`,
  `MissileCollisionPush`, `MissileCollisionRaise`) VALUES
(9426000, 0, 'creature\\sleigh\\sleighgreench.m2', 1, 1, -1, 1, 0, 0, 0, 0, 0, 0, 2579, 0.6944, 1.389, 0, -3.25008, -1.70939,
  0.002997, 11.0121, 1.78685, 4.15735, 1, 1, 0, 0, 0),
(9426001, 0, 'SPELLS\\red_circle_filled.M2', 0, 1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0.5, 0.5, 0, -4.0846, -4.0846,
  0.2778, 4.0846, 4.0846, 0.2778, 1, 1, 0, 0, 0);

DELETE FROM `creaturedisplayinfo_dbc` WHERE `ID` IN (9426000, 9426001);
INSERT INTO `creaturedisplayinfo_dbc` (`ID`, `ModelID`, `SoundID`, `ExtendedDisplayInfoID`, `CreatureModelScale`, `CreatureModelAlpha`,
  `TextureVariation_1`, `TextureVariation_2`, `TextureVariation_3`, `PortraitTextureName`, `BloodLevel`, `BloodID`, `NPCSoundID`,
  `ParticleColorID`, `CreatureGeosetData`, `ObjectEffectPackageID`) VALUES
(9426000, 9426000, 0, 0, 1, 255, '', '', '', '', 0, 0, 0, 0, 0, 0),
(9426001, 9426001, 0, 0, 1.89, 255, '', '', '', '', 0, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_movement` WHERE `CreatureId` BETWEEN 9426000 AND 9426099;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(9426002, 1, 1, 2, 0, 0, 0, 0),
(9426015, 1, 1, 2, 0, 0, 0, 0),
(9426003, 1, 1, 2, 0, 0, 0, 0),
(9426004, 1, 1, 2, 0, 0, 0, 0),
(9426005, 1, 1, 2, 0, 0, 0, 0),
(9426006, 1, 1, 2, 0, 0, 0, 0),
(9426009, 1, 0, 0, 1, 0, 0, 0),
(9426011, 1, 0, 0, 1, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` BETWEEN 9426000 AND 9426099;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(9426001, 1, 425948, 122503, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID` BETWEEN 9426000 AND 9426099;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(9426000, 0, 0, 'You''re too late! Every present in Azeroth belongs to ME now!', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench'),
(9426000, 1, 0, 'Reindeer! To me! Let us see how brave they are up here!', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench'),
(9426000, 2, 0, 'My sleigh! You broke my beautiful stolen sleigh!', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench'),
(9426000, 3, 0, 'Stop... stop! My heart... it feels... three sizes too big. Take them. Take the presents back.', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench'),
(9426000, 4, 0, 'Enough! Feel the full weight of winter!', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench'),
(9426001, 0, 0, 'Heroes of the Horde and the Alliance! The Greench has my sleigh and my reindeer. Please, help me get them back!', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench'),
(9426001, 1, 0, 'Thank you, friends. Winter Veil is saved! Take these gifts, you have more than earned them.', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench'),
(9426001, 2, 0, 'There he is! Knock him out of the sky, heroes, and free my reindeer!', 14, 0, 100, 0, 0, 0, 0, 2, 'Winter Veil Greench');

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(9426000, 5, 5253, 'Winter Veil Tree', '', '', '', 1, '', 'go_greench_tree', 0),
(9426001, 10, 178207, 'Candy Cane Lasso', '', '', '', 1.5, '', 'go_greench_candy_cane_pile', 0),
(9426002, 10, 5254, 'Suspicious Present', '', '', '', 1.5, '', 'go_greench_suspicious_present', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`), `size` = VALUES(`size`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `BuyCount`,
  `InventoryType`, `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`,
  `spellcooldown_1`, `bonding`, `description`, `Material`, `ScriptName`) VALUES
(9426000, 0, 8, -1, 'Candy Cane Lasso', 140904, 1, 64, 1, 0, 60, 60, 1, 1, 9426006, 0, -1, 1500, 1, 'Use on a harnessed reindeer while the sleigh swoops low.', 4, ''),
(9426001, 15, 0, -1, 'Greench''s Returned Present', 23742, 4, 4, 1, 0, 60, 60, 0, 1, 0, 0, 0, -1, 1, 'Stolen by the Greench, returned with interest.', 4, '') ON DUPLICATE KEY UPDATE `class` = VALUES(`class`), `subclass` = VALUES(`subclass`), `SoundOverrideSubclass` = VALUES(`SoundOverrideSubclass`), `name` = VALUES(`name`), `displayid` = VALUES(`displayid`), `Quality` = VALUES(`Quality`), `Flags` = VALUES(`Flags`), `BuyCount` = VALUES(`BuyCount`), `InventoryType` = VALUES(`InventoryType`), `ItemLevel` = VALUES(`ItemLevel`), `RequiredLevel` = VALUES(`RequiredLevel`), `maxcount` = VALUES(`maxcount`), `stackable` = VALUES(`stackable`), `spellid_1` = VALUES(`spellid_1`), `spelltrigger_1` = VALUES(`spelltrigger_1`), `spellcharges_1` = VALUES(`spellcharges_1`), `spellcooldown_1` = VALUES(`spellcooldown_1`), `bonding` = VALUES(`bonding`), `description` = VALUES(`description`), `Material` = VALUES(`Material`), `ScriptName` = VALUES(`ScriptName`);

INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `BuyCount`,
  `InventoryType`, `ItemLevel`, `RequiredLevel`, `maxcount`, `stackable`, `spellid_1`, `spelltrigger_1`, `spellid_2`, `spelltrigger_2`,
  `bonding`, `description`, `Material`, `ScriptName`) VALUES
(9426002, 15, 2, -1, 'Little Greench', 27333, 3, 0, 1, 0, 20, 0, 0, 1, 55884, 0, 9426014, 6, 1, 'Grumpy, small and green.', -1, '') ON DUPLICATE KEY UPDATE `class` = VALUES(`class`), `subclass` = VALUES(`subclass`), `SoundOverrideSubclass` = VALUES(`SoundOverrideSubclass`), `name` = VALUES(`name`), `displayid` = VALUES(`displayid`), `Quality` = VALUES(`Quality`), `Flags` = VALUES(`Flags`), `BuyCount` = VALUES(`BuyCount`), `InventoryType` = VALUES(`InventoryType`), `ItemLevel` = VALUES(`ItemLevel`), `RequiredLevel` = VALUES(`RequiredLevel`), `maxcount` = VALUES(`maxcount`), `stackable` = VALUES(`stackable`), `spellid_1` = VALUES(`spellid_1`), `spelltrigger_1` = VALUES(`spelltrigger_1`), `spellid_2` = VALUES(`spellid_2`), `spelltrigger_2` = VALUES(`spelltrigger_2`), `bonding` = VALUES(`bonding`), `description` = VALUES(`description`), `Material` = VALUES(`Material`), `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `item_dbc` WHERE `ID` BETWEEN 9426000 AND 9426099;
INSERT INTO `item_dbc` (`ID`, `ClassID`, `SubclassID`, `Sound_Override_Subclassid`, `Material`, `DisplayInfoID`,
    `InventoryType`, `SheatheType`) VALUES
(9426000, 0, 8, -1, -1, 140904, 0, 0),
(9426001, 15, 0, -1, -1, 23742, 0, 0),
(9426002, 15, 2, -1, -1, 27333, 0, 0);

DELETE FROM `item_loot_template` WHERE `Entry` = 9426001;
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(9426001, 9426000, 9426000, 100, 0, 1, 0, 2, 2, 'Greench''s Returned Present - 2 Mythic 0 items'),
(9426001, 9426002, 0, 20, 0, 1, 0, 1, 1, 'Greench''s Returned Present - Little Greench'),
(9426001, 173178, 0, 5, 0, 1, 0, 1, 1, 'Greench''s Returned Present - Rudolthorn''s Reins');

DELETE FROM `reference_loot_template` WHERE `Entry` = 9426000;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT DISTINCT 9426000, `coa_dungeon_loot_variant`.`mythic_item`, 0, 0, 0, 1, 1, 1, 1, 'Greench Mythic 0 pool'
FROM `coa_dungeon_loot_variant` JOIN `item_template` ON `item_template`.`entry` = `coa_dungeon_loot_variant`.`mythic_item`
WHERE `coa_dungeon_loot_variant`.`mythic_item` <> 0 AND `item_template`.`Quality` >= 4;

DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 9426000 AND 9426099;
INSERT INTO `spell_dbc` VALUES
(9426000, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 39, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 2, 6, 64, 1, 1, 1, 0, 0, 0, 2999, 0, 0, 0, 0, 0, 6, 6, 6, 0, 0, 0, 0, 0, 0, 0, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9426001, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5999, 0, 1665, 0, 0, 'Lump of Coal', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Hurls a lump of coal, knocking the target down and covering them in Coal Dust.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1, 1, 1, 0, 0),
(9426001, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 5, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 6, 6, 0, 1, 1, 0, 0, 0, 0, -11, 9, 0, 0, 0, 0, 6, 6, 0, 0, 0, 0, 0, 0, 0, 118, 87, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1665, 0, 0, 'Coal Dust', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Healing received reduced by 5% per application.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Healing received reduced by $s1%.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0),
(9426002, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 6, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 6, 6, 0, 1, 1, 0, 0, 0, 0, -6, 9, 0, 0, 0, 0, 6, 6, 0, 0, 0, 0, 0, 0, 0, 61, 87, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 279, 0, 207, 0, 0, 'Heart Shrink', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Your heart shrinks three sizes. Reach a Winter Veil tree to make it grow back.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Size reduced and damage taken increased by $s2%.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0),
(9426003, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 0, 3999, 0, 0, 0, 0, 0, 22, 0, 0, 15, 0, 0, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 773, 0, 11, 0, 0, 'Bomb-Bot Explosion', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Explodes, damaging nearby enemies.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1, 1, 1, 0, 0),
(9426004, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 6, 0, 0, 1, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7414, 0, 962, 0, 0, 'Festive Cheer', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Damage done increased by 10%.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Damage done increased by $s1%.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0),
(9426005, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 0, 4999, 0, 0, 0, 0, 0, 22, 0, 0, 15, 0, 0, 29, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8824, 0, 11, 0, 0, 'Present Bomb', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'A stolen present explodes.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1, 1, 1, 0, 0),
(9426006, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9920, 0, 2530, 0, 0, 'Candy Cane Lasso', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Lasso a harnessed reindeer while the sleigh swoops low.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0),
(9426007, 0, 0, 12, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 6, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2335, 0, 35, 0, 0, 'Gift Wrap', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Wrapped in a present until someone breaks it open.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Stunned.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0),
(9426008, 0, 0, 0, 0, 0, 0, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 6, 0, 0, 99, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 6, 0, 0, 1, 0, 0, 0, 0, 0, 199, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12018, 0, 285, 0, 0, 'Avalanche', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Snow keeps falling on the raid.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Taking $s1 Frost damage every 2 sec.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 1, 1, 1, 0, 0),
(9426010, 0, 0, 0, 0, 0, 536870916, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 22, 0, 0, 15, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5719, 0, 129, 0, 0, 'Belly Flop', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Slams into the snow, dealing Frost damage to enemies within 40 yards. Closer enemies take more.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 1, 1, 1, 0, 0),
(9426011, 0, 0, 0, 0, 0, 536870916, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 6, 25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 2, 6, 0, 1, 1, 0, 0, 0, 0, 0, -51, 0, 0, 0, 0, 53, 53, 0, 16, 16, 0, 14, 14, 0, 0, 33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6042, 0, 1665, 0, 0, 'Snowball Barrage', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Hurls a giant snowball that deals Frost damage and slows enemies within 8 yards.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Movement speed reduced by $s2%.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 1, 1, 1, 0, 0),
(9426012, 0, 0, 0, 0, 0, 536870916, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 53, 0, 0, 16, 0, 0, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9490, 0, 285, 0, 0, 'Blizzard', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Snow pelts everyone below the sleigh.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 1, 1, 1, 0, 0),
(9426013, 0, 0, 0, 0, 0, 536870916, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 2, 98, 0, 1, 1, 0, 0, 0, 0, 0, 99, 0, 0, 0, 0, 22, 22, 0, 15, 15, 0, 27, 27, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5719, 0, 50, 0, 0, 'Tantrum', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Stomps in a rage, dealing Frost damage to enemies within 50 yards and knocking them back.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 1, 1, 1, 0, 0),
(9426014, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 28, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9426010, 0, 0, 41, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 353, 0, 1582, 0, 0, 'Little Greench', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Summons a Little Greench. He is not happy about it.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0),
(9426016, 0, 0, 0, 0, 0, 536870916, 262144, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 27, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 53, 0, 0, 0, 0, 0, 14, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9490, 0, 285, 0, 0, 'Blizzard', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 'Snow pelts everyone below the sleigh.', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', '', 16712190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 16, 0, 0, 0, 1, 1, 1, 0, 0);

DELETE FROM `coa_client_spell_description` WHERE `ID` BETWEEN 9426000 AND 9426099;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(9426000, 'Hurls a lump of coal, knocking the target down and covering them in Coal Dust.', NULL),
(9426001, 'Healing received reduced by 10% and damage taken increased by 10% per application.', 'Healing received reduced by $s1% and damage taken increased by $s2%.'),
(9426002, 'Your heart shrinks three sizes. Reach a Winter Veil tree to make it grow back.', 'Size reduced and damage taken increased by $s2%.'),
(9426003, 'Explodes, damaging nearby enemies.', NULL),
(9426004, 'Damage done increased by 10%.', 'Damage done increased by $s1%.'),
(9426005, 'A stolen present explodes.', NULL),
(9426006, 'Lasso a harnessed reindeer while the sleigh swoops low.', NULL),
(9426007, 'Wrapped in a present until someone breaks it open.', 'Stunned.'),
(9426008, 'Snow keeps falling on the raid.', 'Taking $s1 Frost damage every 2 sec.'),
(9426010, 'Slams into the snow, dealing Frost damage to enemies within 40 yards. Closer enemies take more.', NULL),
(9426011, 'Hurls a giant snowball that deals Frost damage and slows enemies within 8 yards.', 'Movement speed reduced by $s2%.'),
(9426012, 'Ice falls from the sky, dealing Frost damage to enemies within 8 yards.', NULL),
(9426013, 'Stomps in a rage, dealing Frost damage to enemies within 50 yards and knocking them back.', NULL),
(9426014, 'Summons a Little Greench. He is not happy about it.', NULL),
(9426016, 'Ice falls from the sky over the area.', NULL);

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 9426000 AND 9426099;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(9426000, 'spell_greench_health_pct_damage'),
(9426003, 'spell_greench_health_pct_damage'),
(9426005, 'spell_greench_health_pct_damage'),
(9426006, 'spell_greench_candy_cane_lasso'),
(9426008, 'spell_greench_avalanche'),
(9426010, 'spell_greench_health_pct_damage'),
(9426011, 'spell_greench_health_pct_damage'),
(9426012, 'spell_greench_health_pct_damage'),
(9426013, 'spell_greench_health_pct_damage');

DELETE FROM `spell_custom_attr` WHERE `spell_id` IN (9426001, 9426002, 9426007, 9426008);
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(9426001, 0x01000000),
(9426002, 0x01000000),
(9426007, 0x01000000),
(9426008, 0x01000000);

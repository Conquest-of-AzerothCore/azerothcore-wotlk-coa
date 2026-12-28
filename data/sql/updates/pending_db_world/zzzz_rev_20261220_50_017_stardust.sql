-- Garden of Malorne and the Stardust moonbowl. Quest records and POIs are in the cache import.
-- Keep the stock Shadethickets, fountain spell focus, rubble, bushes and chest.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`,
 `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `HealthModifier`, `ManaModifier`,
 `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `pickpocketloot`,
 `mingold`, `maxgold`, `RegenHealth`) VALUES
(254979, 'Cerius Stagheart', 'Archdruid of Malorne', 184320, 35, 35, 80, 3, 2, 768, 2048, 0, 7, 0, 2.048, 1, 1, 2000,
 2000, 2, '', 0, 0, 0, 0, 1),
(254980, 'Seed of Rebirth', NULL, 0, 27, 27, 79, 0, 1, 256, 2048, 0, 7, 0, 5.0, 1, 1, 2000, 2000, 2, 'SmartAI', 0, 0,
 0, 0, 0),
(254981, 'Demonic Rot', NULL, 0, 24, 24, 14, 0, 1, 0, 2048, 0, 10, 0, 0.4, 1, 1, 2000, 2000, 0, 'SmartAI', 254981,
 1032, 6, 38, 1),
(254982, 'Stardust Combat Dummy', NULL, 0, 27, 27, 35, 0, 1, 33554434, 2048, 0, 7, 0, 1.0, 1, 1, 2000, 2000, 130,
 'SmartAI', 0, 0, 0, 0, 1),
(254983, 'Demonic Horror', NULL, 0, 25, 25, 91, 0, 2, 32768, 2048, 304, 4, 1, 1.6, 1, 1, 2000, 2000, 0, 'SmartAI',
 254983, 0, 0, 0, 1),
(254984, 'Xev''renar', 'Prince of Corruption', 0, 27, 27, 90, 0, 1, 0, 2048, 134, 3, 1, 3.2, 1, 1.25, 2000, 2000, 0,
 'SmartAI', 254984, 3765, 21, 129, 1),
(254985, 'Druid of Malorne', NULL, 184321, 27, 27, 80, 1, 2, 768, 2048, 0, 7, 0, 2.048, 1, 1, 2000, 2000, 2,
 'SmartAI', 0, 0, 0, 0, 1),
(254987, 'Stardust Ritual Dummy', NULL, 0, 27, 27, 35, 0, 1, 33554434, 2048, 0, 7, 0, 1.0, 1, 1, 2000, 2000, 130,
 'SmartAI', 0, 0, 0, 0, 1),
(254988, 'Stardust End Visual Dummy', NULL, 0, 27, 27, 35, 0, 1, 33554434, 2048, 0, 7, 0, 1.0, 1, 1, 2000, 2000, 130,
 'SmartAI', 0, 0, 0, 0, 1),
(991512, 'Druid of Malorne', NULL, 0, 27, 27, 80, 0, 2, 768, 2048, 0, 7, 0, 2.048, 1, 1, 2000, 2000, 2, '', 0, 0, 0,
 0, 1),
(991513, 'Druid of Malorne', NULL, 0, 27, 27, 80, 0, 2, 768, 2048, 0, 7, 0, 2.048, 1, 1, 2000, 2000, 2, '', 0, 0, 0,
 0, 1),
(991514, 'Druid of Malorne', NULL, 0, 27, 27, 80, 0, 2, 768, 2048, 0, 7, 0, 2.048, 1, 1, 2000, 2000, 2, '', 0, 0, 0,
 0, 1)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`),
    `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
    `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`),
    `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `HealthModifier` = VALUES(`HealthModifier`),
    `ManaModifier` = VALUES(`ManaModifier`), `DamageModifier` = VALUES(`DamageModifier`),
    `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
    `flags_extra` = VALUES(`flags_extra`), `AIName` = VALUES(`AIName`), `lootid` = VALUES(`lootid`),
    `pickpocketloot` = VALUES(`pickpocketloot`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
    `RegenHealth` = VALUES(`RegenHealth`);

DELETE FROM `creature_model_info` WHERE `DisplayID` = 133881;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES
(133881, 0.75, 1.85, 2);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN
(254979, 254980, 254981, 254982, 254983, 254984, 254985, 254987, 254988, 991512, 991513, 991514);
INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(254979, 0, 55, 1, 1, 0),
(254980, 0, 133881, 1, 1, 0),
(254981, 0, 11141, 1, 1, 0),
(254982, 0, 100003, 1, 1, 0),
(254983, 0, 5498, 1, 1, 0),
(254984, 0, 11335, 1, 1, 0),
(254985, 0, 56, 1, 1, 0),
(254987, 0, 100003, 1, 1, 0),
(254988, 0, 100003, 1, 1, 0),
(991512, 0, 56, 1, 1, 0),
(991513, 0, 55, 1, 1, 0),
(991514, 0, 55, 1, 1, 0);

-- The missing 119850-119852 displays use local night elf presets. Cerius wears antlers and carries a lunar staff.
DELETE FROM `creature_display_preset` WHERE `entry` IN (254979, 254985, 991512, 991513, 991514);
INSERT INTO `creature_display_preset`
(`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`,
 `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`,
 `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(254979, 55, 4, 0, 11, 7, 0, 0, 1, 2, 0, 26114, 106200, 0, 25178, 25104, 25111, 25106, 25107, 25108, 0, 0),
(254985, 56, 4, 1, 11, 0, 2, 8, 3, 2, 0, 0, 106200, 0, 25178, 25104, 25111, 25106, 25107, 25108, 0, 0),
(991512, 56, 4, 1, 11, 1, 2, 3, 4, 2, 0, 0, 0, 0, 25178, 25104, 25111, 25106, 25107, 25108, 0, 0),
(991513, 55, 4, 0, 11, 1, 0, 2, 5, 1, 0, 0, 0, 0, 25178, 25104, 25111, 25106, 25107, 25108, 0, 0),
(991514, 55, 4, 0, 11, 7, 0, 0, 2, 2, 0, 0, 25376, 0, 25178, 25104, 25111, 25106, 25107, 25108, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 254979 AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(254979, 1, 165628, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (254979, 991513);
INSERT INTO `creature_template_addon` (`entry`, `bytes2`, `emote`) VALUES
(254979, 1, 0),
(991513, 0, 68);

-- The first four stand on the moonwell structure. The last waits next to the ruined fountain.
DELETE FROM `creature` WHERE `guid` BETWEEN 12832000 AND 12832004 AND `id` IN (254979, 254985, 991512, 991513, 991514);
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`,
 `orientation`, `spawntimesecs`, `MovementType`) VALUES
(12832000, 254979, 1, 331, 1815, 1, 2576.983, -1257.132, 155.521, 3.001, 120, 0),
(12832001, 991512, 1, 331, 1815, 0, 2559.42, -1247.6, 152.706, 0.733, 120, 0),
(12832002, 991513, 1, 331, 1815, 0, 2559.61, -1262.45, 152.706, 4.401, 120, 0),
(12832003, 991514, 1, 331, 1815, 0, 2573.63, -1254.19, 154.932, 5.674, 120, 0),
(12832004, 254985, 1, 331, 418, 0, 2079.86, -231.12, 97.065, 5.12, 120, 0);

DELETE FROM `npc_text` WHERE `ID` IN (184320, 184321);
INSERT INTO `npc_text` (`ID`, `text0_0`, `Probability0`) VALUES
(184320, 'Rest here a while, $N. The waters of this garden still run clear.', 1),
(184321, 'Touch the water in the moonbowl when you are ready. I will tend the seed.', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (184320, 184321) AND `TextID` IN (184320, 184321);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184320, 184320),
(184321, 184321);

DELETE FROM `creature_queststarter` WHERE `id` = 254979 AND `quest` IN (254072, 254073);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(254979, 254072),
(254979, 254073);

DELETE FROM `creature_questender` WHERE `id` = 254979 AND `quest` IN (254072, 254073);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(254979, 254072),
(254979, 254073);

-- Use the ordinary loot of a Black Ooze, Befouled Water Elemental and Bleakheart Satyr.
-- Exclude other quests and the donors' summoning stones.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (254981, 254983, 254984);
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT CASE `Entry` WHEN 1032 THEN 254981 WHEN 3917 THEN 254983 ELSE 254984 END,
    `Item`, `Reference`, `Chance`, 0, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
    CONCAT(CASE `Entry` WHEN 1032 THEN 'Demonic Rot' WHEN 3917 THEN 'Demonic Horror' ELSE 'Xev''renar' END,
        ' - ', SUBSTRING_INDEX(`Comment`, ' - ', -1))
FROM `creature_loot_template`
WHERE `Entry` IN (1032, 3917, 3765) AND `QuestRequired` = 0 AND `Item` NOT IN (82363, 600373);

-- The 45-second autoclose is in milliseconds. Keep the separate seconds-based cooldown off for invalid clicks.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data5`, `Data6`,
 `Data10`, `Data18`) VALUES
(254686, 10, 980926, 'Ritual Site', 'Beginning Ritual', 1, 1689, 254073, 45000, 1, 0, 355214, 1)
ON DUPLICATE KEY UPDATE
    `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
    `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`),
    `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`), `Data5` = VALUES(`Data5`), `Data6` = VALUES(`Data6`),
    `Data10` = VALUES(`Data10`), `Data18` = VALUES(`Data18`);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 254686;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(254686, 0, 4);

DELETE FROM `gameobject` WHERE `guid` = 12832100 AND `id` = 254686;
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation3`,
 `spawntimesecs`, `animprogress`, `state`) VALUES
(12832100, 254686, 1, 331, 418, 2079.38, -234.57, 99.48, 0, 1, 5, 255, 1);

-- 355214 triggers 355215 after 100 ms. Place the seed on the ground just off the stone rim, within melee reach.
DELETE FROM `spell_target_position` WHERE `ID` = 355215 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position`
(`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(355215, 0, 1, 2081.44, -234.58, 97.065, 0);

-- The site only appears for an active ritual quest. Check again on spell cast to prevent overlapping seeds.
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceId` = 0
       AND `SourceEntry` IN (254980, 254981, 254983, 254984) AND `SourceGroup` IN (5, 21))
   OR (`SourceTypeOrReferenceId` = 30 AND `SourceEntry` IN (254686, 254985))
   OR (`SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 355214);
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
 `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(22, 5, 254981, 0, 0, 36, 1, 0, 0, 0, 'Demonic Rot - Keep loot on the dead'),
(22, 5, 254983, 0, 0, 36, 1, 0, 0, 0, 'Demonic Horror - Keep loot on the dead'),
(22, 5, 254984, 0, 0, 36, 1, 0, 0, 0, 'Xev''renar - Keep loot on the dead'),
(22, 21, 254980, 0, 0, 29, 1, 254988, 10, 1, 'Seed of Rebirth - Never fail after cleansing'),
(30, 1, 254686, 0, 0, 9, 0, 254073, 0, 0, 'Ritual Site - Only during Last Stardust'),
(30, 1, 254686, 0, 0, 29, 1, 254980, 10, 1, 'Ritual Site - Hide while the seed is live'),
(17, 0, 355214, 0, 0, 9, 0, 254073, 0, 0, 'Stardust Ritual - Require Last Stardust'),
(17, 0, 355214, 0, 0, 29, 0, 254980, 15, 1, 'Stardust Ritual - One seed at a time'),
(30, 0, 254985, 0, 0, 9, 0, 254073, 0, 0, 'Druid of Malorne - Help the party at the moonbowl'),
(30, 0, 254985, 0, 1, 28, 0, 254073, 0, 0, 'Druid of Malorne - Stay through the cleansing');

DELETE FROM `creature_text` WHERE `CreatureID` IN (254984, 254985) AND `GroupID` IN (0, 1, 2) AND `ID` = 0;
INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`) VALUES
(254985, 0, 0, 'The seed has taken root. Keep the corruption away from it!', 12, 0, 100,
 'Druid of Malorne - Ritual starts'),
(254985, 1, 0, 'The seed has withered. Give the waters a moment to settle and we can try again.', 12, 0, 100,
 'Druid of Malorne - Ritual fails'),
(254985, 2, 0, 'Look! A new shoot, here among the stones. Tell Cerius what you saw.', 12, 0, 100,
 'Druid of Malorne - Cleansed'),
(254984, 0, 0, 'I know the taste of those roots, little druid.', 12, 0, 100, 'Xev''renar - Arrival');

-- Combat summons attack their summoner, the seed. Killing a wave member feeds it. Only Xev'renar gives credit.
-- Dismiss only the current seed's living summons. Leave their corpses available for looting.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN
(254980, 254981, 254982, 254983, 254984, 254985, 254987, 254988))
   OR (`source_type` = 9 AND `entryorguid` = 1843200);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `event_type`, `event_chance`, `event_flags`, `event_param1`,
 `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`,
 `action_param2`, `action_param3`, `action_param4`, `action_param5`, `target_type`, `target_param1`,
 `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(254980, 0, 0, 54, 100, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On summon - Passive'),
(254980, 0, 1, 54, 100, 0, 0, 0, 0, 0, 0, 103, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On summon - Take root'),
(254980, 0, 2, 54, 100, 0, 0, 0, 0, 0, 0, 45, 1, 0, 0, 0, 0, 19, 254985, 12, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On summon - Call the druid'),
(254980, 0, 3, 54, 100, 0, 0, 0, 0, 0, 0, 80, 1843200, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On summon - Start defense'),
(254980, 0, 4, 82, 100, 0, 254981, 0, 0, 0, 0, 11, 355209, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On Demonic Rot death - Heal'),
(254980, 0, 5, 82, 100, 0, 254983, 0, 0, 0, 0, 11, 355210, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On Demonic Horror death - Heal'),
(254980, 0, 6, 82, 100, 0, 254984, 0, 0, 0, 0, 11, 355213, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On Xev''renar death - Heal'),
(254980, 0, 7, 82, 100, 0, 254984, 0, 0, 0, 0, 73, 102, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On victory - Cleanse'),
(254980, 0, 8, 6, 100, 0, 0, 0, 0, 0, 0, 73, 103, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On death - End ritual'),
(254980, 0, 9, 60, 100, 257, 122000, 122000, 0, 0, 0, 73, 103, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On timeout - End ritual'),
(254980, 0, 10, 59, 100, 0, 101, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 19, 254985, 12, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On failure - Tell the druid'),
(254980, 0, 11, 59, 100, 0, 101, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 204, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On failure - Dismiss survivors'),
(254980, 0, 12, 59, 100, 0, 101, 0, 0, 0, 0, 41, 100, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On failure - Clear seed'),
(254980, 0, 13, 59, 100, 0, 102, 0, 0, 0, 0, 45, 1, 2, 0, 0, 0, 19, 254985, 12, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On victory - Tell the druid'),
(254980, 0, 14, 59, 100, 0, 102, 0, 0, 0, 0, 28, 355211, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On victory - Clear toxin'),
(254980, 0, 15, 59, 100, 0, 102, 0, 0, 0, 0, 28, 355212, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On victory - Clear poison'),
(254980, 0, 16, 59, 100, 0, 102, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 204, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On victory - Dismiss survivors'),
(254980, 0, 17, 59, 100, 0, 102, 0, 0, 0, 0, 41, 6500, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On victory - Release site'),
(254980, 0, 18, 59, 100, 0, 102, 0, 0, 0, 0, 12, 254988, 3, 7000, 0, 0, 8, 0, 0, 0, 2079.38, -234.57, 99.11, 0,
 'Seed of Rebirth - On victory - Light the moonbowl'),
(254980, 0, 19, 102, 100, 0, 1, 65, 12000, 6000, 6000, 73, 103, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - On empty site - End ritual'),
(254980, 0, 20, 59, 100, 0, 103, 0, 0, 0, 0, 73, 101, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Seed of Rebirth - Before failure - Check for cleansing'),
(254981, 0, 0, 0, 100, 0, 1800, 4600, 17200, 23200, 0, 11, 355211, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
 'Demonic Rot - In combat - Localized Toxin'),
(254981, 0, 4, 38, 100, 0, 2, 1, 0, 0, 0, 41, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Demonic Rot - On dismissal - Withdraw'),
(254982, 0, 0, 54, 100, 0, 0, 0, 0, 0, 0, 11, 46907, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Stardust Combat Dummy - On summon - Open fel rift'),
(254982, 0, 4, 38, 100, 0, 2, 1, 0, 0, 0, 41, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Stardust Combat Dummy - On dismissal - Withdraw'),
(254983, 0, 0, 0, 100, 0, 5100, 8100, 14500, 17800, 0, 11, 9672, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
 'Demonic Horror - In combat - Frostbolt'),
(254983, 0, 1, 0, 100, 0, 12200, 16500, 24500, 31000, 0, 11, 6873, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
 'Demonic Horror - In combat - Foul Chill'),
(254983, 0, 4, 38, 100, 0, 2, 1, 0, 0, 0, 41, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Demonic Horror - On dismissal - Withdraw'),
(254984, 0, 0, 54, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Xev''renar - On summon - Address druid'),
(254984, 0, 1, 0, 100, 0, 3300, 5800, 15200, 21000, 0, 11, 6942, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
 'Xev''renar - In combat - Overwhelming Stench'),
(254984, 0, 2, 0, 100, 0, 8700, 11700, 29200, 36800, 0, 11, 355212, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Xev''renar - In combat - Deadly Poison'),
(254984, 0, 4, 38, 100, 0, 2, 1, 0, 0, 0, 41, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Xev''renar - On dismissal - Withdraw'),
(254985, 0, 0, 38, 100, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Druid of Malorne - On start - Call for aid'),
(254985, 0, 1, 38, 100, 0, 1, 0, 0, 0, 0, 17, 474, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Druid of Malorne - On start - Tend seed'),
(254985, 0, 2, 38, 100, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Druid of Malorne - On failure - Speak'),
(254985, 0, 3, 38, 100, 0, 1, 1, 0, 0, 0, 17, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Druid of Malorne - On failure - Stand'),
(254985, 0, 4, 38, 100, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Druid of Malorne - On victory - Speak'),
(254985, 0, 5, 38, 100, 0, 1, 2, 0, 0, 0, 17, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Druid of Malorne - On victory - Stand'),
(254987, 0, 0, 54, 100, 0, 0, 0, 0, 0, 0, 11, 13236, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Stardust Ritual Dummy - On summon - Channel nature'),
(254987, 0, 4, 38, 100, 0, 2, 1, 0, 0, 0, 41, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Stardust Ritual Dummy - On dismissal - Withdraw'),
(254988, 0, 0, 54, 100, 0, 0, 0, 0, 0, 0, 11, 355216, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Stardust End Visual Dummy - On summon - Stardust cleansing'),
(1843200, 9, 0, 0, 100, 0, 0, 0, 0, 0, 0, 12, 254987, 3, 128000, 0, 0, 8, 0, 0, 0, 2079.38, -234.57, 99.11, 0,
 'Stardust Ritual - Summon Stardust Ritual Dummy'),
(1843200, 9, 1, 0, 100, 0, 2400, 2400, 0, 0, 0, 12, 254982, 3, 2500, 0, 0, 8, 0, 0, 0, 2092.645, -231.578, 97.154,
 3.403, 'Stardust Ritual - Summon Stardust Combat Dummy'),
(1843200, 9, 2, 0, 100, 0, 500, 500, 0, 0, 0, 12, 254982, 3, 2500, 0, 0, 8, 0, 0, 0, 2075.64, -244.626, 97.105, 1.047,
 'Stardust Ritual - Summon Stardust Combat Dummy'),
(1843200, 9, 3, 0, 100, 0, 1600, 1600, 0, 0, 0, 12, 254981, 1, 128000, 0, 1, 8, 0, 0, 0, 2092.645, -231.578, 97.154,
 3.403, 'Stardust Ritual - Summon Demonic Rot'),
(1843200, 9, 4, 0, 100, 0, 500, 500, 0, 0, 0, 12, 254981, 1, 128000, 0, 1, 8, 0, 0, 0, 2075.64, -244.626, 97.105,
 1.047, 'Stardust Ritual - Summon Demonic Rot'),
(1843200, 9, 5, 0, 100, 0, 4500, 4500, 0, 0, 0, 12, 254982, 3, 2500, 0, 0, 8, 0, 0, 0, 2077.609, -220.284, 97.104,
 4.974, 'Stardust Ritual - Summon Stardust Combat Dummy'),
(1843200, 9, 6, 0, 100, 0, 600, 600, 0, 0, 0, 12, 254982, 3, 2500, 0, 0, 8, 0, 0, 0, 2091.486, -240.38, 97.668, 2.618,
 'Stardust Ritual - Summon Stardust Combat Dummy'),
(1843200, 9, 7, 0, 100, 0, 1500, 1500, 0, 0, 0, 12, 254981, 1, 128000, 0, 1, 8, 0, 0, 0, 2077.609, -220.284, 97.104,
 4.974, 'Stardust Ritual - Summon Demonic Rot'),
(1843200, 9, 8, 0, 100, 0, 600, 600, 0, 0, 0, 12, 254981, 1, 128000, 0, 1, 8, 0, 0, 0, 2091.486, -240.38, 97.668,
 2.618, 'Stardust Ritual - Summon Demonic Rot'),
(1843200, 9, 9, 0, 100, 0, 100, 100, 0, 0, 0, 12, 254982, 3, 2500, 0, 0, 8, 0, 0, 0, 2077.609, -248.876, 97.003,
 1.309, 'Stardust Ritual - Summon Stardust Combat Dummy'),
(1843200, 9, 10, 0, 100, 0, 2100, 2100, 0, 0, 0, 12, 254983, 1, 128000, 0, 1, 8, 0, 0, 0, 2077.609, -248.876, 97.003,
 1.309, 'Stardust Ritual - Summon Demonic Horror'),
(1843200, 9, 11, 0, 100, 0, 5200, 5200, 0, 0, 0, 12, 254982, 3, 2500, 0, 0, 8, 0, 0, 0, 2095.736, -238.411, 97.715,
 2.88, 'Stardust Ritual - Summon Stardust Combat Dummy'),
(1843200, 9, 12, 0, 100, 0, 2100, 2100, 0, 0, 0, 12, 254983, 1, 128000, 0, 1, 8, 0, 0, 0, 2095.736, -238.411, 97.715,
 2.88, 'Stardust Ritual - Summon Demonic Horror'),
(1843200, 9, 13, 0, 100, 0, 7200, 7200, 0, 0, 0, 12, 254982, 3, 2500, 0, 0, 8, 0, 0, 0, 2096.24, -234.58, 97.517,
 3.142, 'Stardust Ritual - Summon Stardust Combat Dummy'),
(1843200, 9, 14, 0, 100, 0, 2100, 2100, 0, 0, 0, 12, 254984, 1, 128000, 0, 1, 8, 0, 0, 0, 2096.24, -234.58, 97.517,
 3.142, 'Stardust Ritual - Summon Xev''renar');

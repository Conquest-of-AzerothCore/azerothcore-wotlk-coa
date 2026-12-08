-- Winter Veil: restore the CoA quests 200169 "Saving Winter's Veil!" and 500000
-- "Winter Veil Emergency: Grumpus!", which are missing from the world database.
--
-- Captured values (AscensionDB client captures and the WDB quest cache, conquest-of-azeroth mode; SUB archive
-- creature table, dump 2026-10-04):
--   200169: QuestType 2, QuestLevel 30, MinLevel 27, QuestSortID 0, Flags 4162, RewardMoney 10000,
--           RewardItem 1497885 x1 and 205001 x1, RequiredNpcOrGo 500226 x1, title, objectives, details and
--           completion log text.
--   500226 Frostclaw: level 33, rank 3, type 1 (Beast).
--   500000: QuestType 2, QuestLevel -1, MinLevel 20, QuestSortID 36, Flags 4168, RewardItem 499185 x1 and
--           375250 x2500, RequiredNpcOrGo 499455 x1, title, objectives, details and completion log text.
--   499455 Grumpus: rank 3, type 7 (Humanoid), type_flags 76, display 49166, HealthModifier 130,
--           ManaModifier 65.
--
-- Placeholders (not captured; chosen for this restoration):
--   200169 givers/enders  13433 Wulmort Jinglepocket (Ironforge) and 13418 Kaymard Copperpinch (Orgrimmar), the
--                         Winter Veil vendors. The captured completion log names a "Christmas Reveler", which no
--                         archive holds.
--   200169 reward text    quest_offer_reward RewardText.
--   500226 display        6767 (Giant Yeti); the capture has no display.
--   500226 faction        14; health modifier 4; damage modifier 1; no loot; MovementType 0.
--   500226 spawn          guid 12142449 on the Giant Yeti plateau of the Alterac Mountains, respawn 300 s,
--                         present only during game event 2 (Winter Veil).
--   500000 givers/enders  13433 and 13418, as for 200169. The captured completion log names "Riko", which no
--                         archive holds as a spawned creature.
--   500000 reward text    quest_offer_reward RewardText.
--   499455 level          35 (Alterac Mountains band) sets its base stats; the captured type_flags 76
--                         include BOSS_MOB, so it fights each player at their level + WorldBossLevelDiff.
--   499455 faction        14; unit_class 2, so the captured ManaModifier pays for its spells; damage modifier 1;
--                         no loot; MovementType 0.
--   499455 spawn          guid 12142450 in the Alterac Mountains, respawn 300 s, present only during game
--                         event 2 (Winter Veil).
--   499455 SmartAI        three stock spells, each cast by a stock creature:
--                           3131 Frost Breath (Mountain Yeti 2250, Alterac Mountains)
--                           10101 Knock Away (Ursangous 12678 and 28 others)
--                           11831 Frost Nova (Murloc Tidehunter 127 and 45 others)
--                         Every first timer ends within nine seconds of combat.
--   499185 / 1497885 loot  the reward presents' contents are not captured: both copy the four rows of stock
--                         Gaily Wrapped Present 21310, and the Stolen Present adds Minion of Grumpus 499679
--                         at 5%.

INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
    `speed_walk`, `speed_run`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`,
    `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `type`,
    `lootid`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`,
    `ExperienceModifier`, `RegenHealth`, `ScriptName`, `VerifiedBuild`) VALUES
(500226, 'Frostclaw', NULL, 33, 33, 0, 14, 0, 1, 1.14286, 18, 3, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 1, 0, '', 0,
    1, 4, 1, 1, 1, 1, '', 0)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`), `minlevel` = VALUES(`minlevel`),
    `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`),
    `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
    `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`),
    `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`),
    `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `lootid` = VALUES(`lootid`),
    `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`),
    `RegenHealth` = VALUES(`RegenHealth`), `ScriptName` = VALUES(`ScriptName`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 500226;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(500226, 0, 6767, 1, 1, 0);

DELETE FROM `creature` WHERE `guid` = 12142449;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12142449, 500226, 0, 0, 0, 1, 1, 0, 211.93, -248.34, 145.45, 2.5, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0,
    'Frostclaw, Winter Veil quest 200169');
DELETE FROM `game_event_creature` WHERE `guid` = 12142449;
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(2, 12142449);

INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardMoney`, `Flags`,
    `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `LogTitle`, `LogDescription`,
    `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`,
    `VerifiedBuild`) VALUES
(200169, 2, 30, 27, 0, 10000, 4162, 1497885, 1, 205001, 1, 'Saving Winter''s Veil!',
    'Slay Frostclaw in the Alterac Mountains.',
    CONCAT('There''s an evil Yeti in the Alterac Mountains who has stolen ALL of the Winter''s Veil presents ',
        'in the city!$B$BPlease, you must return them. If you do not... well, just think of the children! It ',
        'will be horrible!$B$BI will reward you for taking him down. His name is Frostclaw. Find him in the ',
        'Alterac Mountains and slay him!'),
    '', 'Return to the Christmas Reveler in your capital city.', 500226, 1, 0)
ON DUPLICATE KEY UPDATE
    `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`), `MinLevel` = VALUES(`MinLevel`),
    `QuestSortID` = VALUES(`QuestSortID`), `RewardMoney` = VALUES(`RewardMoney`), `Flags` = VALUES(`Flags`),
    `RewardItem1` = VALUES(`RewardItem1`), `RewardAmount1` = VALUES(`RewardAmount1`),
    `RewardItem2` = VALUES(`RewardItem2`), `RewardAmount2` = VALUES(`RewardAmount2`), `LogTitle` = VALUES(`LogTitle`),
    `LogDescription` = VALUES(`LogDescription`), `QuestDescription` = VALUES(`QuestDescription`),
    `AreaDescription` = VALUES(`AreaDescription`), `QuestCompletionLog` = VALUES(`QuestCompletionLog`),
    `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `quest_offer_reward` WHERE `ID` = 200169;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`,
    `VerifiedBuild`) VALUES
(200169, CONCAT('Frostclaw is slain and the presents are safe! The children of the city will have their ',
    'Winter''s Veil after all, $N. Take this with my thanks.'), 0);

DELETE FROM `creature_queststarter` WHERE `quest` = 200169;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(13418, 200169),
(13433, 200169);

DELETE FROM `creature_questender` WHERE `quest` = 200169;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(13418, 200169),
(13433, 200169);

DELETE FROM `game_event_seasonal_questrelation` WHERE `questId` = 200169;
INSERT INTO `game_event_seasonal_questrelation` (`questId`, `eventEntry`) VALUES
(200169, 2);

INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
    `speed_walk`, `speed_run`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`,
    `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `type`,
    `type_flags`, `lootid`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`,
    `ArmorModifier`, `ExperienceModifier`, `RegenHealth`, `ScriptName`, `VerifiedBuild`) VALUES
(499455, 'Grumpus', NULL, 35, 35, 0, 14, 0, 1, 1.14286, 18, 3, 0, 1, 2000, 2000, 1, 1, 2, 0, 2048, 7, 76, 0,
    'SmartAI', 0, 1, 130, 65, 1, 1, 1, '', 0)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`), `minlevel` = VALUES(`minlevel`),
    `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`),
    `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
    `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`),
    `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`),
    `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
    `lootid` = VALUES(`lootid`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`),
    `HoverHeight` = VALUES(`HoverHeight`), `HealthModifier` = VALUES(`HealthModifier`),
    `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`),
    `ExperienceModifier` = VALUES(`ExperienceModifier`), `RegenHealth` = VALUES(`RegenHealth`),
    `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 499455;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(499455, 0, 49166, 1, 1, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 499455 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(499455, 0, 0, 0, 0, 0, 100, 0, 2000, 4000, 12000, 16000, 0, 0, 11, 3131, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
    0, 'Grumpus - In Combat - Cast ''Frost Breath'''),
(499455, 0, 1, 0, 0, 0, 100, 0, 5000, 7000, 15000, 20000, 0, 0, 11, 10101, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
    0, 'Grumpus - In Combat - Cast ''Knock Away'''),
(499455, 0, 2, 0, 0, 0, 100, 0, 8000, 9000, 20000, 25000, 0, 0, 11, 11831, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
    0, 'Grumpus - In Combat - Cast ''Frost Nova''');

DELETE FROM `creature` WHERE `guid` = 12142450;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12142450, 499455, 0, 0, 0, 1, 1, 0, 380.9, -48.5, 145.2, 3.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0,
    'Grumpus, Winter Veil quest 500000');
DELETE FROM `game_event_creature` WHERE `guid` = 12142450;
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(2, 12142450);

INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardMoney`, `Flags`,
    `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `LogTitle`, `LogDescription`,
    `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`,
    `VerifiedBuild`) VALUES
(500000, 2, -1, 20, 36, 0, 4168, 499185, 1, 375250, 2500, 'Winter Veil Emergency: Grumpus!',
    'Travel to the Alterac Mountains and defeat Grumpus in order to save Winter Veil!',
    CONCAT('Have a wondrous Winter Veil, $n!$B$BWhile most people enjoy the feast of Winter Veil, there are ',
        'people out there who wish to see it canceled. Obviously, we must do everything we can to stop them ',
        'from ruining Winter Veil.$B$BLocated in the Alterac Mountains, Grumpus resides in the snowy area ',
        'waiting for the perfect time to strike. The amount of hatred he has for Winter Veil is too much and ',
        'we must stop him!'),
    '', 'Return to Riko.', 499455, 1, 0)
ON DUPLICATE KEY UPDATE
    `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`), `MinLevel` = VALUES(`MinLevel`),
    `QuestSortID` = VALUES(`QuestSortID`), `RewardMoney` = VALUES(`RewardMoney`), `Flags` = VALUES(`Flags`),
    `RewardItem1` = VALUES(`RewardItem1`), `RewardAmount1` = VALUES(`RewardAmount1`),
    `RewardItem2` = VALUES(`RewardItem2`), `RewardAmount2` = VALUES(`RewardAmount2`), `LogTitle` = VALUES(`LogTitle`),
    `LogDescription` = VALUES(`LogDescription`), `QuestDescription` = VALUES(`QuestDescription`),
    `AreaDescription` = VALUES(`AreaDescription`), `QuestCompletionLog` = VALUES(`QuestCompletionLog`),
    `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `quest_offer_reward` WHERE `ID` = 500000;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`,
    `VerifiedBuild`) VALUES
(500000, CONCAT('Grumpus will not be ruining anyone''s Winter Veil this year! You have done a great ',
    'service, $N. Take this present, with the thanks of every child in the city.'), 0);

DELETE FROM `creature_queststarter` WHERE `quest` = 500000;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(13418, 500000),
(13433, 500000);

DELETE FROM `creature_questender` WHERE `quest` = 500000;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(13418, 500000),
(13433, 500000);

DELETE FROM `game_event_seasonal_questrelation` WHERE `questId` = 500000;
INSERT INTO `game_event_seasonal_questrelation` (`questId`, `eventEntry`) VALUES
(500000, 2);

DELETE FROM `item_loot_template` WHERE `Entry` IN (499185, 1497885);
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(499185, 21301, 0, 25, 0, 1, 1, 1, 1, 'Stolen Present - Green Helper Box'),
(499185, 21305, 0, 25, 0, 1, 1, 1, 1, 'Stolen Present - Red Helper Box'),
(499185, 21308, 0, 25, 0, 1, 1, 1, 1, 'Stolen Present - Jingling Bell'),
(499185, 21309, 0, 25, 0, 1, 1, 1, 1, 'Stolen Present - Snowman Kit'),
(499185, 499679, 0, 5, 0, 1, 0, 1, 1, 'Stolen Present - Minion of Grumpus'),
(1497885, 21301, 0, 25, 0, 1, 1, 1, 1, 'Winter''s Veil Gift - Green Helper Box'),
(1497885, 21305, 0, 25, 0, 1, 1, 1, 1, 'Winter''s Veil Gift - Red Helper Box'),
(1497885, 21308, 0, 25, 0, 1, 1, 1, 1, 'Winter''s Veil Gift - Jingling Bell'),
(1497885, 21309, 0, 25, 0, 1, 1, 1, 1, 'Winter''s Veil Gift - Snowman Kit');

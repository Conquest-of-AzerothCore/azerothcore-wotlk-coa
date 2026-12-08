-- Winter Veil: restore the CoA quests 200169 "Saving Winter's Veil!" and 500000
-- "Winter Veil Emergency: Grumpus!", which are missing from the world database.
--
-- Captured values (AscensionDB client captures and the WDB quest cache, conquest-of-azeroth mode; SUB archive
-- creature table, dump 2026-10-04):
--   200169: QuestType 2, QuestLevel 30, MinLevel 27, QuestSortID 0, Flags 4162, RewardMoney 10000,
--           RewardItem 1497885 x1 and 205001 x1, RequiredNpcOrGo 500226 x1, title, objectives, details and
--           completion log text.
--   500226 Frostclaw: level 33, rank 3, type 1 (Beast).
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

DELETE FROM `creature_template` WHERE `entry` = 500226;
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
    `speed_walk`, `speed_run`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`,
    `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `type`,
    `lootid`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`,
    `ExperienceModifier`, `RegenHealth`, `ScriptName`, `VerifiedBuild`) VALUES
(500226, 'Frostclaw', NULL, 33, 33, 0, 14, 0, 1, 1.14286, 18, 3, 0, 1, 2000, 2000, 1, 1, 1, 0, 2048, 1, 0, '', 0,
    1, 4, 1, 1, 1, 1, '', 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 500226;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(500226, 0, 6767, 1, 1, 0);

DELETE FROM `game_event_creature` WHERE `guid` = 12142449;
DELETE FROM `creature` WHERE `guid` = 12142449;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(12142449, 500226, 0, 0, 0, 1, 1, 0, 211.93, -248.34, 145.45, 2.5, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0,
    'Frostclaw, Winter Veil quest 200169');
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(2, 12142449);

DELETE FROM `quest_template` WHERE `ID` = 200169;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardMoney`, `Flags`,
    `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `LogTitle`, `LogDescription`,
    `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`,
    `VerifiedBuild`) VALUES
(200169, 2, 30, 27, 0, 10000, 4162, 1497885, 1, 205001, 1, 'Saving Winter''s Veil!',
    'Slay Frostclaw in the Alterac Mountains.',
    'There''s an evil Yeti in the Alterac Mountains who has stolen ALL of the Winter''s Veil presents in the city!$B$BPlease, you must return them. If you do not... well, just think of the children! It will be horrible!$B$BI will reward you for taking him down. His name is Frostclaw. Find him in the Alterac Mountains and slay him!',
    '', 'Return to the Christmas Reveler in your capital city.', 500226, 1, 0);

DELETE FROM `quest_offer_reward` WHERE `ID` = 200169;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(200169, 'Frostclaw is slain and the presents are safe! The children of the city will have their Winter''s Veil after all, $N. Take this with my thanks.', 0);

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

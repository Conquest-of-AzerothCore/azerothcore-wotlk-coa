-- King Vashak (354070), the devilsaur of Un'Goro Crater, and his daily bounty Wanted: King Vashak (18077).
-- Source: AscensionDB archive (snapshot 2026-12-17), CoA client captures of both records: name, type, family, rank,
-- model, health and mana modifiers, movement, quest texts and the 2000 Runes of Ascension. The spawn is the PR
-- author's position. No source holds his damage, speed, attack time, immunities, abilities, gold or loot: those are
-- King Mosh's (6584), without his whistle and the High-Risk material. The 3 minute respawn is Lenore the Hoarder's
-- (991515), the other bounty target.
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`,
    `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`,
    `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `skinloot`, `mingold`, `maxgold`, `AIName`,
    `HealthModifier`, `ManaModifier`, `ArmorModifier`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`) VALUES
(354070, 'King Vashak', 60, 60, 0, 14, 1.6, 1.71429, 20, 1, 4.6, 1500, 2000, 1, 64, 2048, 39, 1, 65537, 354070,
    354070, 3975, 5196, 'SmartAI', 5.5, 6, 1, 999, 1, -184)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`),
    `faction` = VALUES(`faction`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
    `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`),
    `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`),
    `skinloot` = VALUES(`skinloot`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
    `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `ArmorModifier` = VALUES(`ArmorModifier`), `movementId` = VALUES(`movementId`),
    `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 354070;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(354070, 0, 5240, 1, 1);

DELETE FROM `creature` WHERE `guid` = 15390100;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
    `orientation`, `spawntimesecs`, `Comment`) VALUES
(15390100, 354070, 1, 1, 1, -7015.991, -227.27315, -217.93234, 6.1779394, 180, 'King Vashak');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 354070 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`,
    `action_param1`, `target_type`, `comment`) VALUES
(354070, 0, 0, 0, 0, 0, 100, 0, 10000, 10000, 12000, 20000, 11, 14100, 1,
    'King Vashak - In Combat - Cast \'Terrifying Roar\''),
(354070, 0, 1, 0, 0, 0, 100, 0, 8000, 8000, 14000, 19000, 11, 15550, 1,
    'King Vashak - In Combat - Cast \'Trample\''),
(354070, 0, 2, 0, 0, 0, 100, 0, 4000, 4000, 13000, 13000, 11, 14331, 2,
    'King Vashak - In Combat - Cast \'Vicious Rend\'');

DELETE FROM `creature_loot_template` WHERE `Entry` = 354070;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(354070, 4587, 0, 4.5455, 0, 1, 0, 1, 1, 'King Vashak - Tribal Raptor Feathers'),
(354070, 4588, 0, 6.8182, 0, 1, 0, 1, 1, 'King Vashak - Pristine Raptor Skull'),
(354070, 7910, 0, 2.2727, 0, 1, 0, 1, 1, 'King Vashak - Star Ruby'),
(354070, 8146, 0, 4.5455, 0, 1, 0, 1, 1, 'King Vashak - Wicked Claw'),
(354070, 11018, 0, 13.64, 0, 1, 0, 1, 1, 'King Vashak - Un\'Goro Soil'),
(354070, 11116, 0, 2.28, 0, 1, 0, 1, 1, 'King Vashak - A Mangled Journal'),
(354070, 13490, 0, 0.46, 0, 1, 0, 1, 1, 'King Vashak - Recipe: Greater Stoneshield Potion'),
(354070, 20015, 0, 20.4545, 0, 1, 0, 1, 1, 'King Vashak - Elder Raptor Feathers'),
(354070, 20016, 0, 1.52, 0, 1, 0, 1, 1, 'King Vashak - Trophy Raptor Skull'),
(354070, 24016, 24016, 1, 0, 1, 1, 1, 1, 'King Vashak - (ReferenceTable)'),
(354070, 24018, 24018, 1, 0, 1, 1, 1, 1, 'King Vashak - (ReferenceTable)'),
(354070, 24033, 24033, 1, 0, 1, 1, 1, 1, 'King Vashak - (ReferenceTable)'),
(354070, 100596, 0, 100, 0, 1, 0, 1, 1, 'King Vashak - Devilsaur Meat'),
(354070, 100614, 0, 25, 0, 1, 0, 1, 1, 'King Vashak - Recipe: Spicy Dino Jerky'),
(354070, 970000, 970000, 0.568, 0, 1, 0, 1, 1, 'King Vashak - Blackmarket recipes');

DELETE FROM `skinning_loot_template` WHERE `Entry` = 354070;
INSERT INTO `skinning_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(354070, 15417, 0, 100, 0, 1, 1, 1, 1, 'King Vashak - Devilsaur Leather');

-- The 50 Bazaar Tokens and 25 Callboard Cache points follow this fork's rule for elite call board dailies.
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `SuggestedGroupNum`, `Flags`,
    `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `LogTitle`, `LogDescription`, `QuestDescription`,
    `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`,
    `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`) VALUES
(18077, 2, 60, 60, -380, 3, 4096, 375250, 2000, 975001, 50, 'Wanted: King Vashak', 'Slay King Vashak',
    CONCAT('Hero, the colossal devilsaur known as King Vashak dominates Un\'Goro Crater through brute strength alone. ',
    'This terrifying beast batters all who cross its path, while lesser devilsaurs obey its savage commands. ',
    'I beseech you, brave champion, to hunt down this menace.'),
    '', 'Return to the call board.', 354070, 1, '', '', '', '')
ON DUPLICATE KEY UPDATE
    `QuestType` = VALUES(`QuestType`),
    `QuestLevel` = VALUES(`QuestLevel`),
    `MinLevel` = VALUES(`MinLevel`),
    `QuestSortID` = VALUES(`QuestSortID`),
    `SuggestedGroupNum` = VALUES(`SuggestedGroupNum`),
    `Flags` = VALUES(`Flags`),
    `RewardItem1` = VALUES(`RewardItem1`),
    `RewardAmount1` = VALUES(`RewardAmount1`),
    `RewardItem2` = VALUES(`RewardItem2`),
    `RewardAmount2` = VALUES(`RewardAmount2`),
    `LogTitle` = VALUES(`LogTitle`),
    `LogDescription` = VALUES(`LogDescription`),
    `QuestDescription` = VALUES(`QuestDescription`),
    `AreaDescription` = VALUES(`AreaDescription`),
    `QuestCompletionLog` = VALUES(`QuestCompletionLog`),
    `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`),
    `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`);

DELETE FROM `quest_template_addon` WHERE `ID` = 18077;
INSERT INTO `quest_template_addon` (`ID`, `SpecialFlags`) VALUES
(18077, 1);

DELETE FROM `gameobject_queststarter` WHERE `quest` = 18077;
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(402000, 18077),
(402001, 18077),
(412000, 18077),
(412001, 18077),
(422000, 18077),
(1804480, 18077);

DELETE FROM `gameobject_questender` WHERE `quest` = 18077;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(402000, 18077),
(402001, 18077),
(412000, 18077),
(412001, 18077),
(422000, 18077),
(1804480, 18077);

DELETE FROM `ascension_callboard_quest_points` WHERE `QuestId` = 18077;
INSERT INTO `ascension_callboard_quest_points` (`QuestId`, `Points`) VALUES
(18077, 25);

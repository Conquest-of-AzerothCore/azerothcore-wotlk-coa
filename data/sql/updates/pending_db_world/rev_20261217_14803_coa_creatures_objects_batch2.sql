START TRANSACTION;

-- #14803: Remove underground Black Lotus spawn (guid 201055, entry 176589) beneath the Naxxramas teleporter.
DELETE FROM `pool_gameobject` WHERE `guid` = 201055 AND `pool_entry` = 20048;
DELETE FROM `gameobject` WHERE `guid` = 201055 AND `id` = 176589;

-- #15716: Add level-43 rare-elite gold and loot tables for Tanaris rare elites (542311, 542312, 542313).
UPDATE `creature_template`
SET `lootid` = `entry`, `mingold` = 550, `maxgold` = 750
WHERE `entry` IN (542311, 542312, 542313);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (542311, 542312, 542313);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(542311, 24039, 24039, 45, 0, 1, 1, 1, 1, 'Mordok Charstone - Uncommon Gear (42-45)'),
(542311, 24041, 24041, 40, 0, 1, 1, 1, 1, 'Mordok Charstone - Uncommon Gear (40-45)'),
(542311, 24040, 24040, 8, 0, 1, 1, 1, 1, 'Mordok Charstone - Rare Gear (42-43)'),
(542311, 24042, 24042, 7, 0, 1, 1, 1, 1, 'Mordok Charstone - Rare Gear (40-45)'),
(542311, 4306, 0, 35, 0, 1, 0, 1, 3, 'Mordok Charstone - Silk Cloth'),
(542311, 4338, 0, 25, 0, 1, 0, 1, 2, 'Mordok Charstone - Mageweave Cloth'),
(542311, 1710, 0, 15, 0, 1, 0, 1, 1, 'Mordok Charstone - Greater Healing Potion'),
(542311, 3827, 0, 15, 0, 1, 0, 1, 1, 'Mordok Charstone - Mana Potion'),
(542311, 7910, 0, 5, 0, 1, 0, 1, 1, 'Mordok Charstone - Star Ruby'),
(542312, 24039, 24039, 45, 0, 1, 1, 1, 1, 'Thaladorius Rex - Uncommon Gear (42-45)'),
(542312, 24041, 24041, 40, 0, 1, 1, 1, 1, 'Thaladorius Rex - Uncommon Gear (40-45)'),
(542312, 24040, 24040, 8, 0, 1, 1, 1, 1, 'Thaladorius Rex - Rare Gear (42-43)'),
(542312, 24042, 24042, 7, 0, 1, 1, 1, 1, 'Thaladorius Rex - Rare Gear (40-45)'),
(542312, 4306, 0, 35, 0, 1, 0, 1, 3, 'Thaladorius Rex - Silk Cloth'),
(542312, 4338, 0, 25, 0, 1, 0, 1, 2, 'Thaladorius Rex - Mageweave Cloth'),
(542312, 1710, 0, 15, 0, 1, 0, 1, 1, 'Thaladorius Rex - Greater Healing Potion'),
(542312, 3827, 0, 15, 0, 1, 0, 1, 1, 'Thaladorius Rex - Mana Potion'),
(542312, 7910, 0, 5, 0, 1, 0, 1, 1, 'Thaladorius Rex - Star Ruby'),
(542313, 24039, 24039, 45, 0, 1, 1, 1, 1, 'Ze''bulba - Uncommon Gear (42-45)'),
(542313, 24041, 24041, 40, 0, 1, 1, 1, 1, 'Ze''bulba - Uncommon Gear (40-45)'),
(542313, 24040, 24040, 8, 0, 1, 1, 1, 1, 'Ze''bulba - Rare Gear (42-43)'),
(542313, 24042, 24042, 7, 0, 1, 1, 1, 1, 'Ze''bulba - Rare Gear (40-45)'),
(542313, 4306, 0, 35, 0, 1, 0, 1, 3, 'Ze''bulba - Silk Cloth'),
(542313, 4338, 0, 25, 0, 1, 0, 1, 2, 'Ze''bulba - Mageweave Cloth'),
(542313, 1710, 0, 15, 0, 1, 0, 1, 1, 'Ze''bulba - Greater Healing Potion'),
(542313, 3827, 0, 15, 0, 1, 0, 1, 1, 'Ze''bulba - Mana Potion'),
(542313, 7910, 0, 5, 0, 1, 0, 1, 1, 'Ze''bulba - Star Ruby');

-- #15916: Spawn Guardian of Time (9780012) beside the Call Boards in the 6 remaining capital cities.
DELETE FROM `creature` WHERE `guid` BETWEEN 5300700 AND 5300705 AND `id` = 9780012;
INSERT INTO `creature` (
    `guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`,
    `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`,
    `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`
) VALUES
(5300700, 9780012, 0, 0, 0, 1, 1, 0, -4900.840, -966.120, 501.500, 2.72271, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', NULL, 0, 'Guardian of Time - Ironforge Call Board (#15916)'),
(5300701, 9780012, 1, 0, 0, 1, 1, 0, 9937.510, 2274.170, 1341.390, 1.59980, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', NULL, 0, 'Guardian of Time - Darnassus Call Board (#15916)'),
(5300702, 9780012, 530, 0, 0, 1, 1, 0, -3932.380, -11633.290, -138.400, 2.07694, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', NULL, 0, 'Guardian of Time - Exodar Call Board (#15916)'),
(5300703, 9780012, 1, 0, 0, 1, 1, 0, -1250.980, 80.450, 128.173, 5.19604, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', NULL, 0, 'Guardian of Time - Thunder Bluff Call Board (#15916)'),
(5300704, 9780012, 0, 0, 0, 1, 1, 0, 1557.500, 243.600, -43.103, 6.24897, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', NULL, 0, 'Guardian of Time - Undercity Call Board (#15916)'),
(5300705, 9780012, 530, 0, 0, 1, 1, 0, 9490.990, -7270.700, 14.330, 4.64258, 300, 0.0, 0, 0, 0, 0, 0, 0, 0, '', NULL, 0, 'Guardian of Time - Silvermoon Call Board (#15916)');

-- #15499: Replace stale 'Shadra' copy-paste names with 'Vaelthara' across Vaelthara's 7 custom Apex spells.
UPDATE `spell_dbc`
SET `Description_Lang_enUS` = 'Vaelthara feeds on every blow she lands. Contact raises her Hunger; denying her contact drains it.',
    `AuraDescription_Lang_enUS` = 'Hunger rises when Vaelthara lands a hit and falls when she is denied contact.'
WHERE `ID` = 1004200;

UPDATE `spell_dbc`
SET `Description_Lang_enUS` = 'Vaelthara rakes her target for 400 physical damage.'
WHERE `ID` = 1004210;

UPDATE `spell_dbc`
SET `Description_Lang_enUS` = 'Vaelthara lunges at her prey.'
WHERE `ID` = 1004220;

UPDATE `spell_dbc`
SET `Description_Lang_enUS` = 'Vaelthara lands on her prey for 600 physical damage.'
WHERE `ID` = 1004221;

UPDATE `spell_dbc`
SET `Description_Lang_enUS` = 'Vaelthara is hunting you.',
    `AuraDescription_Lang_enUS` = 'Vaelthara is hunting you.'
WHERE `ID` = 1004230;

UPDATE `spell_dbc`
SET `Description_Lang_enUS` = 'Vaelthara sweeps the ground around her, knocking everything back.'
WHERE `ID` = 1004240;

UPDATE `spell_dbc`
SET `Description_Lang_enUS` = 'Vaelthara is cornered and fights harder.'
WHERE `ID` = 1004250;

DELETE FROM `coa_client_spell_description` WHERE `ID` IN (1004200, 1004210, 1004220, 1004221, 1004230, 1004240, 1004250);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(1004200, 'Vaelthara feeds on every blow she lands. Contact raises her Hunger; denying her contact drains it.', 'Hunger rises when Vaelthara lands a hit and falls when she is denied contact.'),
(1004210, 'Vaelthara rakes her target for 400 physical damage.', NULL),
(1004220, 'Vaelthara lunges at her prey.', NULL),
(1004221, 'Vaelthara lands on her prey for 600 physical damage.', NULL),
(1004230, 'Vaelthara is hunting you.', 'Vaelthara is hunting you.'),
(1004240, 'Vaelthara sweeps the ground around her, knocking everything back.', NULL),
(1004250, 'Vaelthara is cornered and fights harder.', 'Damage, attack speed and movement speed increased.');

-- #14112: Enable patrol wander on the two stationary Searing Infernals (6073) on the Demonic Canyon hill path.
UPDATE `creature`
SET `wander_distance` = 10, `MovementType` = 1
WHERE `guid` IN (33201, 33202) AND `id` = 6073;

-- #13482: Remove the 3 Frostmane Raider (164438) spawns inside the friendly Gryphon Breeding Bastion guard tower.
DELETE FROM `creature` WHERE `guid` IN (9961763, 9961807, 9961808) AND `id` = 164438;

COMMIT;

-- King of the Gill. Keep the original companion 45073 and the existing Lake Falathim quests untouched.
-- The quest, reward text and map markers are in the cache import.
INSERT INTO `creature_template`
(`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `unit_flags2`,
 `rank`, `type`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`,
 `flags_extra`, `AIName`, `lootid`, `pickpocketloot`, `mingold`, `maxgold`) VALUES
(73404, 'Saltspittle Contender', 20, 20, 14, 0, 2, 32768, 2048, 0, 7, 1.275, 1.0, 1, 2000, 2000, 0, 'SmartAI', 73404,
 3742, 24, 49),
(73405, 'Murloc the Warlock', 20, 20, 14, 0, 2, 32768, 2048, 2, 7, 4.0, 4.0, 1, 2000, 2000, 0, 'SmartAI', 73405, 3742,
 36, 52),
(73408, 'Widowed Murloc Queen', 20, 20, 35, 2, 1, 768, 2048, 1, 7, 3.0, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 0)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`),
    `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`),
    `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
    `rank` = VALUES(`rank`), `type` = VALUES(`type`), `HealthModifier` = VALUES(`HealthModifier`),
    `ManaModifier` = VALUES(`ManaModifier`), `DamageModifier` = VALUES(`DamageModifier`),
    `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
    `flags_extra` = VALUES(`flags_extra`), `AIName` = VALUES(`AIName`), `lootid` = VALUES(`lootid`),
    `pickpocketloot` = VALUES(`pickpocketloot`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (73404, 73405, 73408);
INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(73404, 0, 4920, 1, 1, 0),
(73405, 0, 5306, 1, 1, 0),
(73408, 0, 11293, 1, 1, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (73404, 73405) AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(73404, 1, 5276, 0, 0),
(73405, 1, 5747, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (73404, 73405);
INSERT INTO `creature_template_addon` (`entry`, `bytes2`) VALUES
(73404, 1),
(73405, 1);

-- The queen faces the stone table and the remains beside the goblet. Teronis lies northeast of the table.
DELETE FROM `creature` WHERE `guid` = 12835000 AND `id` = 73408;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`,
 `orientation`, `spawntimesecs`, `MovementType`) VALUES
(12835000, 73408, 1, 331, 441, 0, 3041.48, 532.791, 5.187, 3.778, 120, 0);

DELETE FROM `creature_queststarter` WHERE `id` = 73408 AND `quest` = 777901;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(73408, 777901);

DELETE FROM `creature_questender` WHERE `id` = 73408 AND `quest` = 777901;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(73408, 777901);

-- Normal local murloc loot, without the Glowing Gem from Teronis' quest.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (73404, 73405);
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT IF(`Entry` = 3742, 73404, 73405), `Item`, `Reference`, `Chance`, 0, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
    CONCAT(IF(`Entry` = 3742, 'Saltspittle Contender', 'Murloc the Warlock'), ' - ', SUBSTRING_INDEX(`Comment`, ' - ', -1))
FROM `creature_loot_template` WHERE `Entry` IN (3742, 10643) AND `QuestRequired` = 0;

-- One action list for the island. Only an empty site may override a running defense.
-- Attackers expire out of combat. Their normal corpses and loot survive the timer.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (73404, 73405, 73408))
   OR (`source_type` = 9 AND `entryorguid` IN (1843500, 1843501));
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `event_type`, `event_phase_mask`, `event_chance`, `event_param1`,
 `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`,
 `action_param2`, `action_param3`, `action_param4`, `action_param5`, `target_type`, `target_param1`,
 `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(73404, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Saltspittle Contender - On reset - Wait for defenders'),
(73404, 0, 1, 10, 0, 100, 0, 25, 1000, 1000, 1, 49, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
 'Saltspittle Contender - On sight - Attack an active defender'),
(73404, 0, 2, 38, 0, 100, 1, 1, 0, 0, 0, 41, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Saltspittle Contender - On dismissal - Withdraw'),
(73404, 0, 3, 0, 0, 100, 1000, 1000, 1000, 1000, 0, 24, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Saltspittle Contender - On quest abandonment - Disengage'),
(73404, 0, 4, 0, 0, 100, 3700, 6200, 18000, 23000, 0, 11, 2608, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
 'Saltspittle Contender - In combat - Shock'),
(73405, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Murloc the Warlock - On reset - Wait for defenders'),
(73405, 0, 1, 10, 0, 100, 0, 25, 1000, 1000, 1, 49, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
 'Murloc the Warlock - On sight - Attack an active defender'),
(73405, 0, 2, 38, 0, 100, 1, 1, 0, 0, 0, 41, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Murloc the Warlock - On dismissal - Withdraw'),
(73405, 0, 3, 0, 0, 100, 1000, 1000, 1000, 1000, 0, 24, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Murloc the Warlock - On quest abandonment - Disengage'),
(73405, 0, 4, 0, 0, 100, 700, 1300, 4600, 6100, 0, 11, 9613, 64, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
 'Murloc the Warlock - In combat - Shadow Bolt'),
(73405, 0, 5, 0, 0, 100, 8700, 11000, 24500, 30500, 0, 11, 21068, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
 'Murloc the Warlock - In combat - Corruption'),
(73408, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Widowed Murloc Queen - On reset - Stay beside the table'),
(73408, 0, 1, 19, 0, 100, 777901, 0, 0, 0, 0, 80, 1843500, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Widowed Murloc Queen - On quest acceptance - Begin the defense'),
(73408, 0, 2, 10, 0, 100, 1, 13, 3000, 3000, 1, 80, 1843500, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Widowed Murloc Queen - On approach - Resume an unfinished quest'),
(73408, 0, 3, 102, 1, 100, 1, 65, 12000, 6000, 6000, 80, 1843501, 2, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'Widowed Murloc Queen - On empty site - Stop the waves'),
(1843500, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - Watch for departures'),
(1843500, 9, 1, 0, 0, 100, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - Keep the island active'),
(1843500, 9, 2, 0, 0, 100, 0, 0, 0, 0, 0, 4, 1109, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - Sound the murloc alert'),
(1843500, 9, 3, 0, 0, 100, 4000, 4000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3030.48, 532.45, 4.594, 6.079,
 'King of the Gill - At 4s - Saltspittle Contender'),
(1843500, 9, 4, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3042.9, 537.1, 4.433, 4.129,
 'King of the Gill - At 34s - Saltspittle Contender'),
(1843500, 9, 5, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3048.9, 528.7, 4.18, 2.943,
 'King of the Gill - At 64s - Saltspittle Contender'),
(1843500, 9, 6, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3035.9, 541.2, 3.856, 4.975,
 'King of the Gill - At 94s - Saltspittle Contender'),
(1843500, 9, 7, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3041.7, 523.1, 4.504, 1.943,
 'King of the Gill - At 124s - Saltspittle Contender'),
(1843500, 9, 8, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3029.56, 530.57, 4.205, 0.02,
 'King of the Gill - At 154s - Saltspittle Contender'),
(1843500, 9, 9, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3049.7, 530.3, 4.092, 3.101,
 'King of the Gill - At 184s - Saltspittle Contender'),
(1843500, 9, 10, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3037.7, 541.5, 3.788, 4.806,
 'King of the Gill - At 214s - Saltspittle Contender'),
(1843500, 9, 11, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3042.1, 523.1, 4.547, 1.988,
 'King of the Gill - At 244s - Saltspittle Contender'),
(1843500, 9, 12, 0, 0, 100, 30000, 30000, 0, 0, 0, 12, 73404, 1, 45000, 0, 0, 8, 0, 0, 0, 3043.3, 537.1, 4.378, 4.087,
 'King of the Gill - At 274s - Saltspittle Contender'),
(1843500, 9, 13, 0, 0, 100, 26000, 26000, 0, 0, 0, 12, 73405, 1, 90000, 0, 0, 8, 0, 0, 0, 3029.7, 529.1, 4.11, 0.181,
 'King of the Gill - At 300s - Murloc the Warlock'),
(1843500, 9, 14, 0, 0, 100, 0, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - End the five-minute watch'),
(1843500, 9, 15, 0, 0, 100, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - Return to normal grid activity'),
(1843501, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 204, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - Recall living attackers'),
(1843501, 9, 1, 0, 0, 100, 0, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - End the empty defense'),
(1843501, 9, 2, 0, 0, 100, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
 'King of the Gill - Return to normal grid activity');

-- Offer a new attempt on approach after a wipe or a missed wave. Protect players visiting Teronis.
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceId` = 0
       AND `SourceEntry` IN (73404, 73405, 73408) AND `SourceGroup` IN (2, 3, 4))
   OR (`SourceTypeOrReferenceId` = 30 AND `SourceId` = 0 AND `SourceGroup` = 0 AND `SourceEntry` IN (73404, 73405));
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
 `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(22, 2, 73404, 0, 0, 9, 0, 777901, 0, 0, 'Saltspittle Contender - Only challenge defenders'),
(22, 2, 73404, 0, 0, 36, 0, 0, 0, 0, 'Saltspittle Contender - Only challenge living players'),
(22, 2, 73405, 0, 0, 9, 0, 777901, 0, 0, 'Murloc the Warlock - Only challenge defenders'),
(22, 2, 73405, 0, 0, 36, 0, 0, 0, 0, 'Murloc the Warlock - Only challenge living players'),
(22, 2, 73408, 0, 0, 29, 1, 73404, 65, 1, 'Widowed Murloc Queen - Do not stack Saltspittle Contender waves'),
(22, 2, 73408, 0, 0, 29, 1, 73405, 65, 1, 'Widowed Murloc Queen - Do not stack Murloc the Warlock waves'),
(22, 3, 73404, 0, 0, 36, 1, 0, 0, 0, 'Saltspittle Contender - Leave the dead available to loot'),
(22, 3, 73405, 0, 0, 36, 1, 0, 0, 0, 'Murloc the Warlock - Leave the dead available to loot'),
(22, 3, 73408, 0, 0, 9, 0, 777901, 0, 0, 'Widowed Murloc Queen - Resume for unfinished quests'),
(22, 3, 73408, 0, 0, 29, 1, 73404, 65, 1, 'Widowed Murloc Queen - Do not stack Saltspittle Contender waves'),
(22, 3, 73408, 0, 0, 29, 1, 73405, 65, 1, 'Widowed Murloc Queen - Do not stack Murloc the Warlock waves'),
(22, 3, 73408, 0, 0, 36, 0, 0, 0, 0, 'Widowed Murloc Queen - Wait for a living defender'),
(22, 4, 73404, 0, 0, 9, 2, 777901, 0, 1, 'Saltspittle Contender - Release a player who abandoned the defense'),
(22, 4, 73405, 0, 0, 9, 2, 777901, 0, 1, 'Murloc the Warlock - Release a player who abandoned the defense'),
(30, 0, 73404, 0, 0, 9, 0, 777901, 0, 0, 'Saltspittle Contender - Appear during the defense'),
(30, 0, 73404, 0, 1, 28, 0, 777901, 0, 0, 'Saltspittle Contender - Stay visible until turn-in'),
(30, 0, 73405, 0, 0, 9, 0, 777901, 0, 0, 'Murloc the Warlock - Appear during the defense'),
(30, 0, 73405, 0, 1, 28, 0, 777901, 0, 0, 'Murloc the Warlock - Stay visible until turn-in');

-- Eldanna and Andriel. The quest import supplies the necklace directly on accepting Deliverance for the Dead.
-- Use an interactable corpse like Teronis and keep the adjacent Highborne quests independent.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`,
 `unit_flags`, `unit_flags2`, `dynamicflags`, `rank`, `type`, `HealthModifier`, `ManaModifier`,
 `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `mingold`,
 `maxgold`) VALUES
(916189, 'Slain Acolyte', NULL, 0, 45, 45, 35, 2, 2, 768, 2048, 32, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0),
(916191, 'Acolyte Andriel', 'Caretaker of the Fading Light', 55682, 45, 45, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0,
 1, 2000, 2000, 2, '', 0, 0, 0),
(916195, 'Enraged Spirit', NULL, 0, 54, 54, 21, 0, 2, 0, 2048, 0, 1, 7, 5.0, 8.0, 1.35, 2000, 2000, 0, 'SmartAI',
 916195, 102, 665)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`),
    `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
    `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `unit_class` = VALUES(`unit_class`),
    `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
    `dynamicflags` = VALUES(`dynamicflags`), `rank` = VALUES(`rank`), `type` = VALUES(`type`),
    `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`),
    `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `flags_extra` = VALUES(`flags_extra`), `AIName` = VALUES(`AIName`),
    `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`);

-- Displays 212966 and 212964 are absent locally. Both acolytes wear the region's embroidered robes.
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (916189, 916191, 916195);
INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(916189, 0, 56, 1, 1, 0),
(916191, 0, 56, 1, 1, 0),
(916195, 0, 2253, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (916189, 916191);
INSERT INTO `creature_display_preset`
(`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`,
 `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`,
 `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(916189, 56, 4, 1, 5, 1, 1, 6, 6, 6, 0, 0, 0, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916191, 56, 4, 1, 5, 0, 2, 3, 5, 3, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20604, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (916189, 916195);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `auras`) VALUES
(916189, 7, 1, NULL),
(916195, 0, 1, '365039');

-- The bloodstain, the carpet by the acolytes' tent and the lanterns outside the sealed ruin are built into the map.
DELETE FROM `creature` WHERE `guid` BETWEEN 12835500 AND 12835502 AND `id` IN (916189, 916191, 916195);
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`,
 `orientation`, `spawntimesecs`, `MovementType`) VALUES
(12835500, 916189, 1, 16, 5520, 0, 4353.79, -6804.2, 97.446, 1.178, 120, 0),
(12835501, 916191, 1, 16, 5520, 0, 4688.71, -6872.29, 138.074, 3.307, 120, 0),
(12835502, 916195, 1, 16, 1228, 0, 4243.5, -6757.4, 90.281, 6.075, 120, 0);

-- Andriel's greeting names her and Thiandris. Restore the paragraph breaks in the cache text.
DELETE FROM `npc_text` WHERE `ID` = 55682;
INSERT INTO `npc_text` (`ID`, `text0_0`, `Probability0`) VALUES
(55682, 'Thiandris worries far too much. I try to remain as positive as I can, but I too fear that our efforts are not enough. The spirits... the rites... if we were truly helping, wouldn''t we have seen some sort of improvement?$B$BPerhaps we''re not worthy of it... perhaps with the mistakes we''ve made... ah, nevermind.$B$BDoubt is a dangerous seed, and if I let it take root... then the ground I stand on would crumble beneath me...$B$B<Andriel glances around, before sighing.>$B$BJust like my home...', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 55682 AND `TextID` = 55682;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(55682, 55682);

DELETE FROM `creature_queststarter` WHERE (`id` = 916189 AND `quest` = 85002) OR (`id` = 916191 AND `quest` = 85010);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916189, 85002),
(916191, 85010);

DELETE FROM `creature_questender` WHERE `id` = 916191 AND `quest` IN (85002, 85010);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916191, 85002),
(916191, 85010);

-- Use level 54 Highborne drops, excluding the donor's Frozen Ectoplasm and named vellum.
-- The creature cache also records a sigil, visible only when required by a separate quest.
DELETE FROM `creature_loot_template` WHERE `Entry` = 916195;
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 916195, `Item`, `Reference`, `Chance`, 0, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
    CONCAT('Enraged Spirit - ', SUBSTRING_INDEX(`Comment`, ' - ', -1))
FROM `creature_loot_template` WHERE `Entry` = 7523 AND `QuestRequired` = 0 AND `Item` <> 87861
UNION ALL
SELECT 916195, 355003, 0, 100, 1, 1, 0, 1, 1, 'Enraged Spirit - Sigil of Thel''dralor';

-- The spirit opens with the Highborne's Arcane Bolt, drains life and enrages as it weakens.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 916195;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `event_type`, `event_chance`, `event_flags`, `event_param1`,
 `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`,
 `target_type`, `comment`) VALUES
(916195, 0, 0, 0, 100, 0, 1100, 2500, 5400, 7700, 11, 20829, 0, 2, 'Enraged Spirit - In combat - Arcane Bolt'),
(916195, 0, 1, 0, 100, 0, 9200, 11400, 20100, 26000, 11, 17173, 0, 2, 'Enraged Spirit - In combat - Drain Life'),
(916195, 0, 2, 2, 100, 1, 0, 30, 0, 0, 11, 8599, 0, 1, 'Enraged Spirit - At 30% health - Enrage');

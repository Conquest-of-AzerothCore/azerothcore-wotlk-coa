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
(916195, 0, 1, '22650');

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

-- Oko'dai <Necromancer Trainer> (502941, QC entry, coa-beta and live): white-haired necromancer by the Dolanaar
-- graveyard (user screenshot). Built like the other level 10 Necromancer Trainers; the live display 891000 is not
-- in the client, so a night elf body stands in (look ESTIMATE). Spot ESTIMATE beside the spirit healer.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `lootid`, `mingold`, `maxgold`, `BaseAttackTime`, `RangeAttackTime`, `detection_range`, `AIName`, `HealthModifier`, `ManaModifier`, `flags_extra`)
VALUES
(502941, 'Oko''dai', 'Necromancer Trainer', 930023, 10, 10, 80, 51, 0, 8, 768, 2048, 7, 0, 0, 0, 2000, 2000, 20, '', 1.5, 1, 2)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `detection_range` = VALUES(`detection_range`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `flags_extra` = VALUES(`flags_extra`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 502941;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(502941, 0, 55, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` = 502941 AND `display_id` = 55;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(502941, 55, 4, 0, 1, 0, 0, 1, 4, 0, 0, 0, 0, 0, 14973, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature_default_trainer` WHERE `CreatureId` = 502941;
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(502941, 900023);

DELETE FROM `creature` WHERE `guid` = 12142419;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142419, 502941, 1, 0, 0, 1, 1, 0, 9690.5, 947.5, 1291.45, 0.4, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Oko''dai: Dolanaar graveyard (spot ESTIMATE)');

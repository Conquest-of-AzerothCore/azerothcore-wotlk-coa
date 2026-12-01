-- The red-haired woman at the bed in AscenSS 072426-180312 is Novice Amalien (256293), a student under Taldren's
-- coaching (display 255379 follows Taleia's 255378 in the room's block). She takes that look and spot; Taleia
-- Featherroot (256289) moves to the herb dresser on the tower's ground floor.
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 256293 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 256293 AND `display_id` IN (55, 56);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256293, 56, 4, 1, 1, 6, 3, 9, 27, 0, 0, 0, 0, 0, 6665, 25302, 13091, 2083, 1459, 0, 17881, 0);

DELETE FROM `creature` WHERE `guid` = 12142417;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142417, 256293, 1, 0, 0, 1, 1, 0, 6376.3, 447.4, 64.39, 3.6, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Novice Amalien: at the bed beside Taldren (SS 180312)');

UPDATE `creature` SET `position_x` = 6378.2, `position_y` = 421.8, `position_z` = 23.21, `orientation` = 2.12, `Comment` = 'Taleia: druid tower ground floor, by the herb dresser (position ESTIMATE)' WHERE `guid` = 12140143 AND `id` = 256289;

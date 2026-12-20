-- Father Dayton (360117) is a ghost: the stock translucent blue Ghost Visual aura (22650)
DELETE FROM `creature_template_addon` WHERE `entry` = 360117;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(360117, 0, 0, 0, 1, 0, 0, '22650');

-- Domina Shadebinder (360001) at the Sepulcher rune circle channels shadow at the Shadow Council device, as in the
-- realm footage (hqHRzjdCkS8 1:07:20, MGocPWZ-ntk 0:22:06): the stock Shadow Channeling aura (12380, as the
-- Blackhand Dreadweavers), facing the device
UPDATE `creature` SET `orientation` = 5.171 WHERE `guid` = 12105112 AND `id` = 360001;
DELETE FROM `creature_addon` WHERE `guid` = 12105112;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105112, 0, 0, 0, 1, 0, 0, '12380');

-- Sepulcher, set in game with World Edit: Alexandre Lefevre's facing, Apothecary Janice's spot and Domina Shadebinder's
-- look
UPDATE `creature` SET `position_x` = 572.3, `position_y` = 1541, `position_z` = 134.159, `orientation` = 2.3929 WHERE `guid` = 17642 AND `id` = 3552;
UPDATE `creature` SET `position_x` = 457.324, `position_y` = 1538.738, `position_z` = 131.61, `orientation` = 0.2511 WHERE `guid` = 12105107 AND `id` = 500336;

DELETE FROM `creature_display_preset` WHERE `entry` = 360001 AND `display_id` = 58;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360001, 58, 5, 1, 1, 2, 3, 1, 11, 0, 0, 0, 0, 0, 13007, 0, 0, 156023, 0, 25514, 0, 0);

-- The Silverpine Deathguard 9970191 at the Sepulcher (rev_20261010_99) spawned without equipment; it now carries the
-- entry's sword, shield and crossbow like the other Deathguards there
UPDATE `creature` SET `equipment_id` = 1 WHERE `guid` = 9970191 AND `id` = 7489;

-- Sepulcher spots set in game with World Edit: Father Dayton and Sierra Mogart turned, Sebastian Meloche and Johan Focht
-- moved, and the Mailbox moved up the hill
UPDATE `creature` SET `position_x` = 554.661, `position_y` = 1643.14, `position_z` = 137.42, `orientation` = 3.9472 WHERE `guid` = 12105001 AND `id` = 360117;
UPDATE `creature` SET `position_x` = 576.011, `position_y` = 1581.464, `position_z` = 132.282, `orientation` = 2.3992 WHERE `guid` = 17623 AND `id` = 3553;
UPDATE `creature` SET `position_x` = 576.398, `position_y` = 1583.67, `position_z` = 132.194, `orientation` = 2.9678 WHERE `guid` = 17646 AND `id` = 3555;
UPDATE `creature` SET `position_x` = 563.2, `position_y` = 1602, `position_z` = 131.65, `orientation` = 4.8763 WHERE `guid` = 12105115 AND `id` = 360018;
UPDATE `gameobject` SET `position_x` = 441.691, `position_y` = 1627.842, `position_z` = 141.093, `orientation` = 0.0155, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.00774868, `rotation3` = -0.99997 WHERE `guid` = 33370 AND `id` = 143989;

-- Patrice Dwyer (3551) <Poison Supplies> in the Sepulcher sells only poisons up to level 60 (CoA's level cap): the
-- Burning Crusade and Wrath ranks (required level 62-80) are removed
DELETE FROM `npc_vendor` WHERE `entry` = 3551 AND `item` IN (22053, 22055, 21835, 21927, 22054, 43234, 43230, 43232, 43237, 43235, 43231, 43233);

-- Two Silverpine Deathguards (7489) added at the Sepulcher with World Edit, armed like the others
DELETE FROM `creature` WHERE `guid` IN (12142451, 12142452);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142451, 7489, 0, 130, 228, 1, 1, 1, 501.458, 1626.503, 125.851, 4.4702, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, Sepulcher (World Edit)'),
(12142452, 7489, 0, 130, 228, 1, 1, 1, 511.407, 1626.956, 125.71, 4.4828, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, Sepulcher (World Edit)');

-- Sepulcher crypts, the right-hand passage blocked off (World Edit export plus layout): the old gate spawns are removed
-- and four Sepulcher Gate fences (0.75 size, 5.26 yd panels) stand on one line across the corridor, overlapping by
-- half a yard so no gap shows, ends into the walls at x 527.25 and 544.0; two armed Silverpine Deathguards stand on the
-- entry side facing the way in. Andrew Hilbert
-- moved and "Cuddles" set to normal size with World Edit.
DELETE FROM `gameobject_addon` WHERE `guid` IN (12106040, 12106041, 12106042, 12142182);
DELETE FROM `gameobject` WHERE `guid` IN (12106040, 12106041, 12106042, 12142182) AND `id` IN (326540, 326541);

UPDATE `gameobject_template` SET `size` = 0.75 WHERE `entry` = 326540;
UPDATE `gameobject` SET `position_x` = 528.5, `position_y` = 1651, `position_z` = 107.558, `orientation` = 1.5708, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.707107, `rotation3` = 0.707107 WHERE `guid` = 12142184 AND `id` = 326540;
UPDATE `gameobject` SET `position_x` = 533.25, `position_y` = 1651, `position_z` = 107.558, `orientation` = 1.5708, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.707107, `rotation3` = 0.707107 WHERE `guid` = 12142183 AND `id` = 326540;
UPDATE `gameobject` SET `position_x` = 538, `position_y` = 1651, `position_z` = 107.558, `orientation` = 1.5708, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.707107, `rotation3` = 0.707107 WHERE `guid` = 12106039 AND `id` = 326540;
DELETE FROM `gameobject` WHERE `guid` = 12142455;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142455, 326540, 0, 130, 228, 1, 1, 542.75, 1651, 107.558, 1.5708, 0, 0, 0.707107, 0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt fence, east panel');

DELETE FROM `creature` WHERE `guid` IN (12142453, 12142454);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142453, 7489, 0, 130, 228, 1, 1, 1, 532.1, 1653.2, 107.558, 1.5708, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard guarding the crypt fence'),
(12142454, 7489, 0, 130, 228, 1, 1, 1, 539.1, 1653.2, 107.558, 1.5708, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard guarding the crypt fence');

UPDATE `creature` SET `position_x` = 526.875, `position_y` = 1658.997, `position_z` = 107.564, `orientation` = 2.1643 WHERE `guid` = 17622 AND `id` = 3556;
UPDATE `creature_template_model` SET `DisplayScale` = 1 WHERE `CreatureID` = 361226 AND `Idx` = 0 AND `CreatureDisplayID` = 15961;

-- Sepulcher crypts: the Scholomance bookshelf at (592.28, 1646.58) is a terrain doodad, which the client hides inside
-- the crypt's indoor rooms while its collision still blocks players. The same model (display 84094, Bookshelf 1 RPG
-- Prop 76545) now stands there as an object so it shows, as in the realm footage.
DELETE FROM `gameobject` WHERE `guid` = 12142456;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142456, 76545, 0, 130, 13023, 1, 1, 592.28, 1646.58, 94.45, 4.7512, 0, 0, 0.693258, -0.720689, 300, 100, 1, '', 0, 'Sepulcher crypt bookshelf over the hidden terrain doodad');

-- Sepulcher crypts: fifteen more terrain doodads stand inside the crypt's indoor rooms, where the client hides them while
-- their collision stays (operation tables, body jar, vat, plague and Westfall barrels, bookshelves, a training dummy and
-- the purple brazier and ritual circle in the east room). Each now has an object of the same model at the same place
-- and facing so it shows; the two Silverpine trees whose trunks are buried above the ceiling are left alone.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `AIName`, `ScriptName`) VALUES (326574, 5, 279, 'Sepulcher Westfall Barrel', 1, 0, 0, '', '') ON DUPLICATE KEY UPDATE `type` = 5, `displayId` = 279, `name` = 'Sepulcher Westfall Barrel', `size` = 1;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `AIName`, `ScriptName`) VALUES (326575, 5, 84063, 'Sepulcher Operation Table', 1, 0, 0, '', '') ON DUPLICATE KEY UPDATE `type` = 5, `displayId` = 84063, `name` = 'Sepulcher Operation Table', `size` = 1;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `AIName`, `ScriptName`) VALUES (326576, 5, 7292, 'Sepulcher Purple Brazier', 1, 0, 0, '', '') ON DUPLICATE KEY UPDATE `type` = 5, `displayId` = 7292, `name` = 'Sepulcher Purple Brazier', `size` = 1;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `AIName`, `ScriptName`) VALUES (326577, 5, 7470, 'Sepulcher Plague Barrel', 1, 0, 0, '', '') ON DUPLICATE KEY UPDATE `type` = 5, `displayId` = 7470, `name` = 'Sepulcher Plague Barrel', `size` = 1;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `AIName`, `ScriptName`) VALUES (326578, 5, 220009, 'Sepulcher Ritual Circle Small', 0.789, 0, 0, '', '') ON DUPLICATE KEY UPDATE `type` = 5, `displayId` = 220009, `name` = 'Sepulcher Ritual Circle Small', `size` = 0.789;

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12142457 AND 12142471;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142457, 326575, 0, 130, 13023, 1, 1, 524.73, 1712.24, 103.21, 5.0520, 0, 0, 0.577430, -0.816440, 300, 100, 1, '', 0, 'Sepulcher crypt operation table over hidden terrain doodad 1190959'),
(12142458, 326575, 0, 130, 13023, 1, 1, 524.73, 1716.0, 103.26, 4.4715, 0, 0, 0.786935, -0.617036, 300, 100, 1, '', 0, 'Sepulcher crypt operation table over hidden terrain doodad 1190962'),
(12142459, 326575, 0, 130, 13023, 1, 1, 542.65, 1712.24, 103.31, 1.1858, 0, 0, 0.558759, 0.829330, 300, 100, 1, '', 0, 'Sepulcher crypt operation table over hidden terrain doodad 1190942'),
(12142460, 326545, 0, 130, 13023, 1, 1, 542.89, 1704.36, 103.29, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt body jar over hidden terrain doodad 1190947'),
(12142461, 326543, 0, 130, 13023, 1, 1, 543.43, 1700.29, 103.27, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt vat over hidden terrain doodad 1190951'),
(12142462, 326577, 0, 130, 13023, 1, 1, 545.34, 1697.87, 103.31, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt plague barrel over hidden terrain doodad 1190965'),
(12142463, 326577, 0, 130, 13023, 1, 1, 546.47, 1696.89, 103.31, 5.3178, 0, 0, 0.464147, -0.885758, 300, 100, 1, '', 0, 'Sepulcher crypt plague barrel over hidden terrain doodad 1190967'),
(12142464, 326574, 0, 130, 13023, 1, 1, 564.98, 1645.32, 94.45, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt barrel over hidden terrain doodad 1218306'),
(12142465, 76545, 0, 130, 13023, 1, 1, 567.99, 1622.34, 94.45, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt bookshelf over hidden terrain doodad 1191020'),
(12142466, 76545, 0, 130, 13023, 1, 1, 567.99, 1627.96, 94.45, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt bookshelf over hidden terrain doodad 1191021'),
(12142467, 326569, 0, 130, 13023, 1, 1, 575.02, 1725.74, 94.35, 4.7054, 0, 0, 0.709571, -0.704634, 300, 100, 1, '', 0, 'Sepulcher crypt training dummy over hidden terrain doodad 1218310'),
(12142468, 326576, 0, 130, 13023, 1, 1, 579.1, 1584.5, 97.42, 4.9436, 0, 0, 0.620806, -0.783964, 300, 100, 1, '', 0, 'Sepulcher crypt purple brazier over hidden terrain doodad 1191012'),
(12142469, 326578, 0, 130, 13023, 1, 1, 579.24, 1584.35, 97.39, 4.9436, 0, 0, 0.620806, -0.783964, 300, 100, 1, '', 0, 'Sepulcher crypt ritual circle over hidden terrain doodad 1191016'),
(12142470, 76545, 0, 130, 13023, 1, 1, 587.23, 1622.98, 94.45, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt bookshelf over hidden terrain doodad 1191019'),
(12142471, 76545, 0, 130, 13023, 1, 1, 587.23, 1628.6, 94.45, 4.7124, 0, 0, 0.707107, -0.707107, 300, 100, 1, '', 0, 'Sepulcher crypt bookshelf over hidden terrain doodad 1191006');

-- Sepulcher crypts, set in game with World Edit: Marcie and Marcus Finch in the library moved; the training hall's
-- target dummies and the Deathguards drilling at them lined up again, and one Deathguard removed
UPDATE `creature` SET `position_x` = 588.415, `position_y` = 1645.354, `position_z` = 94.452, `orientation` = 3.1947 WHERE `guid` = 12105109 AND `id` = 500337;
UPDATE `creature` SET `position_x` = 584.712, `position_y` = 1637.97, `position_z` = 94.453, `orientation` = 3.1633 WHERE `guid` = 12105110 AND `id` = 360002;
UPDATE `creature` SET `position_x` = 568.793, `position_y` = 1692.666, `position_z` = 94.346, `orientation` = 3.0478 WHERE `guid` = 12105129 AND `id` = 500341;
UPDATE `creature` SET `position_x` = 569.063, `position_y` = 1686.864, `position_z` = 94.346, `orientation` = 3.1263 WHERE `guid` = 12105127 AND `id` = 500341;
UPDATE `creature` SET `position_x` = 568.43, `position_y` = 1698.335, `position_z` = 94.346, `orientation` = 3.2057 WHERE `guid` = 12105128 AND `id` = 500341;
UPDATE `creature` SET `position_x` = 576.663, `position_y` = 1707.307, `position_z` = 94.346, `orientation` = 3.1538 WHERE `guid` = 12105130 AND `id` = 500341;

DELETE FROM `smart_scripts` WHERE `entryorguid` = -12106000 AND `source_type` = 0;
DELETE FROM `creature_addon` WHERE `guid` = 12106000;
DELETE FROM `creature` WHERE `guid` = 12106000 AND `id` = 500341;

UPDATE `gameobject` SET `position_x` = 565.917, `position_y` = 1681.319, `position_z` = 94.346, `orientation` = 0.12, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.059964, `rotation3` = -0.998201 WHERE `guid` = 12105101 AND `id` = 326569;
UPDATE `gameobject` SET `position_x` = 566.366, `position_y` = 1687.076, `position_z` = 94.346, `orientation` = 0, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0, `rotation3` = 1 WHERE `guid` = 12105102 AND `id` = 326569;
UPDATE `gameobject` SET `position_x` = 566.113, `position_y` = 1692.799, `position_z` = 94.346, `orientation` = 0, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0, `rotation3` = 1 WHERE `guid` = 12105103 AND `id` = 326569;
UPDATE `gameobject` SET `position_x` = 565.829, `position_y` = 1698.353, `position_z` = 94.346, `orientation` = 0, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0, `rotation3` = 1 WHERE `guid` = 12105104 AND `id` = 326569;
UPDATE `gameobject` SET `position_x` = 599.003, `position_y` = 1682.534, `position_z` = 94.346, `orientation` = 3.05, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.998952, `rotation3` = -0.04578 WHERE `guid` = 12106100 AND `id` = 326569;
UPDATE `gameobject` SET `position_x` = 598.984, `position_y` = 1688.1, `position_z` = 94.346, `orientation` = 3.2, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.999574, `rotation3` = 0.0292 WHERE `guid` = 12106101 AND `id` = 326569;

-- Sepulcher spots set in game with World Edit: the two crypt fence guards, Andrew Hilbert, Apothecary Renferrel and
-- Guillaume Sorouy
UPDATE `creature` SET `position_x` = 541.15, `position_y` = 1652.668, `position_z` = 107.558, `orientation` = 1.5563 WHERE `guid` = 12142454 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 529.543, `position_y` = 1652.33, `position_z` = 107.558, `orientation` = 1.51 WHERE `guid` = 12142453 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 569.615, `position_y` = 1600.133, `position_z` = 131.81, `orientation` = 4.4795 WHERE `guid` = 17622 AND `id` = 3556;
UPDATE `creature` SET `position_x` = 573.052, `position_y` = 1599.095, `position_z` = 131.823, `orientation` = 4.3193 WHERE `guid` = 17612 AND `id` = 1937;
UPDATE `creature` SET `position_x` = 574.687, `position_y` = 1571.507, `position_z` = 132.756, `orientation` = 5.6851 WHERE `guid` = 17625 AND `id` = 3557;

-- Sebastian Meloche (3553, one spawn) at the Sepulcher anvil, moved with World Edit, hammers his mace on the anvil every
-- 4-5 s: one cycle of the work animation (emote state 233) through a short action list
UPDATE `creature` SET `position_x` = 574.751, `position_y` = 1573.575, `position_z` = 132.686, `orientation` = 0.6939 WHERE `guid` = 17623 AND `id` = 3553;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3553;

DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3553 AND `source_type` = 0) OR (`entryorguid` = 355300 AND `source_type` = 9);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3553, 0, 0, 0, 1, 0, 100, 0, 2000, 3000, 4000, 5000, 0, 0, 80, 355300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sebastian Meloche - Out of Combat - Run Script (hammer the anvil)'),
(355300, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 233, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sebastian Meloche - Script - Start Work Emote'),
(355300, 9, 1, 0, 0, 0, 100, 0, 1400, 1400, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sebastian Meloche - Script - Stop Work Emote');

-- Feralas. Tamsin Levray and the Ink Making chain, 900470 through 900472.
-- The quest records, objectives, marks and rewards are in the common leveling migration.
-- CoA WDB 930004 and 65202. Display 990003 is absent from the installed client.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `HealthModifier`, `ManaModifier`)
VALUES
(930004, 'Tamsin Levray', '', 65202, 46, 46, 35, 3, 0, 2000, 2000, 1, 0, 2048, 7, 0, 1.3, 1) AS incoming
ON DUPLICATE KEY UPDATE
`name` = incoming.`name`, `subname` = incoming.`subname`, `gossip_menu_id` = incoming.`gossip_menu_id`,
`minlevel` = incoming.`minlevel`, `maxlevel` = incoming.`maxlevel`, `faction` = incoming.`faction`,
`npcflag` = incoming.`npcflag`, `rank` = incoming.`rank`, `BaseAttackTime` = incoming.`BaseAttackTime`,
`RangeAttackTime` = incoming.`RangeAttackTime`, `unit_class` = incoming.`unit_class`, `unit_flags` = incoming.`unit_flags`,
`unit_flags2` = incoming.`unit_flags2`, `type` = incoming.`type`, `type_flags` = incoming.`type_flags`,
`HealthModifier` = incoming.`HealthModifier`, `ManaModifier` = incoming.`ManaModifier`;

DELETE FROM `creature_template_model` WHERE `CreatureID` = 930004;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(930004, 0, 50, 1, 1);

-- A travelling storyteller in an Ivycloth mantle with a scribe's quill and field book.
DELETE FROM `creature_display_preset` WHERE `entry` = 930004;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(930004, 50, 1, 1, 1, 2, 3, 9, 3, 0, 0, 0, 21954, 7889, 22623, 22620, 22618, 43305, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 930004 AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(930004, 1, 450272, 43655, 0);

DELETE FROM `creature_template_addon` WHERE `entry` = 930004;
INSERT INTO `creature_template_addon` (`entry`, `bytes2`, `auras`) VALUES
(930004, 1, '');

-- SuperTrack 8970, 21201 and 21202 agree on Tamsin's spot outside the mound.
-- The five walkers use Exiles 86255, 86362, 86360, 86376 and 86333 with local floor heights.
-- Keep the other 40 archived walkers out of this circle except for the existing GUID 50800.
DELETE FROM `creature` WHERE `guid` BETWEEN 12831050 AND 12831055;
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12831050, 930004, 1, 1, -4524.34, 1854.14, 90.506, 3.69, 180, 0, 0),
(12831051, 7584, 1, 0, -4980.10, 1414.30, 58.131, 1.24, 300, 9, 1),
(12831052, 7584, 1, 0, -5117.94, 1513.51, 48.907, 3.85, 300, 9, 1),
(12831053, 7584, 1, 0, -5217.67, 1506.76, 51.355, 5.37, 300, 6, 1),
(12831054, 7584, 1, 0, -5272.22, 1471.47, 36.711, 2.31, 300, 7, 1),
(12831055, 7584, 1, 0, -5384.79, 1616.59, 50.491, 4.88, 300, 9, 1);

-- Reconstructed travel kit. Use the installed crate, short book stack and small lantern
-- art without the highlight on the battleground crate or an unrelated quest name.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `size`) VALUES
(1842510, 5, 287, 'Travelling Crate', 1),
(1842511, 5, 107, 'Field Journals', 1),
(1842512, 5, 6038, 'Reading Lantern', 0.5) AS incoming
ON DUPLICATE KEY UPDATE
`type` = incoming.`type`, `displayId` = incoming.`displayId`, `name` = incoming.`name`, `size` = incoming.`size`;

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (1842510, 1842511, 1842512);
INSERT INTO `gameobject_template_addon` (`entry`, `flags`) VALUES
(1842510, 16),
(1842511, 16),
(1842512, 16);

-- The top of the 0.622-yard crate at Z 90.383 supports the books and lamp.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12831050 AND 12831052;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(12831050, 1842510, 1, -4525.77, 1854.11, 90.383, 1.25, 0, 0, 0.58509727, 0.81096312, 300, 255, 1),
(12831051, 1842511, 1, -4525.47, 1854.015, 91.001, 5.96, 0, 0, 0.16089031, -0.98697229, 300, 255, 1),
(12831052, 1842512, 1, -4526.14, 1854.23, 91.004, 1.20, 0, 0, 0.56464247, 0.82533561, 300, 255, 1);

DELETE FROM `npc_text` WHERE `ID` = 65202;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(65202, 'Hi there! It’s always such a joy to see a new face, especially in a place this fun!\n\nI can hardly believe my luck, stumbling into such an interesting little town, full of folks you almost never get the chance to meet or talk to!\n\nThe only problem is, I can’t write it all down! Experiencing it is one thing, but writing and telling stories is my passion, and this place has inspired me so much that I’ve completely run out of ink. Oh, the irony!', 'Hi there! It’s always such a joy to see a new face, especially in a place this fun!\n\nI can hardly believe my luck, stumbling into such an interesting little town, full of folks you almost never get the chance to meet or talk to!\n\nThe only problem is, I can’t write it all down! Experiencing it is one thing, but writing and telling stories is my passion, and this place has inspired me so much that I’ve completely run out of ink. Oh, the irony!', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 65202 AND `TextID` = 65202;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (65202, 65202);

DELETE FROM `creature_queststarter` WHERE `quest` IN (900470, 900471, 900472);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(930004, 900470),
(930004, 900471),
(930004, 900472);

DELETE FROM `creature_questender` WHERE `quest` IN (900470, 900471, 900472);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(930004, 900470),
(930004, 900471),
(930004, 900472);

-- The CoA creature cache lists these items after the existing quest items.
DELETE FROM `creature_questitem`
WHERE (`CreatureEntry` IN (5881, 7584) AND `ItemId` = 900570)
   OR (`CreatureEntry` IN (5461, 5462) AND `ItemId` = 900571)
   OR (`CreatureEntry` IN (5244, 5245, 5246, 5247) AND `ItemId` = 900572);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(5881, 1, 900570),
(7584, 2, 900570),
(5461, 1, 900571),
(5462, 1, 900571),
(5244, 1, 900572),
(5245, 1, 900572),
(5246, 1, 900572),
(5247, 1, 900572);

-- One material per eligible kill. Keep every ordinary drop and existing quest intact.
DELETE FROM `creature_loot_template`
WHERE (`Entry` IN (5881, 7584) AND `Item` = 900570)
   OR (`Entry` IN (5461, 5462) AND `Item` = 900571)
   OR (`Entry` IN (5244, 5245, 5246, 5247) AND `Item` = 900572);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(5881, 900570, 0, 100, 1, 1, 0, 1, 1, 'Cursed Sycamore - Tree Sap'),
(7584, 900570, 0, 100, 1, 1, 0, 1, 1, 'Wandering Forest Walker - Tree Sap'),
(5461, 900571, 0, 100, 1, 1, 0, 1, 1, 'Sea Elemental - Pure Water Sample'),
(5462, 900571, 0, 100, 1, 1, 0, 1, 1, 'Sea Spray - Pure Water Sample'),
(5244, 900572, 0, 100, 1, 1, 0, 1, 1, 'Zukk''ash Stinger - Silithid Pigment Gland'),
(5245, 900572, 0, 100, 1, 1, 0, 1, 1, 'Zukk''ash Wasp - Silithid Pigment Gland'),
(5246, 900572, 0, 100, 1, 1, 0, 1, 1, 'Zukk''ash Worker - Silithid Pigment Gland'),
(5247, 900572, 0, 100, 1, 1, 0, 1, 1, 'Zukk''ash Tunneler - Silithid Pigment Gland');

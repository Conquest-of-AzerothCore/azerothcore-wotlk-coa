-- Bloom in the Ash. This shared field quest is separate from the nearby class trials.
-- The cache's display 765655 is unavailable. Use the local Cenarion regalia and antlers.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `rank`, `type`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `mingold`, `maxgold`) VALUES
(764812, 'Archdruid Thalasse', '', 0, 51, 51, 35, 2, 2, 768, 2048, 0, 1, 7, 1, 1, 1, 2000, 2000, 2, '', 0, 0, 0) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `gossip_menu_id` = incoming.`gossip_menu_id`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `unit_class` = incoming.`unit_class`,
  `unit_flags` = incoming.`unit_flags`,
  `unit_flags2` = incoming.`unit_flags2`,
  `dynamicflags` = incoming.`dynamicflags`,
  `rank` = incoming.`rank`,
  `type` = incoming.`type`,
  `HealthModifier` = incoming.`HealthModifier`,
  `ManaModifier` = incoming.`ManaModifier`,
  `DamageModifier` = incoming.`DamageModifier`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `flags_extra` = incoming.`flags_extra`,
  `AIName` = incoming.`AIName`,
  `lootid` = incoming.`lootid`,
  `mingold` = incoming.`mingold`,
  `maxgold` = incoming.`maxgold`;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (764812);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(764812, 0, 56, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (764812);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(764812, 56, 4, 1, 11, 1, 3, 5, 4, 6, 0, 26114, 106200, 0, 25178, 25104, 25111, 25106, 25107, 25108, 0, 0);

DELETE FROM `creature` WHERE `guid` = 12845000 AND `id` = 764812;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `MovementType`) VALUES
(12845000, 764812, 1, 490, 539, 0, -8157.5, -977.4, -178.877, 1.8, 120, 0);

DELETE FROM `creature_queststarter` WHERE `quest` IN (765100);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(764812, 765100);

DELETE FROM `creature_questender` WHERE `quest` IN (765100);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(764812, 765100);

-- Keep the recorded plant, opening lock and loot entry. Restrict the chest to this quest.
-- One pick depletes a bloom for 45 seconds. The existing quest item stacks to five.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data8`, `Data10`, `Data12`) VALUES
(815986, 3, 1016304, 'Sunfire Petal', 'Looting', 1.0, 1689, 815986, 1, 765100, 1, 1) AS incoming
ON DUPLICATE KEY UPDATE
  `type` = incoming.`type`,
  `displayId` = incoming.`displayId`,
  `name` = incoming.`name`,
  `castBarCaption` = incoming.`castBarCaption`,
  `size` = incoming.`size`,
  `Data0` = incoming.`Data0`,
  `Data1` = incoming.`Data1`,
  `Data3` = incoming.`Data3`,
  `Data8` = incoming.`Data8`,
  `Data10` = incoming.`Data10`,
  `Data12` = incoming.`Data12`;

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (815986);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(815986, 0, 4);

DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 815986 AND `Idx` = 0;
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(815986, 0, 511114, 0);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 815986 AND `Item` = 511114;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(815986, 511114, 0, 100, 1, 1, 0, 1, 1, 'Sunfire Petal - Bloom in the Ash');

DELETE FROM `gameobject` WHERE `guid` IN (12845001, 12845002, 12845003, 12845004, 12845005, 12845006, 12845007, 12845008, 12845009, 12845010, 12845011) AND `id` = 815986;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(12845001, 815986, 1, 490, 543, -7422.64, -340.64, -230.848, 4.82, 0.66805559, -0.74411137, 45, 255, 1),
(12845002, 815986, 1, 490, 543, -7417.64, -346.64, -229.904, 1.2, 0.56464247, 0.82533561, 45, 255, 1),
(12845003, 815986, 1, 490, 543, -7437.64, -333.64, -225.314, 0.38, 0.18885889, 0.98200424, 45, 255, 1),
(12845004, 815986, 1, 490, 543, -7429.64, -335.64, -227.397, 3.18, 0.99981562, -0.01920249, 45, 255, 1),
(12845005, 815986, 1, 490, 543, -7432.64, -350.64, -232.335, 5.79, 0.24410111, -0.96974979, 45, 255, 1),
(12845006, 815986, 1, 490, 538, -6280.06, -1550.95, -229.938, 2.11, 0.86990023, 0.49322773, 45, 255, 1),
(12845007, 815986, 1, 490, 538, -6274.06, -1537.95, -223.178, 0.65, 0.31930879, 0.94765073, 45, 255, 1),
(12845008, 815986, 1, 490, 538, -6268.06, -1562.95, -227.396, 3.66, 0.96659439, -0.25631091, 45, 255, 1),
(12845009, 815986, 1, 490, 538, -6284.06, -1563.95, -232.763, 1.02, 0.48817725, 0.87274451, 45, 255, 1),
(12845010, 815986, 1, 490, 1942, -7202.53, -2337.68, -231.278, 2.83, 0.98788828, 0.15516683, 45, 255, 1),
(12845011, 815986, 1, 490, 1942, -7196.53, -2334.68, -231.316, 5.28, 0.48082261, -0.87681789, 45, 255, 1);

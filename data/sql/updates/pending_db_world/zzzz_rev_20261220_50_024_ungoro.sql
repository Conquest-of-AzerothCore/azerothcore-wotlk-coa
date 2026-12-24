-- Bloom in the Ash. This shared field quest is separate from the nearby class trials.
-- The cache's display 765655 is unavailable. Use the local Cenarion regalia and antlers.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `rank`, `type`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `mingold`, `maxgold`) VALUES
(764812, 'Archdruid Thalasse', '', 0, 51, 51, 35, 2, 2, 768, 2048, 0, 1, 7, 1, 1, 1, 2000, 2000, 2, '', 0, 0, 0)
ON DUPLICATE KEY UPDATE
  `name` = VALUES(`name`),
  `subname` = VALUES(`subname`),
  `gossip_menu_id` = VALUES(`gossip_menu_id`),
  `minlevel` = VALUES(`minlevel`),
  `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`),
  `npcflag` = VALUES(`npcflag`),
  `unit_class` = VALUES(`unit_class`),
  `unit_flags` = VALUES(`unit_flags`),
  `unit_flags2` = VALUES(`unit_flags2`),
  `dynamicflags` = VALUES(`dynamicflags`),
  `rank` = VALUES(`rank`),
  `type` = VALUES(`type`),
  `HealthModifier` = VALUES(`HealthModifier`),
  `ManaModifier` = VALUES(`ManaModifier`),
  `DamageModifier` = VALUES(`DamageModifier`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `flags_extra` = VALUES(`flags_extra`),
  `AIName` = VALUES(`AIName`),
  `lootid` = VALUES(`lootid`),
  `mingold` = VALUES(`mingold`),
  `maxgold` = VALUES(`maxgold`);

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
(815986, 3, 1016304, 'Sunfire Petal', 'Looting', 1.0, 1689, 815986, 1, 765100, 1, 1)
ON DUPLICATE KEY UPDATE
  `type` = VALUES(`type`),
  `displayId` = VALUES(`displayId`),
  `name` = VALUES(`name`),
  `castBarCaption` = VALUES(`castBarCaption`),
  `size` = VALUES(`size`),
  `Data0` = VALUES(`Data0`),
  `Data1` = VALUES(`Data1`),
  `Data3` = VALUES(`Data3`),
  `Data8` = VALUES(`Data8`),
  `Data10` = VALUES(`Data10`),
  `Data12` = VALUES(`Data12`);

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

-- CoA September 4 cache: creature 611000, gossip 150009. The client lacks
-- display 449283. Use the goggled engineering crew model at the umbrella.
-- The six ledges and the existing Worldforged Prancefin pickup need no edits.
START TRANSACTION;

INSERT INTO `creature_template`
    (`entry`, `name`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `type`, `AIName`, `flags_extra`)
VALUES
    (611000, 'Fizzi Rocketsprocket', 61100, 55, 55, 35, 1, 1, 768, 7, 'SmartAI', 2)
ON DUPLICATE KEY UPDATE `gossip_menu_id` = IF(`name` = 'Fizzi Rocketsprocket', 61100, `gossip_menu_id`);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 611000 AND `Idx` = 0 AND `CreatureDisplayID` = 27321;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`)
VALUES (611000, 0, 27321, 1, 1);
DELETE FROM `creature` WHERE `guid` = 12845001 AND `id` = 611000;
INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`)
VALUES (12845001, 611000, 1, 490, 1942, -7461.22, -1795.55, -270.124, 1.1362, 120);

DELETE FROM `npc_text` WHERE `ID` = 150009 AND `text0_0` LIKE 'Hey there! I''m Fizzi Rocketsprocket,%';
INSERT INTO `npc_text` (`ID`, `text0_0`, `Probability0`) VALUES
    (150009, 'Hey there! I''m Fizzi Rocketsprocket, and I need your help! See that sparkly rocking horse toy up in the branches? My grandpappy hid something valuable inside it, and now it''s stuck up there after a windstorm!$B$BI built this rocket pack to get it, but... I''m TERRIFIED of heights! Can barely climb a stool without getting wobbly knees!$B$BYou can borrow my rocket pack to get up there. Whatever you find inside that horsey is yours to keep! Good luck, and try not to crash!', 1);
DELETE FROM `gossip_menu` WHERE `MenuID` = 61100 AND `TextID` = 150009;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (61100, 150009);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 61100 AND `OptionID` IN (0, 1) AND `OptionText` IN ('Let me try your rocket pack.', 'Here''s your rocket pack back, Fizzi.');
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`) VALUES
    (61100, 0, 0, 'Let me try your rocket pack.', 1, 1),
    (61100, 1, 0, 'Here''s your rocket pack back, Fizzi.', 1, 1);

-- The borrower self-casts the client's two-minute aura. OverrideSpellData 323
-- grants Power Boost!, Safe Landing and S.A.F.E.T.Y for the duration only.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (611000);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(611000, 0, 0, 2, 62, 0, 100, 0, 61100, 0, 0, 0, 0, 0, 134, 992468, 34, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fizzi Rocketsprocket - Borrow the rocket pack'),
(611000, 0, 1, 2, 62, 0, 100, 0, 61100, 1, 0, 0, 0, 0, 28, 992468, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fizzi Rocketsprocket - Return the rocket pack'),
(611000, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fizzi Rocketsprocket - Close gossip');

-- Never replace another temporary bar. Check again on selection, including
-- stale menus. Keep the parachute available if the player drifts off course.
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 61100 AND `SourceEntry` IN (0, 1) AND `Comment` LIKE 'Fizzi - %')
    OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 611000 AND `Comment` LIKE 'Fizzi - %')
    OR (`SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` IN (992467, 992469, 992473)
        AND (`Comment` LIKE '% - Require the rocket pack' OR `Comment` LIKE '% - Stay near the tree'));
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`,
     `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
    (15, 61100, 0, 102, 0, 293, 0, 1, 'Fizzi - Require a free action bar'),
    (15, 61100, 0, 102, 0, 78, 0, 1, 'Fizzi - Dismount before borrowing'),
    (15, 61100, 0, 106, 0, 0, 0, 1, 'Fizzi - Borrow out of combat'),
    (15, 61100, 1, 1, 0, 992468, 0, 0, 'Fizzi - Only offer to return an active pack'),
    (22, 1, 611000, 102, 0, 293, 0, 1, 'Fizzi - Do not overwrite an active action bar'),
    (22, 1, 611000, 102, 0, 78, 0, 1, 'Fizzi - Require an unmounted borrower'),
    (22, 1, 611000, 106, 0, 0, 0, 1, 'Fizzi - Require a borrower out of combat'),
    (17, 0, 992467, 1, 0, 992468, 0, 0, 'Power Boost! - Require the rocket pack'),
    (17, 0, 992467, 29, 0, 611000, 110, 0, 'Power Boost! - Stay near the tree'),
    (17, 0, 992469, 1, 0, 992468, 0, 0, 'Safe Landing - Require the rocket pack'),
    (17, 0, 992469, 29, 0, 611000, 110, 0, 'Safe Landing - Stay near the tree'),
    (17, 0, 992473, 1, 0, 992468, 0, 0, 'S.A.F.E.T.Y - Require the rocket pack');
COMMIT;

-- Un'Goro, Kalimdor 35/46. The tree and seven rotated ADT planks stay untouched.
-- The flat paired variant uses the same finished wood. Two overlapping halves
-- follow each slope below the original surface, including both ends.
START TRANSACTION;

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(1845320, 5, 1009827, 'Timber Footing', 0.508, 12340),
(1845321, 5, 1009827, 'Timber Footing', 0.355203, 12340),
(1845322, 5, 1009827, 'Timber Footing', 0.329902, 12340) ON DUPLICATE KEY UPDATE `displayId` = `displayId`;

DELETE FROM `gameobject`
WHERE `guid` BETWEEN 12845100 AND 12845113 AND `id` IN (1845320, 1845321, 1845322)
  AND `map` = 1 AND `Comment` LIKE 'Prancefin - landing support for ADT %';
INSERT INTO `gameobject`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
     `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`)
VALUES
(12845100, 1845320, 1, 490, 1942, 1, 1, -7467.56418, -1798.3482, -252.8942, 5.97027391, 0, 0, 0.155818182, -0.987785753, 120, 255, 1, 'Prancefin - landing support for ADT 797053'),
(12845101, 1845320, 1, 490, 1942, 1, 1, -7465.78067, -1792.9007, -252.86293, 5.97027391, 0, 0, 0.155818182, -0.987785753, 120, 255, 1, 'Prancefin - landing support for ADT 797053'),
(12845102, 1845321, 1, 490, 1942, 1, 1, -7469.98279, -1784.48307, -241.37898, 0.7954104, 0, 0, 0.387303668, 0.921952205, 120, 255, 1, 'Prancefin - landing support for ADT 797061'),
(12845103, 1845321, 1, 490, 1942, 1, 1, -7472.83526, -1781.66758, -241.37553, 0.7954104, 0, 0, 0.387303668, 0.921952205, 120, 255, 1, 'Prancefin - landing support for ADT 797061'),
(12845104, 1845321, 1, 490, 1942, 1, 1, -7485.52311, -1779.98047, -233.30426, 1.56347144, 0, 0, 0.704512306, 0.709691772, 120, 255, 1, 'Prancefin - landing support for ADT 797064'),
(12845105, 1845321, 1, 490, 1942, 1, 1, -7489.53082, -1779.93713, -233.36839, 1.56347144, 0, 0, 0.704512306, 0.709691772, 120, 255, 1, 'Prancefin - landing support for ADT 797064'),
(12845106, 1845321, 1, 490, 1942, 1, 1, -7494.4918, -1782.52672, -217.12626, 2.2429461, 0, 0, 0.900741247, 0.434356081, 120, 255, 1, 'Prancefin - landing support for ADT 797068'),
(12845107, 1845321, 1, 490, 1942, 1, 1, -7497.63665, -1785.01139, -217.1904, 2.2429461, 0, 0, 0.900741247, 0.434356081, 120, 255, 1, 'Prancefin - landing support for ADT 797068'),
(12845108, 1845321, 1, 490, 1942, 1, 1, -7499.80289, -1790.48048, -204.85839, 2.83552742, 0, 0, 0.988313343, 0.152436004, 120, 255, 1, 'Prancefin - landing support for ADT 797071'),
(12845109, 1845321, 1, 490, 1942, 1, 1, -7501.02385, -1794.29792, -204.92253, 2.83552742, 0, 0, 0.988313343, 0.152436004, 120, 255, 1, 'Prancefin - landing support for ADT 797071'),
(12845110, 1845322, 1, 490, 1942, 1, 1, -7497.19763, -1807.89668, -189.80456, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797074'),
(12845111, 1845322, 1, 490, 1942, 1, 1, -7494.09733, -1809.95698, -189.86461, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797074'),
(12845112, 1845321, 1, 490, 1942, 1, 1, -7496.38152, -1806.58235, -189.80758, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797073'),
(12845113, 1845321, 1, 490, 1942, 1, 1, -7493.04345, -1808.80066, -189.8717, 4.12934383, 0, 0, 0.880502285, -0.474041904, 120, 255, 1, 'Prancefin - landing support for ADT 797073');
COMMIT;

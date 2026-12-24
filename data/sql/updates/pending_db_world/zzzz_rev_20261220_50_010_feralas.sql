-- Feralas - Bonewhisper, Lunk and Calder Verass.
-- The fort and its furnishings already exist on the map. World map 1, zone 357.

INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`, `ExperienceModifier`)
VALUES
(449450, 'Bonewhisper', '', 65203, 46, 46, 35, 3, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.328, 1, 1),
(449181, 'Lunk', '', 36, 45, 45, 35, 3, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.15, 1, 1),
(930005, 'Calder Verass', '', 65351, 47, 47, 35, 3, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.34, 1, 1),
(449400, 'Subdued Gnoll', '', 0, 45, 45, 35, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.12, 1, 1),
(449398, 'Subdued Gnoll Brute', '', 0, 46, 46, 35, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.1, 1, 1),
(449399, 'Subdued Gnoll Shaman', '', 0, 45, 45, 35, 0, 0, 1, 2000, 2000, 2, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.05, 1, 1),
(900650, 'Daegan', '', 0, 47, 47, 14, 0, 0, 1, 2000, 2000, 2, 0, 2048, 0, 7, 0, 900650, 89, 455, 'SmartAI', 2.2, 1, 1),
(255427, 'Woodpaw Thrall', 'Bound Spirit', 0, 44, 44, 14, 0, 0, 0.82, 2000, 2000, 1, 0, 2048, 229, 6, 1, 0, 0, 0, '', 0.848, 1, 0),
(45238, 'Gerlunk', '', 0, 45, 45, 45, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 45238, 78, 420, 'SmartAI', 1.256, 1, 1),
(900751, 'Gordunni Musician', '', 0, 46, 46, 45, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 900751, 89, 455, 'SmartAI', 1.312, 1, 1),
(255428, 'Moonlight Echo', '', 0, 46, 46, 16, 0, 0, 1, 2000, 2000, 2, 0, 2048, 0, 10, 0, 255428, 0, 0, 'SmartAI', 2.1, 1, 1)
ON DUPLICATE KEY UPDATE
`name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`),
`maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`),
`DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`),
`unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`), `type` = VALUES(`type`),
`type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
`AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`);

-- Client displays for Bonewhisper, Lunk and the musician need matching server model data.
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (137226, 140591, 337322);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`) VALUES
(140591, 0.376, 1.5, 2, 0),
(137226, 1, 1.5, 0, 0),
(337322, 1, 1.5, 0, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (45238, 255427, 255428, 449181, 449398, 449399, 449400, 449450, 900650, 900751, 930005);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(449450, 0, 140591, 1.2, 1),
(449181, 0, 137226, 1.22, 1),
(930005, 0, 57, 1.0, 1),
(449400, 0, 8598, 1, 1),
(449398, 0, 543, 1, 1),
(449399, 0, 10796, 1, 1),
(900650, 0, 49, 1, 1),
(255427, 0, 543, 1, 1),
(45238, 0, 11561, 1, 1),
(900751, 0, 337322, 1.2, 1),
(255428, 0, 17607, 0.5, 1);

-- Calder carries a Highborne book. Daegan wears a hood and dark robes and wields Soulkeeper.
DELETE FROM `creature_display_preset` WHERE `entry` IN (900650, 930005);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(930005, 57, 5, 0, 1, 3, 1, 6, 4, 2, 0, 16951, 12073, 0, 12071, 13183, 12072, 12080, 0, 0, 0, 0),
(900650, 49, 1, 0, 1, 2, 7, 3, 0, 6, 0, 11992, 14752, 0, 14973, 0, 19010, 16492, 0, 14730, 0, 0);

-- Use a visible mandolin for the ogre. Club display 17160 also belongs to the quest item.
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (45238, 255427, 449398, 449399, 449400, 449450, 900650, 900751, 930005);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(449450, 1, 5303, 0, 0),
(930005, 1, 0, 12860, 0),
(449398, 1, 5301, 0, 0),
(449399, 1, 5303, 0, 0),
(900650, 1, 1607, 0, 0),
(255427, 1, 5301, 0, 0),
(45238, 1, 2130, 0, 0),
(900751, 1, 262631, 0, 0),
(449400, 1, 0, 0, 2551);

DELETE FROM `creature_template_addon` WHERE `entry` IN (45238, 255427, 449398, 449399, 449450, 900650, 900751, 930005);
INSERT INTO `creature_template_addon` (`entry`, `bytes2`, `auras`) VALUES
(449450, 1, ''),
(930005, 1, ''),
(449398, 1, ''),
(449399, 1, ''),
(900650, 1, ''),
(255427, 1, '28126'),
(45238, 1, ''),
(900751, 1, '');

DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (45238, 255428, 900751) OR (`CreatureEntry` = 5308 AND `ItemId` = 900550);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(5308, 0, 900550),
(45238, 0, 300123),
(900751, 0, 900562),
(255428, 0, 900561);

-- Rogue Vale Screechers already inhabit the three hunting areas. Leave their other loot intact.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (45238, 255428, 900650, 900751) OR (`Entry` = 5308 AND `Item` = 900550);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(900650, 1, 1000147, 100, 0, 1, 0, 1, 1, 'Daegan - World Loot Level 47'),
(900650, 4338, 0, 34.5246, 0, 1, 0, 1, 3, 'Daegan - Mageweave Cloth'),
(45238, 1, 1000145, 100, 0, 1, 0, 1, 1, 'Gerlunk - World Loot Level 45'),
(45238, 4338, 0, 34.5246, 0, 1, 0, 1, 3, 'Gerlunk - Mageweave Cloth'),
(900751, 1, 1000146, 100, 0, 1, 0, 1, 1, 'Gordunni Musician - World Loot Level 46'),
(900751, 4338, 0, 34.5246, 0, 1, 0, 1, 3, 'Gordunni Musician - Mageweave Cloth'),
(255428, 1, 1000046, 100, 0, 1, 0, 1, 1, 'Moonlight Echo - World Loot Level 46'),
(5308, 900550, 0, 75, 1, 1, 0, 1, 1, 'Rogue Vale Screecher - Wind Serpent Scales'),
(45238, 300123, 0, 100, 1, 1, 0, 1, 1, 'Gerlunk - Lunk''s Favorite Club'),
(900751, 900562, 0, 100, 1, 1, 0, 1, 1, 'Gordunni Musician - Ancient Mandolin'),
(255428, 900561, 0, 100, 1, 1, 0, 1, 1, 'Moonlight Echo - Orb of Moonlight');

-- The palisade encloses these three stock spawn points. Keep the original creatures, timers and wander radii.
UPDATE `creature` SET `position_x` = -4485.87, `position_y` = 1773.21, `position_z` = 105.937 WHERE `guid` = 50727 AND `id` = 5272 AND `map` = 1
  AND `position_x` BETWEEN -4527.73 AND -4527.57 AND `position_y` BETWEEN 1859.95 AND 1860.11 AND `position_z` BETWEEN 90.6425 AND 90.8025;
UPDATE `creature` SET `position_x` = -4548.26, `position_y` = 1786.85, `position_z` = 96.596 WHERE `guid` = 50917 AND `id` = 5287 AND `map` = 1
  AND `position_x` BETWEEN -4540.84 AND -4540.68 AND `position_y` BETWEEN 1858.12 AND 1858.28 AND `position_z` BETWEEN 90.2117 AND 90.3717;
UPDATE `creature` SET `position_x` = -4612.29, `position_y` = 1816.54, `position_z` = 92.39 WHERE `guid` = 50920 AND `id` = 5287 AND `map` = 1
  AND `position_x` BETWEEN -4556.96 AND -4556.8 AND `position_y` BETWEEN 1859.93 AND 1860.09 AND `position_z` BETWEEN 90.045 AND 90.205;

-- Fort, Rage Scar Hold, Gordunni Outpost and the Ruins of Isildien.
DELETE FROM `creature` WHERE `guid` BETWEEN 12825000 AND 12825015;
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(12825000, 449450, 1, 1, -4510.26, 1842.62, 93.15, 2.727, 180, 0, 0),
(12825001, 449181, 1, 0, -4516.71, 1895.07, 89.269, 4.32, 180, 0, 0),
(12825002, 930005, 1, 1, -4532.38, 1834.29, 93.655, 1.95, 180, 0, 0),
(12825003, 449400, 1, 0, -4513.95, 1833.66, 92.986, 5.28, 180, 0, 0),
(12825004, 449400, 1, 0, -4519, 1845, 93.405, 3.58, 180, 3, 1),
(12825005, 449399, 1, 1, -4511, 1892.6, 89.517, 2.735, 180, 0, 0),
(12825006, 449398, 1, 1, -4542, 1863, 89.783, 4.02, 180, 0, 0),
(12825007, 449400, 1, 0, -4552.66, 1862.9, 90.285, 1.795, 180, 0, 0),
(12825008, 449400, 1, 0, -4560, 1861.6, 90.862, 1.72, 180, 0, 0),
(12825009, 449400, 1, 1, -4547, 1825.4, 91.68, 4.33, 180, 0, 0),
(12825010, 449398, 1, 1, -4578, 1844, 88.588, 3.07, 180, 0, 0),
(12825011, 449400, 1, 0, -4585.8, 1860.1, 88.358, 2.37, 180, 3, 1),
(12825012, 900650, 1, 1, -3938.97, 1658.75, 134.607, 5.105, 90, 0, 0),
(12825013, 45238, 1, 1, -3526.48, 234.941, 149.446, 3.66, 90, 0, 0),
(12825014, 900751, 1, 1, -5507.93, 1045.38, 21.791, 1.61, 90, 0, 0),
(12825015, 255428, 1, 0, -5651.63, 1374.67, 78.446, 1.13, 90, 0, 0);

-- Unload the cargo, work at the smithy, aim down the range.
DELETE FROM `creature_addon` WHERE `guid` IN (12825007, 12825008, 12825009);
INSERT INTO `creature_addon` (`guid`, `bytes2`, `emote`) VALUES
(12825007, 1, 173),
(12825008, 1, 613),
(12825009, 2, 214);

DELETE FROM `creature_queststarter` WHERE `quest` IN (900450, 900451, 900452, 900460, 900461, 900480);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(449450, 900450),
(449450, 900451),
(449450, 900452),
(930005, 900460),
(930005, 900461),
(449181, 900480);

DELETE FROM `creature_questender` WHERE `quest` IN (900450, 900451, 900452, 900460, 900461, 900480);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(449450, 900450),
(449450, 900451),
(449450, 900452),
(930005, 900460),
(930005, 900461),
(449181, 900480);

-- Player cache greetings for Bonewhisper, Lunk and Calder Verass.
DELETE FROM `npc_text` WHERE `ID` IN (36, 65203, 65351);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `Probability0`) VALUES
(65203, 'Hhhrrk... spirits murmur soft today. Bonewhisper hears them between breaths. Bones remember everything. Even after flesh forgets. Hhh... they tell me things.', 'Hhhrrk... spirits murmur soft today. Bonewhisper hears them between breaths. Bones remember everything. Even after flesh forgets. Hhh... they tell me things.', 0, 1),
(36, 'This is Lunk home. Play nice and Lunk won''t smush you.', 'This is Lunk home. Play nice and Lunk won''t smush you.', 0, 1),
(65351, 'Greetings $C. What brings you to this corner of Feralas?  I myself have long held a fascination with the nearby elven ruins. In life I devoted myself to the study of ancient magics, with a keen focus on artifacts and relics. Their design, history, and most importantly the powers bound within are what fascinated me, fueling the pursuit for knowledge and discovery.  As you can see, death hardly put a damper on my work. It did, however, leave me decayed and slow. If you''ve a steady hand and a taste for coin, I could certainly could use some assistance, if you feel so daring.', 'Greetings $C. What brings you to this corner of Feralas?  I myself have long held a fascination with the nearby elven ruins. In life I devoted myself to the study of ancient magics, with a keen focus on artifacts and relics. Their design, history, and most importantly the powers bound within are what fascinated me, fueling the pursuit for knowledge and discovery.  As you can see, death hardly put a damper on my work. It did, however, leave me decayed and slow. If you''ve a steady hand and a taste for coin, I could certainly could use some assistance, if you feel so daring.', 0, 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (36, 65203, 65351);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(65203, 65203),
(36, 36),
(65351, 65351);

-- Core creates the linked sparkle at the crystal and removes it with the parent.
-- The link requires a trap type. A passive, spell-less visual cannot damage or target anyone.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data7`, `Data8`, `Data12`)
VALUES
(102062, 6, 1068821, 'Sparkle GO large Billboarded', '', 0.5, 0, 0, 0, 0, 0, 0),
(10003, 3, 1035196, 'Shimmering Crystal', 'Looting', 0.3, 259, 100341, 1, 102062, 900451, 1),
(255051, 3, 406, 'Ancient Statuette', 'Collecting', 1.0, 43, 255051, 0, 0, 900460, 0),
(255058, 3, 1387, 'Ancient Cache', '', 0.4, 43, 255058, 0, 0, 900461, 0)
ON DUPLICATE KEY UPDATE
`type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `castBarCaption` = VALUES(`castBarCaption`),
`size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`),
`Data7` = VALUES(`Data7`), `Data8` = VALUES(`Data8`), `Data12` = VALUES(`Data12`);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 102062;
INSERT INTO `gameobject_template_addon` (`entry`, `flags`) VALUES
(102062, 16);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 1 AND `SourceEntry` = 102062 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(30, 1, 102062, 0, 0, 9, 0, 900451, 0, 0, 'Show linked crystal sparkle while gathering Mountain Crystal Shards');

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (100341, 255051, 255058);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(100341, 900551, 0, 100, 1, 1, 0, 1, 1, 'Shimmering Crystal - Mountain Crystal Shard'),
(255051, 900560, 0, 100, 1, 1, 0, 1, 1, 'Ancient Statuette - Isildien Statuette'),
(255058, 900563, 0, 100, 1, 1, 0, 1, 1, 'Ancient Cache - Highborne Cache Relic');

-- Crystal outcrops below the Twin Colossals, the stone bench in Isildien and the floor of Shalzaru's Lair.
-- -- Match the 4.1 degree bench and 8.2 degree cave slopes. Sink the cache origin 8 mm for its raised base.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12825000 AND 12825012;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(12825000, 10003, 1, -3351.051, 2742.565, 70.345, 0.734, 0, 0, 0.35881683, 0.93340799, 300, 255, 1),
(12825001, 10003, 1, -3371.28, 2678.996, 68.231, 3.134, 0, 0, 0.99999279, 0.00379632, 300, 255, 1),
(12825002, 10003, 1, -3401.679, 2791.268, 74.904, 5.5339, 0, 0, 0.36593999, -0.93063845, 300, 255, 1),
(12825003, 10003, 1, -3422.659, 2778.358, 77.815, 1.6507, 0, 0, 0.73478523, 0.67829983, 300, 255, 1),
(12825004, 10003, 1, -3421.899, 2636.617, 69.95, 4.0507, 0, 0, 0.89845708, -0.43906135, 300, 255, 1),
(12825005, 10003, 1, -3434.581, 2669.577, 73.758, 0.1674, 0, 0, 0.0836023, 0.9964992, 300, 255, 1),
(12825006, 10003, 1, -3461.357, 2660.605, 79.319, 2.5674, 0, 0, 0.95907015, 0.2831686, 300, 255, 1),
(12825007, 10003, 1, -3448.259, 2618.158, 72.193, 4.9673, 0, 0, 0.61149027, -0.79125195, 300, 255, 1),
(12825008, 10003, 1, -3469.886, 2607.677, 76.821, 1.0841, 0, 0, 0.51589321, 0.8566529, 300, 255, 1),
(12825009, 10003, 1, -3470.251, 2636.07, 78.05, 3.4841, 0, 0, 0.98537189, -0.17041782, 300, 255, 1),
(12825010, 10003, 1, -3488.5, 2652.698, 85.254, 5.884, 0, 0, 0.19827009, -0.98014742, 300, 255, 1),
(12825011, 255051, 1, -5491.81, 1126.93, 44.337, 0.03, -0.0353196, 0.00752698, 0.0152734, 0.999231, 60, 255, 1),
(12825012, 255058, 1, -5575.96, 3512.62, 19.333, 4.8, 0.0695844, -0.0155378, 0.67536661, -0.73402761, 60, 255, 1);

-- Spawn-specific fights. Daegan can bind a single spirit for at most fifteen seconds.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (-12825015, -12825014, -12825013, -12825012);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `comment`) VALUES
(-12825012, 0, 0, 0, 0, 0, 100, 0, 300, 800, 4000, 5400, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 'Daegan - In combat - Cast Shadow Bolt'),
(-12825012, 0, 1, 0, 0, 0, 100, 0, 6600, 8200, 12100, 15300, 11, 26693, 0, 0, 0, 0, 0, 2, 0, 'Daegan - In combat - Cast Drain Life'),
(-12825012, 0, 2, 0, 2, 0, 100, 1, 0, 50, 0, 0, 12, 255427, 2, 15000, 1, 0, 0, 2, 0, 'Daegan - At half health - Bind one Woodpaw spirit to attack the victim'),
(-12825013, 0, 0, 0, 0, 0, 100, 0, 2300, 2900, 8600, 9500, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 'Gerlunk - In combat - Cast Strike'),
(-12825013, 0, 1, 0, 0, 0, 100, 0, 5600, 7200, 11000, 15000, 11, 10966, 0, 0, 0, 0, 0, 2, 0, 'Gerlunk - In combat - Cast Uppercut'),
(-12825014, 0, 0, 0, 0, 0, 100, 0, 2000, 4000, 15000, 20000, 11, 10967, 0, 0, 0, 0, 0, 1, 0, 'Gordunni Musician - In combat - Cast Echoing Roar'),
(-12825014, 0, 1, 0, 0, 0, 100, 0, 6200, 7800, 12400, 14800, 11, 8281, 0, 0, 0, 0, 0, 1, 0, 'Gordunni Musician - In combat - Cast Sonic Burst'),
(-12825015, 0, 0, 0, 0, 0, 100, 0, 300, 700, 12000, 15100, 11, 15798, 0, 0, 0, 0, 0, 2, 0, 'Moonlight Echo - In combat - Cast Moonfire'),
(-12825015, 0, 1, 0, 0, 0, 100, 0, 1800, 2700, 5500, 6800, 11, 8949, 64, 0, 0, 0, 0, 2, 0, 'Moonlight Echo - In combat - Cast Starfire');

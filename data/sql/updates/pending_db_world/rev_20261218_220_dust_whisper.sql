-- The Secret to Endless Labor. This job is available alongside Parts and Payback.
-- The letter's page number is recorded. The missing text on the page is reconstructed.
DELETE FROM `creature_queststarter` WHERE `quest` IN (255027);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(65315, 255027);

DELETE FROM `creature_questender` WHERE `quest` IN (255027);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(65315, 255027);

DELETE FROM `page_text` WHERE `ID` IN (14000);
INSERT INTO `page_text` (`ID`, `Text`, `NextPageID`, `VerifiedBuild`) VALUES
(14000, 'Lady Sreth''je,$B$BYou''ve charged me for six men. I sent you five. The fellow in the two sacks was the same fellow.$B$BFour of ''em are back at the rig. The fifth keeps walking into the lake. Ask Zanzil what I ought to give him, and take one charge off my bill.$B$BPaymaster''s Office$BLake Nazferiti$BVenture Company', 0, 0);

-- Q6Z6YnJSWS0, 03:46:55. The Tooth Collector sits facing the water.
-- His recorded single option opens an empty shop. The client sells grey items back to him.
-- Use the core's Speak icon with the spawn vendor flag for a merchant who only buys.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `type`, `rank`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags`, `unit_flags2`, `type_flags`, `flags_extra`, `IconName`, `gossip_menu_id`, `VerifiedBuild`) VALUES
(764865, 'Draz''jin', 'Tooth Collector', 30, 30, 120, 129, 8, 7, 0, 1.65, 1, 1, 2000, 2000, 512, 2048, 134217728, 2, 'Speak', 61409, 12340) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `unit_class` = incoming.`unit_class`,
  `type` = incoming.`type`,
  `rank` = incoming.`rank`,
  `HealthModifier` = incoming.`HealthModifier`,
  `ManaModifier` = incoming.`ManaModifier`,
  `DamageModifier` = incoming.`DamageModifier`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `unit_flags` = incoming.`unit_flags`,
  `unit_flags2` = incoming.`unit_flags2`,
  `type_flags` = incoming.`type_flags`,
  `flags_extra` = incoming.`flags_extra`,
  `IconName` = incoming.`IconName`,
  `gossip_menu_id` = incoming.`gossip_menu_id`,
  `VerifiedBuild` = incoming.`VerifiedBuild`;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (764865);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(764865, 0, 1478, 1, 1.0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (764865);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(764865, 1478, 8, 0, 8, 5, 5, 8, 6, 0, 0, 0, 12088, 0, 0, 20594, 67674, 0, 0, 21720, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (764865);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `emote`) VALUES
(764865, 1, 0, 0);

DELETE FROM `creature` WHERE `guid` IN (12847013);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `npcflag`, `Comment`) VALUES
(12847013, 764865, 0, 0, -11867.2, -314.22, 11.4954, 3.81, 120, 129, 'Draz''jin seated beside the rocket cart');

DELETE FROM `npc_text` WHERE `ID` IN (61409);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(61409, 'Mm... you come to da river too, huh? Good place for watchin'' and waitin''.\n\nYou ever seen a crocolisk smile? All teeth, no charm. Heh. But dem teeth... dey got power.\n\nI grind ''em down for charms, amulets, even powders. Good for strength, luck, even keepin'' da bad spirits away.\n\nYou bring me a good haul, and I’ll make it worth your while. ', 'Mm... you come to da river too, huh? Good place for watchin'' and waitin''.\n\nYou ever seen a crocolisk smile? All teeth, no charm. Heh. But dem teeth... dey got power.\n\nI grind ''em down for charms, amulets, even powders. Good for strength, luck, even keepin'' da bad spirits away.\n\nYou bring me a good haul, and I’ll make it worth your while. ', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (61409);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(61409, 61409);

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (61409);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(61409, 0, 1, 'What do you have to offer?', 3, 128, 0);

-- The Secret to Endless Labor. Hold one exchange across simultaneous hand-ins.
DELETE FROM `creature_text` WHERE `CreatureID` IN (65315, 764865);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(764865, 0, 0, 'I already heard you, you know. They''re buying potions from Zanzil, aren''t they?', 12, 0, 100, 0, 'Draz''jin - Overheard the letter'),
(65315, 0, 0, 'Five gold says you didn''t hear a thing.', 12, 0, 100, 1, 'Kwexle - Attempt to bargain'),
(764865, 1, 0, 'We agreed on ten gold.', 12, 0, 100, 0, 'Draz''jin - Old agreement');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (65315) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(65315, 0, 0, 0, 20, 0, 100, 0, 255027, 18000, 18000, 0, 0, 80, 1844501, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Kwexle - After receiving Venture Co. Communications - Let Draz''jin interrupt');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (1844501) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(1844501, 9, 0, 0, 0, 0, 100, 0, 1800, 1800, 0, 0, 0, 84, 0, 0, 0, 0, 0, 0, 19, 764865, 12, 0, 0, 'Draz''jin - Accuse the Venture Company of buying potions'),
(1844501, 9, 1, 0, 0, 0, 100, 0, 4700, 4700, 0, 0, 0, 84, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Kwexle - Offer him five gold'),
(1844501, 9, 2, 0, 0, 0, 100, 0, 2900, 2900, 0, 0, 0, 84, 1, 0, 0, 0, 0, 0, 19, 764865, 12, 0, 0, 'Draz''jin - Remind Kwexle of the price');

-- Q6Z6YnJSWS0 at 3:21:15 and 3:21:57. Her staff and robe exist in the shop data.
-- The installed client replaces the naga skin. The same preset retains her original equipment.
-- Give the unused female naga display physical dimensions only if it has no radius or reach.
UPDATE `creature_model_info` SET `BoundingRadius` = 1, `CombatReach` = 1
WHERE `DisplayID` = 17403 AND `Gender` = 1 AND `BoundingRadius` = 0 AND `CombatReach` = 0
AND NOT EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureDisplayID` = 17403);

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `type`, `rank`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags`, `unit_flags2`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `VerifiedBuild`) VALUES
(255287, 'Lady Sreth''je', NULL, 45, 45, 16, 0, 8, 7, 1, 12.5, 1, 1, 2000, 2000, 0, 2048, 0, 255287, 71, 265, 'SmartAI', 12340) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `unit_class` = incoming.`unit_class`,
  `type` = incoming.`type`,
  `rank` = incoming.`rank`,
  `HealthModifier` = incoming.`HealthModifier`,
  `ManaModifier` = incoming.`ManaModifier`,
  `DamageModifier` = incoming.`DamageModifier`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `unit_flags` = incoming.`unit_flags`,
  `unit_flags2` = incoming.`unit_flags2`,
  `type_flags` = incoming.`type_flags`,
  `lootid` = incoming.`lootid`,
  `mingold` = incoming.`mingold`,
  `maxgold` = incoming.`maxgold`,
  `AIName` = incoming.`AIName`,
  `VerifiedBuild` = incoming.`VerifiedBuild`;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (255287);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(255287, 0, 17403, 1, 1.0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (255287);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `item_chest`) VALUES
(255287, 17403, 35, 1, 8, 2, 12911);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255287);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(255287, 1, 2089526, 0, 0);

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (255287);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`) VALUES
(255287, 0, 355577);

DELETE FROM `creature` WHERE `guid` IN (12847000, 12847001, 12847002, 12847003, 12847004, 12847005, 12847006, 12847007, 12847008, 12847009, 12847010, 12847011, 12847012);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(12847000, 1491, 0, 1, -13557.0, -292.0, 15.752, 2.7468, 180, 2.0, 1, 'Dust Whisper Cavern - A1 - Zanzil Naga'),
(12847001, 1488, 0, 0, -13552.0, -303.0, 17.374, 1.86225, 180, 2.0, 1, 'Dust Whisper Cavern - A2 - Zanzil Zombie'),
(12847002, 1490, 0, 1, -13541.3, -329.6, 16.882, 2.48308, 180, 0.0, 0, 'Dust Whisper Cavern - B1 - Zanzil Witch Doctor'),
(12847003, 1488, 0, 0, -13532.8, -328.3, 17.912, 3.37815, 180, 2.0, 1, 'Dust Whisper Cavern - B2 - Zanzil Zombie'),
(12847004, 1491, 0, 1, -13510.9, -316.4, 15.423, 4.03605, 180, 0.0, 0, 'Dust Whisper Cavern - C1 - Zanzil Naga'),
(12847005, 1490, 0, 1, -13506.4, -304.0, 12.322, 4.39493, 180, 0.0, 0, 'Dust Whisper Cavern - C2 - Zanzil Witch Doctor'),
(12847006, 1488, 0, 0, -13476.4, -298.0, 8.323, 2.65711, 180, 1.5, 1, 'Dust Whisper Cavern - D1 - Zanzil Zombie'),
(12847007, 1491, 0, 1, -13463.5, -307.9, 3.874, 2.66539, 180, 1.5, 1, 'Dust Whisper Cavern - D2 - Zanzil Naga'),
(12847008, 1488, 0, 0, -13447.6, -346.7, 1.291, 3.63592, 180, 2.0, 1, 'Dust Whisper Cavern - E1 - Zanzil Zombie'),
(12847009, 1491, 0, 1, -13442.9, -352.1, 0.936, 3.08406, 180, 2.0, 1, 'Dust Whisper Cavern - E2 - Zanzil Naga'),
(12847010, 1490, 0, 1, -13477.0, -350.4, -0.913, 5.99173, 180, 0.0, 0, 'Dust Whisper Cavern - F1 - Zanzil Witch Doctor'),
(12847011, 1490, 0, 1, -13476.1, -356.8, -0.928, 0.26325, 180, 0.0, 0, 'Dust Whisper Cavern - F2 - Zanzil Witch Doctor'),
(12847012, 255287, 0, 1, -13484.8, -353.826, -1.936, 0.03969, 240, 0.0, 0, 'Dust Whisper Cavern - G - Lady Sreth''je');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-12847011, -12847010, -12847005, -12847002) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(-12847002, 0, 0, 0, 0, 0, 100, 0, 3000, 4000, 5000, 6000, 0, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Zanzil Witch Doctor - In combat - Shadow Bolt with combat movement as on entry 1490'),
(-12847002, 0, 1, 0, 2, 0, 100, 1, 1, 15, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Zanzil Witch Doctor - At 15 percent health - Run for assistance once'),
(-12847005, 0, 0, 0, 0, 0, 100, 0, 3000, 4000, 5000, 6000, 0, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Zanzil Witch Doctor - In combat - Shadow Bolt with combat movement as on entry 1490'),
(-12847005, 0, 1, 0, 2, 0, 100, 1, 1, 15, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Zanzil Witch Doctor - At 15 percent health - Run for assistance once'),
(-12847010, 0, 0, 0, 0, 0, 100, 0, 3000, 4000, 5000, 6000, 0, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Zanzil Witch Doctor - In combat - Shadow Bolt with combat movement as on entry 1490'),
(-12847010, 0, 1, 0, 2, 0, 100, 1, 1, 15, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Zanzil Witch Doctor - At 15 percent health - Run for assistance once'),
(-12847011, 0, 0, 0, 0, 0, 100, 0, 3000, 4000, 5000, 6000, 0, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Zanzil Witch Doctor - In combat - Shadow Bolt with combat movement as on entry 1490'),
(-12847011, 0, 1, 0, 2, 0, 100, 1, 1, 15, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 'Zanzil Witch Doctor - At 15 percent health - Run for assistance once');

-- Loot from local Zanzil Naga 1491, omitting the unrelated quest mixture.
-- The named staff and robe use the existing equipped gear roll. No extra equipment roll.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (255287);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(255287, 1, 1000145, 0, 0, 1, 5, 1, 1, 'Lady Sreth''je - World Loot Level 45'),
(255287, 1645, 0, 2, 0, 1, 0, 1, 1, 'Lady Sreth''je - Moonberry Juice'),
(255287, 4603, 0, 5, 0, 1, 0, 1, 3, 'Lady Sreth''je - Raw Spotted Yellowtail'),
(255287, 7973, 0, 36, 0, 1, 0, 1, 1, 'Lady Sreth''je - Big-mouth Clam'),
(255287, 17058, 0, 31, 0, 1, 0, 1, 1, 'Lady Sreth''je - Fish Oil'),
(255287, 44011, 44011, 10, 0, 1, 0, 1, 1, 'Lady Sreth''je - Green Hills of Stranglethorn'),
(255287, 355081, 0, 100, 1, 1, 0, 1, 1, 'Lady Sreth''je - The Secret to Endless Labor - Personal fallback for full bags');

DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (255287);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(255287, 0, 355081);

-- At 3:21:57 the letter is pushed into the player's bags before ordinary looting.
-- Store the first attacker’s party. Have each of them signal the dead contact once.
-- The spell requires a valid tap and checks both the character and the corpse.
-- Keep the normal quest-only personal slot if the item cannot be stored immediately.
-- A completed objective hides that slot and the existing item is unique (maxcount 1).
DELETE FROM `spell_dbc` WHERE `ID` IN (1844500);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx`, `AttributesEx2`, `AttributesEx3`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844500, 384, 1024, 69, 262144, 1, 11, -1, 3, 25, 1, 'Venture Co. Communications', 16712190);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (255287) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `comment`) VALUES
(255287, 0, 0, 0, 0, 0, 100, 0, 100, 300, 3850, 4050, 0, 11, 355577, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 'Lady Sreth''je - In combat - Cast Malefic Wrath on the current victim'),
(255287, 0, 1, 0, 32, 0, 100, 1, 1, 2147483647, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 'Lady Sreth''je - First damage - Remember the party that engaged her'),
(255287, 0, 3, 0, 6, 0, 100, 1, 0, 0, 0, 0, 0, 86, 1844500, 2, 12, 1, 0, 0, 1, 0, 0, 0, 0, 'Lady Sreth''je - On death - Check the party against the corpse''s tap'),
(255287, 0, 2, 0, 8, 0, 100, 0, 1844500, 0, 0, 0, 0, 56, 355081, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 'Lady Sreth''je - Personal letter signal - Hand the letter to the qualifying player');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 1844500) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 255287 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(17, 0, 1844500, 0, 0, 31, 1, 3, 255287, 0, 0, 'The contact must be Lady Sreth''je'),
(17, 0, 1844500, 0, 0, 36, 1, 0, 0, 0, 1, 'The contact must be dead'),
(17, 0, 1844500, 0, 0, 22, 0, 0, 0, 0, 0, 'Recipient must be on the Eastern Kingdoms map'),
(17, 0, 1844500, 0, 0, 26, 0, 1, 0, 0, 0, 'Recipient must be in the cave''s phase'),
(17, 0, 1844500, 0, 0, 35, 0, 1, 74, 4, 0, 'Only recipients within local party reward distance'),
(17, 0, 1844500, 0, 0, 36, 0, 0, 0, 0, 0, 'Leave an ordinary quest drop for a fallen party member'),
(22, 3, 255287, 0, 0, 47, 0, 255027, 8, 0, 0, 'Give the letter only for the unfinished errand'),
(22, 3, 255287, 0, 0, 2, 0, 355081, 1, 1, 1, 'No copy in the player''s bags or bank');

-- Thel'dralor. Ten caretakers share the acolytes' local art style.
-- Keep the existing Eldanna, Andriel and the captive Dalenian separate.
-- Scripted actors receive their SmartAI events in the related quest updates.
-- The added ruin is 4.59 yd above the original Cliff Walker. Its body passes through
-- the pavilion floor. Keep its five-yard wander on the nearby open slope in area 5520.
UPDATE `creature` SET `position_x` = 4830.12, `position_y` = -6922.74, `position_z` = 93.410
WHERE `guid` = 35169 AND `id` = 6148 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 5
  AND ABS(`position_x` - 4853.12) < 0.01 AND ABS(`position_y` + 6945.74) < 0.01
  AND ABS(`position_z` - 101.4) < 0.01;

-- Keep the original resident and avoid wandering into Ir’lynn and the path to her quarters.
UPDATE `creature` SET `position_x` = 4486.49, `position_y` = -6844.93, `position_z` = 138.299, `wander_distance` = 5
WHERE `guid` = 35156 AND `id` = 6147 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` - 4522.49) < 0.01 AND ABS(`position_y` + 6842.93) < 0.01
  AND ABS(`position_z` - 138.786) < 0.01;

-- Keep the original resident and avoid wandering into the north turn of Aerithel’s vigil.
UPDATE `creature` SET `position_x` = 4657.74, `position_y` = -6970.29, `position_z` = 108.299, `wander_distance` = 5
WHERE `guid` = 35131 AND `id` = 6147 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` - 4651.74) < 0.01 AND ABS(`position_y` + 6998.29) < 0.01
  AND ABS(`position_z` - 107.337) < 0.01;

-- Keep the original resident and avoid wandering into the well where Nerielle takes prayers.
UPDATE `creature` SET `position_x` = 4340.61, `position_y` = -7044.46, `position_z` = 131.391, `wander_distance` = 5
WHERE `guid` = 35859 AND `id` = 8766 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` - 4344.61) < 0.01 AND ABS(`position_y` + 7058.46) < 0.01
  AND ABS(`position_z` - 131.464) < 0.01;

-- Keep the original resident and avoid wandering into the path to Theladrin.
UPDATE `creature` SET `position_x` = 4404.01, `position_y` = -7215.52, `position_z` = 107.689, `wander_distance` = 10
WHERE `guid` = 35846 AND `id` = 8764 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` - 4396.01) < 0.01 AND ABS(`position_y` + 7203.52) < 0.01
  AND ABS(`position_z` - 110.802) < 0.01;

-- Move the suspended Cliff Thunderer off the wall to the open terrace beyond the Champion.
UPDATE `creature` SET `position_x` = 4644.14, `position_y` = -6889.65, `position_z` = 137.863
WHERE `guid` = 35140 AND `id` = 6147 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 5
  AND ABS(`position_x` - 4647.14) < 0.01 AND ABS(`position_y` + 6864.65) < 0.01
  AND ABS(`position_z` - 140.776) < 0.01;

-- Restore footing on the temple floor beside the broken masonry.
UPDATE `creature` SET `position_x` = 3874.12, `position_y` = -7193.29, `position_z` = 22.431
WHERE `guid` = 36482 AND `id` = 6137 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 5
  AND ABS(`position_x` - 3875.12) < 0.01 AND ABS(`position_y` + 7199.69) < 0.01
  AND ABS(`position_z` - 22.4043) < 0.01;

-- Clear the tree trunk and allow the Cliff Walker its full patrol radius near the tablets.
UPDATE `creature` SET `position_x` = 4586.81, `position_y` = -7025.36, `position_z` = 103.963
WHERE `guid` = 35183 AND `id` = 6148 AND `map` = 1 AND `MovementType` = 1 AND `wander_distance` = 10
  AND ABS(`position_x` - 4552.81) < 0.01 AND ABS(`position_y` + 7045.36) < 0.01
  AND ABS(`position_z` - 104.68) < 0.01;

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `rank`, `type`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `mingold`, `maxgold`) VALUES
(916177, 'Groundskeeper Dalenian', 'Caretaker of the Fading Light', 184400, 50, 50, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0),
(916178, 'Well-Watcher Nerielle', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0),
(916179, 'Well-Watcher Delvanna', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0),
(916180, 'Well-Watcher Karania', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0),
(916181, 'Priestess Filaria', 'Caretaker of the Fading Light', 184404, 50, 50, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0),
(916182, 'Priestess Ir''lynn', 'Caretaker of the Fading Light', 184405, 50, 50, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0),
(916183, 'Groundskeeper Theladrin', 'Caretaker of the Fading Light', 184406, 45, 45, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0),
(916187, 'Acolyte Leniara', 'Caretaker of the Fading Light', 184410, 45, 45, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0),
(916188, 'High Priestess Aerithel Sorrowsong', 'Caretaker of the Fading Light', 184411, 55, 55, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0),
(916190, 'Acolyte Thiandris', 'Caretaker of the Fading Light', 184413, 45, 45, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0)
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

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (916177, 916178, 916179, 916180, 916181, 916182, 916183, 916187, 916188, 916190);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(916177, 0, 55, 1, 1, 0),
(916178, 0, 56, 1, 1, 0),
(916179, 0, 56, 1, 1, 0),
(916180, 0, 56, 1, 1, 0),
(916181, 0, 56, 1, 1, 0),
(916182, 0, 56, 1, 1, 0),
(916183, 0, 55, 1, 1, 0),
(916187, 0, 56, 1, 1, 0),
(916188, 0, 56, 1, 1, 0),
(916190, 0, 56, 1, 1, 0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (916177, 916178, 916179, 916180, 916181, 916182, 916183, 916187, 916188, 916190);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(916177, 55, 4, 0, 11, 2, 3, 4, 6, 3, 0, 0, 0, 5260, 165955, 8590, 165879, 3797, 14382, 157891, 0, 0),
(916178, 56, 4, 1, 5, 1, 4, 5, 1, 2, 0, 0, 0, 5260, 21702, 165956, 25111, 14895, 20648, 0, 0, 0),
(916179, 56, 4, 1, 5, 2, 1, 6, 4, 5, 0, 0, 0, 5260, 21702, 165956, 25111, 14895, 20648, 0, 0, 0),
(916180, 56, 4, 1, 5, 0, 3, 4, 6, 3, 0, 0, 0, 5260, 21702, 165956, 25111, 14895, 20648, 0, 0, 0),
(916181, 56, 4, 1, 5, 1, 3, 0, 6, 6, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916182, 56, 4, 1, 5, 2, 1, 7, 5, 4, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916183, 55, 4, 0, 11, 0, 1, 3, 4, 4, 0, 0, 2679, 5260, 165955, 8590, 165961, 11704, 20635, 157891, 0, 0),
(916187, 56, 4, 1, 5, 0, 5, 2, 0, 3, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20695, 0),
(916188, 56, 4, 1, 5, 0, 2, 5, 4, 6, 0, 145350, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916190, 56, 4, 1, 5, 2, 3, 7, 1, 4, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20695, 0);

-- Aerithel carries the Book of Highborne Hymns. The watchers kneel and Filaria channels.
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (916188);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(916188, 1, 0, 62235, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (916178, 916179, 916180, 916181, 916188);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `emote`) VALUES
(916178, 8, 1, 0),
(916179, 8, 1, 0),
(916180, 8, 1, 0),
(916181, 0, 1, 468),
(916188, 0, 1, 0);

DELETE FROM `creature` WHERE `guid` IN (12840000, 12840001, 12840002, 12840003, 12840004, 12840005, 12840006, 12840010, 12840011, 12840013) AND `id` IN (916177, 916178, 916179, 916180, 916181, 916182, 916183, 916187, 916188, 916190);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `MovementType`) VALUES
(12840000, 916177, 1, 16, 5520, 0, 4849.68, -6949.87, 105.986, 4.13, 120, 0),
(12840001, 916178, 1, 16, 5520, 0, 4355.59, -7081.6, 132.729, 0.58, 120, 0),
(12840002, 916179, 1, 16, 5520, 0, 4618.81, -6790.16, 214.95, 3.78, 120, 0),
(12840003, 916180, 1, 16, 2804, 0, 4655.02, -7024.01, 104.707, 4.56, 120, 0),
(12840004, 916181, 1, 16, 5520, 0, 4467.63, -6966.21, 110.012, 2.56, 120, 0),
(12840005, 916182, 1, 16, 5520, 0, 4532.82, -6821.61, 140.833, 3.65, 120, 0),
(12840006, 916183, 1, 16, 5520, 0, 4371.87, -7184.01, 118.661, 1.07, 120, 0),
(12840010, 916187, 1, 16, 5520, 0, 4787.8, -6827.65, 89.657, 1.68, 120, 0),
(12840011, 916188, 1, 16, 2804, 1, 4659.58, -7058.54, 104.301, 3.52, 120, 0),
(12840013, 916190, 1, 16, 5520, 0, 4689.85, -6869.74, 138.089, 3.63, 120, 0);

-- Player-cache greetings. Keep the later story conversations in their respective scripts.
DELETE FROM `npc_text` WHERE `ID` IN (23200, 23203, 55678, 55681, 55683, 55684, 55688);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(55683, '<Groundskeeper Dalenian is startled as you approach, his eyes glancing around uneasily.>$B$BDid... ah... did you need something?', '<Groundskeeper Dalenian is startled as you approach, his eyes glancing around uneasily.>$B$BDid... ah... did you need something?', 1),
(55678, 'Apologies, but I can''t talk with you right now - I dare not glance away from my spellwork.$B$BIt''s taken me so long... I''m so close... I can feel it!', 'Apologies, but I can''t talk with you right now - I dare not glance away from my spellwork.$B$BIt''s taken me so long... I''m so close... I can feel it!', 1),
(55688, 'I don’t often see new faces here… unless they’ve been that heavily scarred from a gruesome death, that is.$B$BHah… forgive me, gallows humor.$B$BThe others may think ill of me for smiling when our people are in such a state... but sorrow spreads fast enough on its own.$B$BBetter to balance it with a jest or two, don’t you think?', 'I don’t often see new faces here… unless they’ve been that heavily scarred from a gruesome death, that is.$B$BHah… forgive me, gallows humor.$B$BThe others may think ill of me for smiling when our people are in such a state... but sorrow spreads fast enough on its own.$B$BBetter to balance it with a jest or two, don’t you think?', 1),
(55684, 'Every stone has a memory, every path a story. I keep them as best I can… so do tread carefully, friend.$B$BWhat you see scattered here are not just stones and bones, but fragments of lives once lived. Treat them gently, and they will welcome you.', 'Every stone has a memory, every path a story. I keep them as best I can… so do tread carefully, friend.$B$BWhat you see scattered here are not just stones and bones, but fragments of lives once lived. Treat them gently, and they will welcome you.', 1),
(23200, 'What the... a mortal, here in the Remnants?$B$BIt matters not, leave me be. I have rites to attend to.', 'What the... a mortal, here in the Remnants?$B$BIt matters not, leave me be. I have rites to attend to.', 1),
(23203, 'Greetings, wanderer. Have you come to join my walk in the echoes of the lost?$B$BTread carefully, not all spirits shall welcome your company. It is no slight against you, but you are not one of us, a highborne of Thel’dralor.$B$BThese spirits who linger are our friends, our families, and know of us well. Our hearts are bound in the same sorrow as their own, and for that, we are recognized.$B$BI cannot promise the same for you.', 'Greetings, wanderer. Have you come to join my walk in the echoes of the lost?$B$BTread carefully, not all spirits shall welcome your company. It is no slight against you, but you are not one of us, a highborne of Thel’dralor.$B$BThese spirits who linger are our friends, our families, and know of us well. Our hearts are bound in the same sorrow as their own, and for that, we are recognized.$B$BI cannot promise the same for you.', 1),
(55681, 'You’d think, with so much sorrow here, I’d be grateful for any distraction… but every time I try to help, I feel like I only make things worse.$B$BSometimes I wonder if the others would be better off without me… but then I remember someone has to carry the baskets. Even if I spill half the berries along the way…$B$BStill… I''m here, I''m helping, and I have to keep trying. I have to...', 'You’d think, with so much sorrow here, I’d be grateful for any distraction… but every time I try to help, I feel like I only make things worse.$B$BSometimes I wonder if the others would be better off without me… but then I remember someone has to carry the baskets. Even if I spill half the berries along the way…$B$BStill… I''m here, I''m helping, and I have to keep trying. I have to...', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (184400, 184404, 184405, 184406, 184410, 184411, 184413) AND `TextID` IN (23200, 23203, 55678, 55681, 55683, 55684, 55688);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184400, 55683),
(184404, 55678),
(184405, 55688),
(184406, 55684),
(184410, 23200),
(184411, 23203),
(184413, 55681);

-- Azshara. The missing groundskeeper, Trapped in Darkness and the Legash encampments.
-- The returned Dalenian and High Priestess are supplied by the companion Thel'dralor posts.
-- Duties of the Devout credits the rescue on 85008 hand-in at Aerithel, never at the cave mouth.

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags`, `unit_flags2`, `flags_extra`, `type`, `family`, `type_flags`, `rank`, `AIName`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `ExperienceModifier`, `lootid`, `mingold`, `maxgold`) VALUES
(916192, 'Groundskeeper Dalenian', 'Caretaker of the Fading Light', 50, 50, 35, 2, 2, 2000, 2000, 0, 2048, 0, 7, 0, 0, 0, 'SmartAI', 2.5, 1.0, 1, 0, 0, 0, 0),
(916200, 'Torturer Xorthal', '', 53, 53, 90, 0, 2, 2000, 2000, 0, 2048, 0, 3, 134, 1, 0, 'SmartAI', 2.0, 3.0, 1.1, 1, 916200, 180, 255),
(916201, 'Servant of Xorthal', '', 51, 52, 90, 0, 1, 2000, 2000, 0, 2048, 0, 3, 134, 1, 0, 'SmartAI', 1.0, 1.0, 1, 1, 916201, 91, 124),
(916202, 'Tortured Spirit', '', 51, 52, 21, 0, 2, 2000, 2000, 0, 2048, 0, 6, 229, 1, 0, 'SmartAI', 1.0, 1.0, 1, 1, 916202, 91, 124),
(916377, 'Summoned Treant', 'Dalenian''s Protector', 50, 50, 250, 0, 1, 2000, 2000, 0, 2048, 0, 7, 0, 0, 0, 'SmartAI', 1.312, 1.0, 1, 0, 0, 0, 0),
(765353, 'Quest Credit Dummy', 'Sinstalis / Bruce', 1, 1, 35, 0, 1, 2000, 2000, 33555202, 2048, 128, 10, 0, 0, 0, 'SmartAI', 1000.0, 1000.0, 0, 0, 0, 0, 0)
ON DUPLICATE KEY UPDATE
  `name` = VALUES(`name`),
  `subname` = VALUES(`subname`),
  `minlevel` = VALUES(`minlevel`),
  `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`),
  `npcflag` = VALUES(`npcflag`),
  `unit_class` = VALUES(`unit_class`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_flags` = VALUES(`unit_flags`),
  `unit_flags2` = VALUES(`unit_flags2`),
  `flags_extra` = VALUES(`flags_extra`),
  `type` = VALUES(`type`),
  `family` = VALUES(`family`),
  `type_flags` = VALUES(`type_flags`),
  `rank` = VALUES(`rank`),
  `AIName` = VALUES(`AIName`),
  `HealthModifier` = VALUES(`HealthModifier`),
  `ManaModifier` = VALUES(`ManaModifier`),
  `DamageModifier` = VALUES(`DamageModifier`),
  `ExperienceModifier` = VALUES(`ExperienceModifier`),
  `lootid` = VALUES(`lootid`),
  `mingold` = VALUES(`mingold`),
  `maxgold` = VALUES(`maxgold`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (765353, 916192, 916200, 916201, 916202, 916377);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(916192, 0, 55, 1, 1.0),
(916200, 0, 2687, 1, 1.0),
(916201, 0, 2878, 1, 1.0),
(916202, 0, 10701, 1, 0.25),
(916202, 1, 10702, 1, 0.25),
(916202, 2, 146, 1, 0.25),
(916202, 3, 11423, 1, 0.25),
(916377, 0, 15485, 1, 1.0),
(765353, 0, 4629, 1, 1.0);

-- The captive and the groundskeeper at his post wear the same clothes and have the same face.
DELETE FROM `creature_display_preset` WHERE `entry` IN (916192);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(916192, 55, 4, 0, 11, 2, 3, 4, 6, 3, 0, 0, 0, 5260, 165955, 8590, 165879, 3797, 14382, 157891, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (916200, 916201);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(916200, 1, 5285, 0, 0),
(916201, 1, 14874, 14874, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (916192, 916200, 916201);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `auras`) VALUES
(916192, 8, 1, ''),
(916200, 0, 1, ''),
(916201, 0, 1, '');

-- Stock level references and local cloth, demonic and undead materials. Spirit sigils require an active objective.
DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (916202);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(916202, 0, 355003);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (916200, 916201, 916202);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(916200, 1, 1000153, 100, 0, 1, 0, 1, 1, 'Torturer Xorthal - World Loot Level 53'),
(916200, 14047, 0, 24.692, 0, 1, 0, 1, 2, 'Torturer Xorthal - Runecloth'),
(916200, 12662, 0, 4.0834, 0, 1, 0, 1, 1, 'Torturer Xorthal - Demonic Rune'),
(916200, 14256, 0, 3.7603, 0, 1, 0, 1, 1, 'Torturer Xorthal - Felcloth'),
(916201, 1, 1000151, 0, 0, 1, 5, 1, 1, 'Servant of Xorthal - World Loot Level 51'),
(916201, 2, 1000152, 0, 0, 1, 5, 1, 1, 'Servant of Xorthal - World Loot Level 52'),
(916201, 14047, 0, 24.692, 0, 1, 0, 1, 2, 'Servant of Xorthal - Runecloth'),
(916201, 12662, 0, 4.0834, 0, 1, 0, 1, 1, 'Servant of Xorthal - Demonic Rune'),
(916201, 14256, 0, 3.7603, 0, 1, 0, 1, 1, 'Servant of Xorthal - Felcloth'),
(916202, 1, 1000151, 0, 0, 1, 5, 1, 1, 'Tortured Spirit - World Loot Level 51'),
(916202, 2, 1000152, 0, 0, 1, 5, 1, 1, 'Tortured Spirit - World Loot Level 52'),
(916202, 14047, 0, 23.2236, 0, 1, 0, 1, 2, 'Tortured Spirit - Runecloth'),
(916202, 7972, 0, 5.465, 0, 1, 0, 1, 1, 'Tortured Spirit - Ichor of Undeath'),
(916202, 355003, 0, 100, 1, 1, 0, 1, 1, 'Tortured Spirit - Sigil of Thel''dralor');

-- Xorthal and the prisoner stand at the two recorded markers in the final chamber.
DELETE FROM `creature` WHERE `guid` IN (12841000, 12841001, 12841002, 12841010, 12841011, 12841012, 12841013, 12841014, 12841015, 12841016, 12841017, 12841018, 12841019, 12841020, 12841021, 12841022, 12841023, 12841024, 12841025, 12841026, 12841027);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(12841000, 916192, 1, 0, 4999.31, -6932.33, 95.22, 1.439, 45, 'The captive at the ritual circle'),
(12841001, 916200, 1, 1, 5000.6, -6922.57, 95.155, 4.581, 180, 'Torturer Xorthal overlooks the circle'),
(12841002, 765353, 1, 0, 4895.16, -7008.36, 104.924, 1.33, 60, 'Find the cave entrance'),
(12841010, 916201, 1, 1, 4900.0, -6984.0, 103.361, 4.18, 420, 'Servant of Xorthal in the cave'),
(12841011, 916202, 1, 0, 4916.0, -6961.0, 105.483, 2.44, 420, 'Tortured Spirit in the cave'),
(12841012, 916201, 1, 1, 4933.007, -6943.206, 101.262, 4.47, 420, 'Servant of Xorthal in the cave'),
(12841013, 916202, 1, 0, 4934.489, -6918.261, 97.044, 5.6, 420, 'Tortured Spirit in the cave'),
(12841014, 916202, 1, 0, 4939.489, -6899.261, 97.071, 3.8, 420, 'Tortured Spirit in the cave'),
(12841015, 916201, 1, 1, 4943.04, -6878.44, 97.223, 4.14, 420, 'Servant of Xorthal in the cave'),
(12841016, 916202, 1, 0, 4965.093, -6873.08, 94.126, 2.45, 420, 'Tortured Spirit in the cave'),
(12841017, 916201, 1, 1, 4989.0, -6858.0, 87.021, 3.89, 420, 'Servant of Xorthal in the cave'),
(12841018, 916202, 1, 0, 4985.0, -6832.0, 83.124, 4.85, 420, 'Tortured Spirit in the cave'),
(12841019, 916201, 1, 1, 4964.0, -6847.0, 79.011, 1.26, 420, 'Servant of Xorthal in the cave'),
(12841020, 916202, 1, 0, 4965.435, -6867.481, 78.24, 5.82, 420, 'Tortured Spirit in the cave'),
(12841021, 916202, 1, 0, 4964.811, -6891.948, 78.117, 1.5, 420, 'Tortured Spirit in the cave'),
(12841022, 916201, 1, 1, 4958.0, -6919.0, 78.102, 1.72, 420, 'Servant of Xorthal in the cave'),
(12841023, 916202, 1, 0, 4974.0, -6918.0, 81.262, 3.86, 420, 'Tortured Spirit in the cave'),
(12841024, 916202, 1, 0, 4982.811, -6891.948, 89.812, 5.4, 420, 'Tortured Spirit in the cave'),
(12841025, 916201, 1, 1, 4997.0, -6907.0, 94.345, 2.24, 420, 'Servant of Xorthal in the cave'),
(12841026, 916202, 1, 0, 4923.0, -6897.0, 104.938, 1.07, 420, 'Tortured Spirit in the cave'),
(12841027, 916201, 1, 1, 4916.0, -6916.0, 105.973, 1.37, 420, 'Servant of Xorthal in the cave');

-- Worn Diary Data1 is the client quest-list field. The queststarter relation binds it to 85007.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data8`) VALUES
(10190, 2, 6619, 'Worn Diary', 1, 0, 85008, 1, 0, 1),
(955152, 3, 406, 'Stolen Thel''dralor Offering', 1.65, 57, 955152, 0, 1, 85015)
ON DUPLICATE KEY UPDATE
  `type` = VALUES(`type`),
  `displayId` = VALUES(`displayId`),
  `name` = VALUES(`name`),
  `size` = VALUES(`size`),
  `Data0` = VALUES(`Data0`),
  `Data1` = VALUES(`Data1`),
  `Data2` = VALUES(`Data2`),
  `Data3` = VALUES(`Data3`),
  `Data8` = VALUES(`Data8`);

DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` IN (955152);
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`) VALUES
(955152, 0, 916011);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (955152);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(955152, 916011, 0, 100, 1, 1, 0, 1, 1, 'Stolen Thel''dralor Offering - Demonic Thieves');

-- The journal rests beside bottles on the stone table. The small relics follow the slope of each campsite.
DELETE FROM `gameobject` WHERE `guid` IN (12841000, 12841010, 12841011, 12841012, 12841013, 12841014, 12841015, 12841016, 12841017, 12841018, 12841019, 12841020, 12841021, 12841022, 12841023);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12841000, 10190, 1, 4844.01, -6951.1, 107.177, 2.87, 0, 0, 0.99079384, 0.13537935, 60, 255, 1, 'Groundskeeper Dalenian''s Worn Diary'),
(12841010, 955152, 1, 4768.31, -6634.54, 112.0337, 2.23, 0.04353437, 0.00696306, 0.89744075, 0.43892639, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841011, 955152, 1, 4742.54, -6621.07, 116.9648, 3.82, 0.14340753, 0.02124618, 0.93437469, -0.32546399, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841012, 955152, 1, 4769.91, -6625.0, 111.7739, 3.05, 0.0136782, 0.0126464, 0.99878612, 0.04559903, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841013, 955152, 1, 4766.67, -6648.16, 111.7663, 0.25, 0.00885666, 0.01400659, 0.12452388, 0.99207821, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841014, 955152, 1, 4770.68, -6641.71, 111.7493, 5.41, 0.00048662, -0.01563764, 0.42271317, -0.90612847, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841015, 955152, 1, 4783.08, -6637.34, 111.8137, 4.07, -0.01322256, 0.00856361, 0.89411598, -0.44755832, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841016, 955152, 1, 4783.16, -6627.77, 112.3402, 0.68, 0.01852892, -0.08425002, 0.33138288, 0.93954457, 60, 255, 1, 'Stolen offering at the western Legash encampment'),
(12841017, 955152, 1, 4509.01, -6386.98, 128.2999, 1.15, -0.00121771, -0.04027908, 0.54275476, 0.83892394, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841018, 955152, 1, 4509.9, -6398.09, 127.1241, 2.63, 0.05261081, -0.06588128, 0.96314667, 0.2554217, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841019, 955152, 1, 4500.97, -6395.05, 127.2081, 0.23, 0.0228522, -0.05013778, 0.11545637, 0.99178315, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841020, 955152, 1, 4492.14, -6400.49, 126.5115, 4.45, -0.03108976, 0.02055901, 0.79324219, -0.60776441, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841021, 955152, 1, 4490.72, -6366.87, 124.7732, 2.42, -0.02800048, -0.01143241, 0.93534898, 0.35243093, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841022, 955152, 1, 4520.95, -6367.0, 128.8233, 3.8, 0.04655138, 0.04479519, 0.9438036, -0.32413134, 60, 255, 1, 'Stolen offering at the central Legash encampment'),
(12841023, 955152, 1, 4523.04, -6376.72, 128.9716, 1.7, 0.06619256, 0.01637088, 0.75097164, 0.65680448, 60, 255, 1, 'Stolen offering at the central Legash encampment');

DELETE FROM `gameobject_queststarter` WHERE `quest` IN (85007);
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(10190, 85007);

DELETE FROM `creature_queststarter` WHERE `quest` IN (85008, 85013, 85014, 85015, 85016);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916192, 85008),
(916188, 85013),
(916177, 85014),
(916177, 85015),
(916177, 85016);

DELETE FROM `creature_questender` WHERE `quest` IN (85007, 85008, 85013, 85014, 85015, 85016);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916192, 85007),
(916188, 85008),
(916177, 85013),
(916177, 85014),
(916177, 85015),
(916188, 85016);

-- Follow the winding lower gallery under the upper ramp and emerge on safe outdoor terrain.
DELETE FROM `waypoints` WHERE `entry` IN (1844100);
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(1844100, 1, 5000.179, -6926.503, 95.219, 'Groundskeeper Dalenian'),
(1844100, 2, 5001, -6921, 95.148, 'Groundskeeper Dalenian'),
(1844100, 3, 4999.725, -6915.688, 94.944, 'Groundskeeper Dalenian'),
(1844100, 4, 4998.6, -6911, 94.72, 'Groundskeeper Dalenian'),
(1844100, 5, 4996.184, -6906.079, 94.293, 'Groundskeeper Dalenian'),
(1844100, 6, 4994.556, -6902.763, 93.468, 'Groundskeeper Dalenian'),
(1844100, 7, 4993.2, -6900, 92.541, 'Groundskeeper Dalenian'),
(1844100, 8, 4992.413, -6897.412, 91.254, 'Groundskeeper Dalenian'),
(1844100, 9, 4991.8, -6895.4, 90.501, 'Groundskeeper Dalenian'),
(1844100, 10, 4988, -6894, 90.105, 'Groundskeeper Dalenian'),
(1844100, 11, 4986.0, -6895.0, 90.101, 'Groundskeeper Dalenian'),
(1844100, 12, 4982, -6897, 88.756, 'Groundskeeper Dalenian'),
(1844100, 13, 4981, -6905, 86.5, 'Groundskeeper Dalenian'),
(1844100, 14, 4980, -6913, 82.93, 'Groundskeeper Dalenian'),
(1844100, 15, 4976.897, -6916.621, 81.55, 'Groundskeeper Dalenian'),
(1844100, 16, 4974, -6920, 80.569, 'Groundskeeper Dalenian'),
(1844100, 17, 4969.778, -6924.222, 79.128, 'Groundskeeper Dalenian'),
(1844100, 18, 4968, -6926, 78.981, 'Groundskeeper Dalenian'),
(1844100, 19, 4964.4, -6924.8, 78.227, 'Groundskeeper Dalenian'),
(1844100, 20, 4962, -6924, 78.141, 'Groundskeeper Dalenian'),
(1844100, 21, 4957, -6918, 78.228, 'Groundskeeper Dalenian'),
(1844100, 22, 4958.032, -6912.839, 78.252, 'Groundskeeper Dalenian'),
(1844100, 23, 4959, -6908, 78.29, 'Groundskeeper Dalenian'),
(1844100, 24, 4962.073, -6901.854, 78.145, 'Groundskeeper Dalenian'),
(1844100, 25, 4965, -6896, 78.192, 'Groundskeeper Dalenian'),
(1844100, 26, 4965, -6888, 78.1, 'Groundskeeper Dalenian'),
(1844100, 27, 4964.478, -6880.174, 78.25, 'Groundskeeper Dalenian'),
(1844100, 28, 4964, -6873, 78.223, 'Groundskeeper Dalenian'),
(1844100, 29, 4963.771, -6867.743, 78.11, 'Groundskeeper Dalenian'),
(1844100, 30, 4963.571, -6863.143, 78.148, 'Groundskeeper Dalenian'),
(1844100, 31, 4963.357, -6858.214, 78.171, 'Groundskeeper Dalenian'),
(1844100, 32, 4963.171, -6853.943, 78.192, 'Groundskeeper Dalenian'),
(1844100, 33, 4963, -6850, 78.585, 'Groundskeeper Dalenian'),
(1844100, 34, 4965.111, -6844.194, 79.565, 'Groundskeeper Dalenian'),
(1844100, 35, 4967, -6839, 80.525, 'Groundskeeper Dalenian'),
(1844100, 36, 4969.0, -6837.0, 81.421, 'Groundskeeper Dalenian'),
(1844100, 37, 4973, -6833, 82.549, 'Groundskeeper Dalenian'),
(1844100, 38, 4976.871, -6832.613, 83.441, 'Groundskeeper Dalenian'),
(1844100, 39, 4983, -6832, 83.186, 'Groundskeeper Dalenian'),
(1844100, 40, 4987.148, -6834.963, 83.372, 'Groundskeeper Dalenian'),
(1844100, 41, 4990, -6837, 83.895, 'Groundskeeper Dalenian'),
(1844100, 42, 4990.516, -6842.161, 84.561, 'Groundskeeper Dalenian'),
(1844100, 43, 4991, -6847, 85.433, 'Groundskeeper Dalenian'),
(1844100, 44, 4990.471, -6852.824, 86.14, 'Groundskeeper Dalenian'),
(1844100, 45, 4990, -6858, 86.93, 'Groundskeeper Dalenian'),
(1844100, 46, 4986, -6865, 88.165, 'Groundskeeper Dalenian'),
(1844100, 47, 4981, -6869, 89.237, 'Groundskeeper Dalenian'),
(1844100, 48, 4973, -6872, 91.489, 'Groundskeeper Dalenian'),
(1844100, 49, 4965.66, -6872.0, 93.662, 'Groundskeeper Dalenian'),
(1844100, 50, 4958, -6872, 95.178, 'Groundskeeper Dalenian'),
(1844100, 51, 4953.757, -6873.273, 95.902, 'Groundskeeper Dalenian'),
(1844100, 52, 4950.121, -6874.364, 97.032, 'Groundskeeper Dalenian'),
(1844100, 53, 4948, -6875, 97.116, 'Groundskeeper Dalenian'),
(1844100, 54, 4944.786, -6878.75, 97.107, 'Groundskeeper Dalenian'),
(1844100, 55, 4942, -6882, 97.216, 'Groundskeeper Dalenian'),
(1844100, 56, 4940.968, -6887.161, 97.069, 'Groundskeeper Dalenian'),
(1844100, 57, 4940, -6892, 96.914, 'Groundskeeper Dalenian'),
(1844100, 58, 4939.15, -6897.525, 96.892, 'Groundskeeper Dalenian'),
(1844100, 59, 4938, -6905, 97.783, 'Groundskeeper Dalenian'),
(1844100, 60, 4936.816, -6909.737, 98.154, 'Groundskeeper Dalenian'),
(1844100, 61, 4935.947, -6913.211, 97.959, 'Groundskeeper Dalenian'),
(1844100, 62, 4935, -6917, 97.201, 'Groundskeeper Dalenian'),
(1844100, 63, 4935.326, -6921.558, 97.06, 'Groundskeeper Dalenian'),
(1844100, 64, 4935.675, -6926.442, 97.621, 'Groundskeeper Dalenian'),
(1844100, 65, 4936, -6931, 98.144, 'Groundskeeper Dalenian'),
(1844100, 66, 4936.0, -6936.053, 99.113, 'Groundskeeper Dalenian'),
(1844100, 67, 4936.0, -6940.474, 100.081, 'Groundskeeper Dalenian'),
(1844100, 68, 4936, -6943, 100.94, 'Groundskeeper Dalenian'),
(1844100, 69, 4932.316, -6948.263, 102.44, 'Groundskeeper Dalenian'),
(1844100, 70, 4929, -6953, 103.581, 'Groundskeeper Dalenian'),
(1844100, 71, 4922.939, -6955.424, 104.106, 'Groundskeeper Dalenian'),
(1844100, 72, 4919, -6957, 104.936, 'Groundskeeper Dalenian'),
(1844100, 73, 4917.545, -6958.273, 105.353, 'Groundskeeper Dalenian'),
(1844100, 74, 4911, -6964, 105.805, 'Groundskeeper Dalenian'),
(1844100, 75, 4909.0, -6966.571, 106.008, 'Groundskeeper Dalenian'),
(1844100, 76, 4904, -6973, 104.057, 'Groundskeeper Dalenian'),
(1844100, 77, 4903.314, -6975.514, 103.471, 'Groundskeeper Dalenian'),
(1844100, 78, 4901, -6984, 103.486, 'Groundskeeper Dalenian'),
(1844100, 79, 4898.867, -6988.8, 103.193, 'Groundskeeper Dalenian'),
(1844100, 80, 4897.8, -6991.2, 103.032, 'Groundskeeper Dalenian'),
(1844100, 81, 4897, -6993, 103.301, 'Groundskeeper Dalenian'),
(1844100, 82, 4895.571, -6995.857, 104.196, 'Groundskeeper Dalenian'),
(1844100, 83, 4893, -7001, 104.201, 'Groundskeeper Dalenian'),
(1844100, 84, 4890.7, -7007, 103.75, 'Groundskeeper Dalenian'),
(1844100, 85, 4890.784, -7009.24, 103.322, 'Groundskeeper Dalenian'),
(1844100, 86, 4890.856, -7011.16, 103.326, 'Groundskeeper Dalenian'),
(1844100, 87, 4891, -7015, 102.802, 'Groundskeeper Dalenian');

-- Trapped in Darkness uses SmartAI escort 53. The walking aura protects an ongoing rescue.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (765353, 916192, 916200, 916201, 916202, 916377);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(765353, 0, 0, 0, 10, 0, 100, 0, 2, 9, 0, 0, 1, 0, 33, 765353, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Quest Credit Dummy - On seeing an investigating player at the mouth - Recognize the cave'),
(916201, 0, 0, 0, 9, 0, 100, 0, 0, 0, 4300, 7100, 0, 5, 11, 355436, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Servant of Xorthal - In melee - Sinister Strike'),
(916201, 0, 1, 0, 0, 0, 100, 0, 6100, 9100, 16400, 20400, 0, 0, 11, 355437, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Servant of Xorthal - In combat - Rend'),
(916202, 0, 0, 0, 0, 0, 100, 0, 1400, 3700, 5900, 8900, 0, 0, 11, 355440, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Tortured Spirit - In combat - Arcane Bolt'),
(916202, 0, 1, 0, 2, 0, 100, 1, 1, 40, 0, 0, 0, 0, 11, 355432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Tortured Spirit - At low health - Discordant Wail'),
(916200, 0, 0, 0, 0, 0, 100, 0, 1000, 1300, 3600, 4500, 0, 0, 11, 355430, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Torturer Xorthal - In combat - Shadow Bolt'),
(916200, 0, 1, 0, 0, 0, 100, 0, 4300, 6000, 20400, 26200, 0, 0, 11, 355434, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Torturer Xorthal - In combat - Curse of Weakness'),
(916200, 0, 2, 0, 2, 0, 100, 0, 1, 60, 14100, 19900, 0, 0, 11, 355435, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Torturer Xorthal - Below sixty percent health - Drain Life'),
(916200, 0, 3, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 12841000, 916192, 0, 0, 0, 0, 0, 'Torturer Xorthal - On death - Release the captive'),
(916200, 0, 4, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 2, 0, 0, 0, 0, 10, 12841000, 916192, 0, 0, 0, 0, 0, 'Torturer Xorthal - On respawn - Restore the shackle if Dalenian is still here'),
(916192, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 355471, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Reset the escort aura'),
(916192, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 75, 355445, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Wounded'),
(916192, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Remain passive in the circle'),
(916192, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Kneel'),
(916192, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Cannot help while shackled'),
(916192, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 75, 993749, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On respawn - Xorthal''s Shackle'),
(916192, 0, 6, 7, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 28, 993749, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On release - Remove Xorthal''s Shackle'),
(916192, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 993747, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On release - Play the broken shackle visual'),
(916192, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 82, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On release - Offer the rescue'),
(916192, 0, 9, 10, 38, 0, 100, 0, 1, 2, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - When Xorthal returns - Lock the captive'),
(916192, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 75, 993749, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - When Xorthal returns - Xorthal''s Shackle'),
(916192, 0, 11, 0, 1, 0, 100, 0, 2000, 2000, 5000, 5000, 0, 0, 45, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - If the captive respawns without Xorthal - Free him'),
(916192, 0, 12, 0, 1, 0, 100, 0, 2500, 2500, 5000, 5000, 0, 0, 45, 1, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - If Xorthal is present after a delayed grid load - Bind him'),
(916192, 0, 13, 14, 19, 0, 100, 0, 85008, 0, 0, 0, 0, 0, 75, 355471, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Protect from the freeing trigger'),
(916192, 0, 14, 15, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Rise'),
(916192, 0, 15, 16, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 250, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Join the rescue party'),
(916192, 0, 16, 17, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916377, 2, 420000, 0, 0, 0, 1, 0, 0, 0, -1.92, 0.36, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Summon a protector'),
(916192, 0, 17, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 53, 1, 1844100, 0, 85008, 5200, 1, 7, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - On accepting Trapped in Darkness - Walk the cave route with the player'),
(916192, 0, 18, 19, 58, 0, 100, 0, 0, 1844100, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - At safety - Close the cave quest menu'),
(916192, 0, 19, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 5, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Groundskeeper Dalenian - At safety - Bow in thanks'),
(916377, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 1, 135, 765353, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Summoned Treant - On summon - Guard Dalenian to the cave mouth'),
(916377, 0, 1, 0, 60, 0, 100, 0, 3300, 3300, 3000, 3000, 0, 0, 41, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Summoned Treant - If the groundskeeper dies or despawns - Depart');

DELETE FROM `conditions` WHERE `SourceId` = 0 AND ((`SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (765353, 916192, 916377)) OR (`SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceEntry` IN (916177, 916192)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(30, 0, 916177, 0, 0, 8, 0, 85008, 0, 0, 'Dalenian is back at his post after the rescue is reported'),
(30, 0, 916177, 0, 0, 47, 0, 85031, 1, 0, 'Dalenian leaves his post for the farewell and stays away'),
(30, 0, 916192, 0, 0, 8, 0, 85008, 0, 1, 'Only the returning Dalenian remains after the rescue is reported'),
(22, 1, 765353, 0, 0, 9, 0, 85007, 0, 0, 'The visitor is looking for Dalenian'),
(22, 7, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 7, 916192, 0, 0, 1, 1, 993749, 0, 0, 'Dalenian is still bound'),
(22, 10, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 10, 916192, 0, 0, 1, 1, 993749, 0, 1, 'Dalenian is not bound yet'),
(22, 12, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 12, 916192, 0, 0, 1, 1, 993749, 0, 0, 'Dalenian has the shackle'),
(22, 12, 916192, 0, 0, 29, 1, 916200, 85, 1, 'Xorthal is no longer alive in the cave'),
(22, 13, 916192, 0, 0, 1, 1, 355471, 0, 1, 'Dalenian is not already on the escort'),
(22, 13, 916192, 0, 0, 1, 1, 993749, 0, 1, 'Dalenian is unbound'),
(22, 13, 916192, 0, 0, 29, 1, 916200, 85, 0, 'Xorthal is alive in the cave'),
(22, 2, 916377, 0, 0, 29, 1, 916192, 35, 1, 'The treant has lost its summoner');

-- Remnants of Thel'dralor and the Temple of Arkkoran. Static caretakers are placed separately.
-- The quest migration owns objectives, prerequisite checks, source items, dialogue, rewards and map markers.
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((916188, 85011), (916188, 85012), (916188, 85017), (916183, 85018), (916183, 85019), (916183, 85020));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916188, 85011),
(916188, 85012),
(916188, 85017),
(916183, 85018),
(916183, 85019),
(916183, 85020);

DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((916188, 85011), (916188, 85012), (916183, 85017), (916183, 85018), (916183, 85019), (916188, 85020));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916188, 85011),
(916188, 85012),
(916183, 85017),
(916183, 85018),
(916183, 85019),
(916188, 85020);

-- The four spirits appear only when a player polishes the corresponding memorial.
-- Creature cache supplies their identities, families, types, health and mana. Use ordinary level 52 combat.
-- Each body has a single matching equipment set for summons. The permanent visual is the local Ghost Visual.
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`,
  `lootid`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HealthModifier`, `ManaModifier`, `DamageModifier`,
  `movementId`) VALUES
(97524, 'Forgotten Champion', 52, 52, 21, 0, 0, 2000, 2000, 1, 0, 2048, 204, 1, 0, 97524, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999),
(97525, 'Forgotten Noble', 52, 52, 21, 0, 0, 2000, 2000, 8, 0, 2048, 204, 6, 1, 97525, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999),
(97526, 'Forgotten Sentinel', 52, 52, 21, 0, 0, 2000, 2000, 1, 0, 2048, 204, 6, 1, 97526, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999),
(97527, 'Forgotten Ranger', 52, 52, 21, 0, 0, 2000, 2000, 1, 0, 2048, 204, 6, 1, 97527, 102, 665, 'SmartAI', 0, 1.44, 1.0, 1.0, 999)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
  `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
  `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`),
  `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HealthModifier` = VALUES(`HealthModifier`),
  `ManaModifier` = VALUES(`ManaModifier`), `DamageModifier` = VALUES(`DamageModifier`),
  `movementId` = VALUES(`movementId`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (97524, 97525, 97526, 97527) AND `Idx` = 0;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
  `VerifiedBuild`) VALUES
(97524, 0, 11256, 1, 1, 0),
(97525, 0, 15476, 1, 1, 0),
(97526, 0, 2306, 1, 1, 0),
(97527, 0, 15475, 1, 1, 0);

-- Displays 590092 and 113850 have no local rows. The Noble shares his missing display with
-- Kaleidormu. Use the trainer's high elf robes and a Highborne staff. The bow, cloak and high elf
-- body of the Ranger follow her statue. Preserve both available native displays unchanged.
DELETE FROM `creature_display_preset` WHERE (`entry`, `display_id`) IN ((97525, 15476), (97527, 15475));
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`,
  `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`,
  `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(97525, 15476, 10, 0, 8, 22, 3, 10, 22, 0, 0, 0, 135970, 53683, 50870, 140543, 0, 135967, 0, 136011, 0, 0),
(97527, 15475, 10, 1, 3, 22, 2, 9, 10, 0, 0, 0, 0, 0, 42415, 40246, 40760, 50054, 0, 41477, 37447, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (97524, 97525, 97526, 97527) AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(97524, 1, 7960, 0, 0, 0),
(97525, 1, 13061, 0, 0, 0),
(97526, 1, 5598, 0, 57454, 0),
(97527, 1, 0, 0, 14105, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (97524, 97525, 97526, 97527);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `auras`) VALUES
(97524, 0, 1, '22650'),
(97525, 0, 1, '22650'),
(97526, 0, 2, '22650'),
(97527, 0, 2, '22650');

-- Use ordinary Suffering Highborne loot without Frozen Ectoplasm or that enemy's named vellum.
-- The only quest item listed on all four spirits is the Sigil, offered solely for a quest that requires it.
DELETE FROM `creature_questitem` WHERE `CreatureEntry` IN (97524, 97525, 97526, 97527) AND `Idx` = 0;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(97524, 0, 355003, 0),
(97525, 0, 355003, 0),
(97526, 0, 355003, 0),
(97527, 0, 355003, 0);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (97524, 97525, 97526, 97527);
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `c`.`entry`, `l`.`Item`, `l`.`Reference`, `l`.`Chance`, 0, `l`.`LootMode`, `l`.`GroupId`, `l`.`MinCount`, `l`.`MaxCount`,
    CONCAT(`c`.`name`, ' - ', SUBSTRING_INDEX(`l`.`Comment`, ' - ', -1))
FROM `creature_template` AS `c` CROSS JOIN `creature_loot_template` AS `l`
WHERE `c`.`entry` BETWEEN 97524 AND 97527 AND `l`.`Entry` = 7523 AND `l`.`QuestRequired` = 0
    AND `l`.`Item` NOT IN (87861, 355003)
UNION ALL
SELECT `entry`, 355003, 0, 100, 1, 1, 0, 1, 1,
    CONCAT(`name`, ' - Sigil of Thel''dralor')
FROM `creature_template` WHERE `entry` BETWEEN 97524 AND 97527;

-- Only the Ranger's complete memorial text survived in pagetextcache. The other three are short
-- reconstructions based on their carvings, with no assumed names. Use the recorded page numbers and materials.
DELETE FROM `page_text` WHERE `ID` IN (10186, 10187, 10188, 10189);
INSERT INTO `page_text` (`ID`, `Text`, `NextPageID`, `VerifiedBuild`) VALUES
(10186, 'In memory of the Champion of Thel''dralor.$B$BYour sword is still drawn, old friend. We are safe now. Lay it down and rest.', 0, 0),
(10187, 'In memory of the Noble of Thel''dralor.$B$BWhat remains of our city lies at your feet. We shall care for it as you did, my friend.', 0, 0),
(10188, 'In memory of Relina Swiftfoot, Ranger of Thel''dralor.$B$BFleet of foot, sharp of eye, and clever beyond compare, she walked unseen where danger lurked.$B$BHer laughter carried as swiftly as her stride, a lightness in dark places, a guide in shadow.$B$BNo trap could bind her, no foe outwit her — she was the quiet step that turned the tide.$B$BMay her memory move like the wind, untethered and free.', 0, 0),
(10189, 'In memory of the Sentinel of Thel''dralor.$B$BLower your bow, sister. We will keep the watch tonight.', 0, 0);

-- Lock 3801 accepts the recorded cloth with Polish Shrine. Lock 5001 accepts the Barnacle Scraper,
-- which has no use spell in the cache. Give this one item the standard reusable key action. It checks the
-- cast item against the lock, reaches five yards and leaves the scraper in the bag for the hand-in.
UPDATE `item_template` SET `spellid_1` = 6658
WHERE `entry` = 850190 AND `spellid_1` = 0 AND `spelltrigger_1` = 0 AND `spellcharges_1` = 0;

-- Only the two barnacles use display 62717 here. Its DBC contains a placeholder 96-yard box,
-- which otherwise permits scraping across the room. Keep the loaded filename by passing an empty
-- ModelName. Use the M2's actual unscaled vertex bounds for GameObject::IsAtInteractDistance.
INSERT IGNORE INTO `gameobjectdisplayinfo_dbc`
(`ID`, `ModelName`, `GeoBoxMinX`, `GeoBoxMinY`, `GeoBoxMinZ`, `GeoBoxMaxX`, `GeoBoxMaxY`, `GeoBoxMaxZ`)
SELECT 62717, '', -0.08954428881, -0.07499358803, -0.008130323142, 0.06156802922, 0.08210810274, 0.06459286809
FROM `item_template`
WHERE `entry` = 850190 AND NOT EXISTS (
    SELECT 1 FROM `gameobject_template` WHERE `displayId` = 62717 AND `entry` NOT IN (255014, 1000030)
);

-- The temples, four statues, stone mounts, candles and the first silver plate are part of the map.
-- Set the readable plates on the carved faces. The invisible polishing targets sit at their upper edges.
-- Only the full-sized Hardened Barnacle counts for Ruins of Faith. The smaller shells beside it are scenery.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`,
  `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `AIName`, `VerifiedBuild`) VALUES
(10186, 9, 66377, 'Shrine of the Champion', '', 2.31543, 10186, 2, 3, 0, 0, 0, '', 12340),
(10187, 9, 66377, 'Shrine of the Noble', '', 1.25, 10187, 2, 3, 0, 0, 0, '', 12340),
(10188, 9, 66377, 'Shrine of the Ranger', '', 1.25, 10188, 2, 3, 0, 0, 0, '', 12340),
(10189, 9, 66377, 'Shrine of the Sentinel', '', 2.31543, 10189, 2, 3, 0, 0, 0, '', 12340),
(255014, 10, 62717, 'Hardened Barnacle', '', 5.0, 5001, 85019, 0, 5000, 0, 1, '', 12340),
(1000030, 10, 62717, 'Barnacle', 'Removing', 2.0, 57, 0, 0, 1, 0, 1, '', 12340),
(1000216, 10, 980926, 'Polish Shrine', 'Polishing', 2.0, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340),
(1000217, 10, 980926, 'Polish Shrine', 'Polishing', 2.0, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340),
(1000218, 10, 980926, 'Polish Statue', 'Polishing', 2.0, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340),
(1000219, 10, 980926, 'Polish Shrine', 'Polishing', 1.5, 3801, 85012, 0, 0, 0, 1, 'SmartGameObjectAI', 12340)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
  `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`),
  `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`),
  `Data5` = VALUES(`Data5`), `AIName` = VALUES(`AIName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 1000030;
INSERT INTO `gameobject_template_addon` (`entry`, `flags`) VALUES
(1000030, 16);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12842000 AND 12842066 AND `id` IN (10186, 10187, 10188, 10189, 255014, 1000030, 1000216, 1000217, 1000218, 1000219);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`,
  `state`, `Comment`) VALUES
(12842000, 10186, 1, 16, 1, 1, 4619.5255, -6861.4006, 139.6078, 0.19305042, 0.03480379, -0.35946956, 0.08986992, 0.92816686, 60, 255, 1, 'Shrine of the Champion - Memorial inscription'),
(12842001, 1000216, 1, 16, 1, 1, 4618.9227, -6861.5184, 140.5194, 0.19305042, 0.0, 0.0, 0.09637539, 0.99534506, 60, 255, 1, 'Shrine of the Champion - Polishing Cloth'),
(12842002, 10187, 1, 16, 1, 1, 4504.408, -6812.0808, 135.7649, 5.78779063, -0.14640057, -0.50558833, -0.21922624, 0.82151517, 60, 255, 1, 'Shrine of the Noble - Memorial inscription'),
(12842003, 1000217, 1, 16, 1, 1, 4503.9802, -6811.819, 136.1934, 5.78779063, 0.0, 0.0, -0.24517223, 0.96947954, 60, 255, 1, 'Shrine of the Noble - Polishing Cloth'),
(12842004, 10189, 1, 16, 1, 1, 4379.6132, -7078.8084, 151.6872, 3.15370949, -0.53027181, 0.00300865, -0.84782144, 0.00124556, 60, 255, 1, 'Shrine of the Sentinel - Memorial inscription'),
(12842005, 1000219, 1, 16, 1, 1, 4380.521, -7078.8133, 152.307, 3.15370949, -0.0, -0.0, -0.99998165, 0.00605838, 60, 255, 1, 'Shrine of the Sentinel - Polishing Cloth'),
(12842006, 10188, 1, 16, 1, 1, 4300.7093, -6837.492, 93.9622, 1.47949459, 0.36671777, -0.38333202, 0.57716497, 0.62085041, 60, 255, 1, 'Shrine of the Ranger - Memorial inscription'),
(12842007, 1000218, 1, 16, 1, 1, 4300.682, -6837.9969, 94.3858, 1.47949459, 0.0, 0.0, 0.67410128, 0.73863893, 60, 255, 1, 'Shrine of the Ranger - Polishing Cloth'),
(12842008, 255014, 1, 16, 1, 1, 3902.7529, -7199.9436, 27.2926, 4.4585722, -0.08026309, -0.64930969, -0.35559528, 0.66746293, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842009, 255014, 1, 16, 1, 1, 3900.1042, -7203.7815, 27.5626, 1.59559572, -0.63984348, 0.13654873, 0.6959152, 0.2960689, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842010, 255014, 1, 16, 1, 1, 3895.7556, -7209.9519, 27.6749, 0.18361766, -0.26421579, -0.54224191, -0.13820514, 0.78553362, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842011, 255014, 1, 16, 1, 1, 3886.5704, -7216.493, 27.2048, 3.85140157, 0.03827709, -0.60418902, -0.69187777, 0.39344077, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842012, 255014, 1, 16, 1, 1, 3882.7005, -7219.1495, 27.5648, 3.55024249, 0.3308318, -0.50701124, -0.7959189, 0.00173643, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842013, 255014, 1, 16, 1, 1, 3870.517, -7224.0961, 27.5642, 5.12099066, -0.40722203, -0.46639644, -0.4848076, 0.6177428, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842014, 255014, 1, 16, 1, 1, 3855.5177, -7226.58, 27.2037, 1.1191651, -0.40975331, 0.47755928, 0.47452814, 0.61551799, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842015, 255014, 1, 16, 1, 1, 3851.7374, -7225.84, 27.4137, 2.82650551, -0.08899002, 0.62292971, 0.73093055, 0.26415882, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842016, 255014, 1, 16, 1, 1, 3834.1673, -7221.5279, 27.414, 2.55167713, 0.19422179, 0.59352287, 0.75032233, 0.21685228, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842017, 255014, 1, 16, 1, 1, 3827.0257, -7216.7081, 27.564, 5.11700053, -0.59263498, -0.19691441, -0.62062701, 0.47416307, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842018, 255014, 1, 16, 1, 1, 3820.6833, -7212.4375, 27.4097, 2.58973624, -0.12474297, 0.70176772, 0.51363313, 0.4776424, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842019, 255014, 1, 16, 1, 1, 3812.3691, -7202.023, 27.5631, 1.36959231, -0.12942182, 0.62909983, 0.28246915, 0.71252689, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842020, 255014, 1, 16, 1, 1, 3810.8826, -7199.5961, 27.0732, 4.09825167, -0.62076637, -0.16192602, -0.72694054, 0.24492148, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842021, 255014, 1, 16, 1, 1, 3805.7551, -7189.4232, 27.6763, 2.30398119, 0.53423029, 0.19841323, 0.81015666, 0.13739129, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842022, 255014, 1, 16, 1, 1, 3803.8478, -7179.1564, 27.5663, 1.70920605, 0.33194723, 0.46323193, 0.59482077, 0.56693515, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842023, 255014, 1, 16, 1, 1, 3803.6336, -7167.866, 27.5721, 0.59595703, 0.16148561, 0.37120645, 0.18213881, 0.8960768, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842024, 255014, 1, 16, 1, 1, 3804.1244, -7165.0818, 27.6821, 2.85398918, 0.40355427, -0.03183428, 0.90655717, 0.1195183, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842025, 255014, 1, 16, 1, 1, 3816.0109, -7138.0811, 27.3005, 1.36560966, 0.44869816, 0.08324571, 0.63476211, 0.62355207, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842026, 255014, 1, 16, 1, 1, 3820.0326, -7132.8999, 27.081, 0.66901065, 0.42982212, 0.0969348, 0.31744317, 0.83969424, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842027, 255014, 1, 16, 1, 1, 3831.5265, -7124.8861, 27.5706, 5.35214449, 0.22293983, 0.39605856, -0.40957772, 0.79100034, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842028, 255014, 1, 16, 1, 1, 3843.618, -7120.0691, 27.6819, 3.94761718, 0.12760741, 0.38983909, -0.7986149, 0.44040444, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842029, 255014, 1, 16, 1, 1, 3850.0758, -7119.2673, 27.2119, 4.2873975, 0.18702062, 0.36507733, -0.7198882, 0.55991323, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842030, 255014, 1, 16, 1, 1, 3854.6362, -7118.2119, 27.4219, 0.56697436, 0.40380472, -0.07211043, 0.32497274, 0.85213529, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842031, 255014, 1, 16, 1, 1, 3873.9785, -7120.7126, 27.2952, 5.83885396, 0.5776235, 0.14530231, -0.35061758, 0.72270716, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842032, 255014, 1, 16, 1, 1, 3884.829, -7126.0309, 27.2952, 5.82632288, 0.5151913, -0.29888808, -0.05771358, 0.80119472, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842033, 255014, 1, 16, 1, 1, 3894.8205, -7132.9153, 27.0752, 6.10071928, 0.41767455, -0.42696379, 0.15811369, 0.78628872, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842034, 255014, 1, 16, 1, 1, 3897.7821, -7136.5489, 27.2052, 1.86232727, -0.05523461, -0.59364094, 0.50179311, 0.62669231, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842035, 255014, 1, 16, 1, 1, 3907.6198, -7152.3582, 27.2049, 2.11140447, -0.5547779, -0.23864255, 0.77746374, 0.17556011, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842036, 255014, 1, 16, 1, 1, 3909.4776, -7161.5098, 27.6756, 1.36429291, -0.13304871, -0.57061497, 0.32799061, 0.74102548, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842037, 255014, 1, 16, 1, 1, 3911.3989, -7171.6294, 27.6756, 4.98378893, 0.39866135, -0.42938621, -0.43092795, 0.68629273, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842038, 255014, 1, 16, 1, 1, 3910.7519, -7175.3528, 27.2958, 4.37954355, 0.46939787, -0.34620278, -0.72637603, 0.36357551, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842039, 255014, 1, 16, 1, 1, 3909.2392, -7183.5871, 27.2928, 1.25648325, -0.33443917, -0.5577567, 0.26046696, 0.71359293, 90, 255, 1, 'Temple of Arkkoran - Hardened Barnacle on the inner wall'),
(12842040, 1000030, 1, 16, 1, 1, 3902.0796, -7200.8568, 27.0239, 4.04104783, 0.40803637, -0.51142111, -0.72579724, 0.21253972, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842041, 1000030, 1, 16, 1, 1, 3895.0494, -7210.762, 27.2881, 3.97697957, 0.37021348, -0.4762124, -0.7660016, 0.22227298, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842042, 1000030, 1, 16, 1, 1, 3896.0501, -7209.4037, 27.3322, 4.20724945, 0.15474056, -0.58300226, -0.61828364, 0.50387406, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842043, 1000030, 1, 16, 1, 1, 3881.7114, -7219.8412, 27.6466, 6.03015545, -0.34889755, -0.49475305, -0.29246431, 0.74023952, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842044, 1000030, 1, 16, 1, 1, 3854.8381, -7226.4427, 27.1596, 1.86789563, -0.3687301, 0.50990074, 0.52394723, 0.57403715, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842045, 1000030, 1, 16, 1, 1, 3856.1069, -7226.806, 27.6181, 5.75668079, -0.57864192, -0.24725327, -0.44441309, 0.63760204, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842046, 1000030, 1, 16, 1, 1, 3850.7316, -7225.5467, 26.9632, 6.1935573, -0.58972518, 0.21951051, 0.11724804, 0.76830479, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842047, 1000030, 1, 16, 1, 1, 3826.5465, -7216.3904, 27.5358, 3.09794667, -0.49431244, -0.38163688, -0.74242413, 0.24251786, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842048, 1000030, 1, 16, 1, 1, 3827.4889, -7217.0644, 27.655, 2.66117001, 0.32344772, 0.53420321, 0.77992701, 0.04150128, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842049, 1000030, 1, 16, 1, 1, 3811.718, -7201.0221, 27.4646, 2.32280512, 0.49734162, 0.40640856, 0.76226972, 0.08017651, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842050, 1000030, 1, 16, 1, 1, 3805.5775, -7188.8848, 27.8371, 2.24472642, 0.52784395, 0.21482687, 0.8055242, 0.16236053, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842051, 1000030, 1, 16, 1, 1, 3805.8915, -7190.0141, 27.5756, 2.49159366, 0.54779295, 0.1571391, 0.81826887, 0.07527446, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842052, 1000030, 1, 16, 1, 1, 3803.6547, -7178.4954, 27.7068, 4.7464521, -0.50452631, 0.26500185, -0.64343749, 0.51109237, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842053, 1000030, 1, 16, 1, 1, 3804.4426, -7164.5789, 27.4353, 5.83883623, 0.0102267, 0.40467874, -0.16778538, 0.8988763, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842054, 1000030, 1, 16, 1, 1, 3804.1007, -7165.6398, 27.5603, 4.72570553, -0.20034735, 0.35175334, -0.60811248, 0.6828834, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842055, 1000030, 1, 16, 1, 1, 3820.446, -7132.4472, 27.254, 5.06808561, 0.18103917, 0.40170665, -0.47998063, 0.75860081, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842056, 1000030, 1, 16, 1, 1, 3844.7885, -7119.7819, 27.7344, 2.64702395, 0.20975304, -0.35250791, 0.856977, 0.31198119, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842057, 1000030, 1, 16, 1, 1, 3842.8466, -7120.0978, 27.7928, 1.97741346, 0.29593689, -0.28404141, 0.74316502, 0.52862803, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842058, 1000030, 1, 16, 1, 1, 3851.0182, -7118.6657, 27.6606, 0.43569044, 0.40858657, -0.03626542, 0.24865873, 0.87744554, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842059, 1000030, 1, 16, 1, 1, 3874.714, -7120.9118, 27.1016, 0.19281419, 0.4963189, -0.32928592, 0.29833809, 0.74581011, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842060, 1000030, 1, 16, 1, 1, 3873.2777, -7120.5051, 27.449, 4.42795007, 0.45773642, 0.38110241, -0.6289951, 0.49960333, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842061, 1000030, 1, 16, 1, 1, 3895.3877, -7133.294, 27.0509, 2.50692005, -0.1391979, -0.58083909, 0.74983912, 0.28458952, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842062, 1000030, 1, 16, 1, 1, 3907.7215, -7153.0955, 27.0322, 5.17359381, 0.27475495, -0.53780899, -0.22651463, 0.76417428, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842063, 1000030, 1, 16, 1, 1, 3907.5247, -7151.5936, 27.3223, 1.61795642, -0.26687012, -0.54176483, 0.47717046, 0.63841958, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842064, 1000030, 1, 16, 1, 1, 3909.6506, -7162.2632, 27.7232, 5.36083051, 0.21479768, -0.54512875, -0.15123615, 0.79613079, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842065, 1000030, 1, 16, 1, 1, 3910.6023, -7175.98, 27.1353, 4.75762269, 0.22614759, -0.53763183, -0.43804704, 0.68404976, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster'),
(12842066, 1000030, 1, 16, 1, 1, 3910.9024, -7174.6947, 27.3619, 4.30488757, 0.49770308, -0.30410913, -0.75521886, 0.2990882, 90, 255, 1, 'Temple of Arkkoran - Small shell beside a hardened cluster');

-- The watcher must be targeted with /pray. Use a hidden, personal kill credit for each prayer.
-- Group credit would complete the ritual for companions who never prayed. Spell effect 90 is personal.
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 1844200 AND 1844202;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`,
  `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844200, 384, 1, 1, -1, 90, 1, 916180, 1, 'Well-Watcher Karania - Personal credit', 16712190),
(1844201, 384, 1, 1, -1, 90, 1, 916179, 1, 'Well-Watcher Delvanna - Personal credit', 16712190),
(1844202, 384, 1, 1, -1, 90, 1, 916178, 1, 'Well-Watcher Nerielle - Personal credit', 16712190);

-- Each completed cloth cast can raise a single spirit if its objective is still open.
-- Allow ordinary combat credit and loot. The spirit expires after 40 seconds out of combat.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (97524, 97525, 97526, 97527, 916178, 916179, 916180);
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (1000216, 1000217, 1000218, 1000219);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
  `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
  `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(916180, 0, 0, 0, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844200, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Karania - Receive /pray - Credit only this visitor'),
(916179, 0, 0, 0, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844201, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Delvanna - Receive /pray - Credit only this visitor'),
(916178, 0, 0, 0, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844202, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Nerielle - Receive /pray - Credit only this visitor'),
(1000216, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97524, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4622.45, -6862.09, 139.104, 0.18884463, 'Polish Shrine - Polished - Awaken the Forgotten Champion'),
(1000217, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97525, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4506.09, -6812.66, 135.674, -0.61051617, 'Polish Shrine - Polished - Awaken the Forgotten Noble'),
(1000219, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97526, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4377.98, -7079.14, 151.312, 3.01854694, 'Polish Shrine - Polished - Awaken the Forgotten Sentinel'),
(1000218, 1, 0, 0, 8, 0, 100, 0, 355407, 0, 1500, 1500, 0, 0, 12, 97527, 4, 40000, 1, 0, 0, 8, 0, 0, 0, 0, 4300.45, -6836.15, 93.822, 1.6236798, 'Polish Statue - Polished - Awaken the Forgotten Ranger'),
(97524, 0, 0, 0, 0, 0, 100, 0, 1600, 2600, 4100, 6400, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Strike'),
(97524, 0, 1, 0, 0, 0, 100, 0, 4800, 6300, 9100, 12500, 0, 0, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Cleave'),
(97525, 0, 0, 0, 0, 0, 100, 0, 450, 1250, 3300, 4700, 0, 0, 11, 20829, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Arcane Bolt'),
(97525, 0, 1, 0, 0, 0, 100, 0, 4200, 6600, 9900, 14400, 0, 0, 11, 13339, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Fire Blast'),
(97526, 0, 0, 0, 0, 0, 100, 0, 1400, 2400, 4800, 7200, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - In combat - Strike'),
(97526, 0, 1, 0, 9, 0, 100, 0, 0, 0, 2600, 3300, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - At range - Shoot'),
(97526, 0, 2, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 2306, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - On spawn - Wear the recorded appearance'),
(97527, 0, 0, 0, 9, 0, 100, 0, 0, 0, 2600, 3400, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Shoot'),
(97527, 0, 1, 0, 9, 0, 100, 0, 2500, 4500, 10200, 14400, 6, 28, 11, 12551, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Frost Shot'),
(97527, 0, 2, 0, 9, 0, 100, 0, 1500, 2600, 6100, 8400, 0, 5, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - Close combat - Strike');

-- All four inscriptions remain readable. A player only sees a polishing target with its cloth
-- and an outstanding objective. Hardened clusters require the scraper and an active assignment.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceGroup` = 1 AND `SourceEntry` IN (916178, 916179, 916180);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 1 AND `SourceGroup` = 1 AND `SourceEntry` IN (1000216, 1000217, 1000218, 1000219);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND `SourceId` = 0 AND `SourceGroup` = 1 AND `SourceEntry` IN (255014, 1000216, 1000217, 1000218, 1000219);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `Comment`) VALUES
(22, 1, 916180, 0, 0, 47, 0, 85011, 8, 0, 0, 'Well-Watcher Karania - During Words for the Goddess'),
(22, 1, 916180, 0, 0, 48, 0, 85011, 0, 0, 0, 'Well-Watcher Karania - First prayer at this well'),
(22, 1, 916180, 0, 0, 35, 0, 1, 6, 4, 0, 'Well-Watcher Karania - Pray at the moonwell'),
(22, 1, 916179, 0, 0, 47, 0, 85011, 8, 0, 0, 'Well-Watcher Delvanna - During Words for the Goddess'),
(22, 1, 916179, 0, 0, 48, 0, 85011, 1, 0, 0, 'Well-Watcher Delvanna - First prayer at this well'),
(22, 1, 916179, 0, 0, 35, 0, 1, 6, 4, 0, 'Well-Watcher Delvanna - Pray at the moonwell'),
(22, 1, 916178, 0, 0, 47, 0, 85011, 8, 0, 0, 'Well-Watcher Nerielle - During Words for the Goddess'),
(22, 1, 916178, 0, 0, 48, 0, 85011, 2, 0, 0, 'Well-Watcher Nerielle - First prayer at this well'),
(22, 1, 916178, 0, 0, 35, 0, 1, 6, 4, 0, 'Well-Watcher Nerielle - Pray at the moonwell'),
(30, 1, 1000216, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Shrine - While on the quest'),
(30, 1, 1000216, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Shrine - With the tool in your bag'),
(30, 1, 1000216, 0, 0, 48, 0, 85012, 0, 0, 0, 'Polish Shrine - Before this spirit has fallen'),
(22, 1, 1000216, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Champion - Honoring the Departed is active'),
(22, 1, 1000216, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Champion - Use the Polishing Cloth'),
(22, 1, 1000216, 1, 0, 48, 0, 85012, 0, 0, 0, 'Shrine of the Champion - Still needs this statue'),
(22, 1, 1000216, 1, 0, 29, 0, 97524, 90, 0, 1, 'Shrine of the Champion - Only one living defender of this memorial'),
(30, 1, 1000217, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Shrine - While on the quest'),
(30, 1, 1000217, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Shrine - With the tool in your bag'),
(30, 1, 1000217, 0, 0, 48, 0, 85012, 1, 0, 0, 'Polish Shrine - Before this spirit has fallen'),
(22, 1, 1000217, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Noble - Honoring the Departed is active'),
(22, 1, 1000217, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Noble - Use the Polishing Cloth'),
(22, 1, 1000217, 1, 0, 48, 0, 85012, 1, 0, 0, 'Shrine of the Noble - Still needs this statue'),
(22, 1, 1000217, 1, 0, 29, 0, 97525, 90, 0, 1, 'Shrine of the Noble - Only one living defender of this memorial'),
(30, 1, 1000219, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Shrine - While on the quest'),
(30, 1, 1000219, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Shrine - With the tool in your bag'),
(30, 1, 1000219, 0, 0, 48, 0, 85012, 3, 0, 0, 'Polish Shrine - Before this spirit has fallen'),
(22, 1, 1000219, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Sentinel - Honoring the Departed is active'),
(22, 1, 1000219, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Sentinel - Use the Polishing Cloth'),
(22, 1, 1000219, 1, 0, 48, 0, 85012, 3, 0, 0, 'Shrine of the Sentinel - Still needs this statue'),
(22, 1, 1000219, 1, 0, 29, 0, 97526, 90, 0, 1, 'Shrine of the Sentinel - Only one living defender of this memorial'),
(30, 1, 1000218, 0, 0, 47, 0, 85012, 8, 0, 0, 'Polish Statue - While on the quest'),
(30, 1, 1000218, 0, 0, 2, 0, 916010, 1, 0, 0, 'Polish Statue - With the tool in your bag'),
(30, 1, 1000218, 0, 0, 48, 0, 85012, 2, 0, 0, 'Polish Statue - Before this spirit has fallen'),
(22, 1, 1000218, 1, 0, 47, 0, 85012, 8, 0, 0, 'Shrine of the Ranger - Honoring the Departed is active'),
(22, 1, 1000218, 1, 0, 2, 0, 916010, 1, 0, 0, 'Shrine of the Ranger - Use the Polishing Cloth'),
(22, 1, 1000218, 1, 0, 48, 0, 85012, 2, 0, 0, 'Shrine of the Ranger - Still needs this statue'),
(22, 1, 1000218, 1, 0, 29, 0, 97527, 90, 0, 1, 'Shrine of the Ranger - Only one living defender of this memorial'),
(30, 1, 255014, 0, 0, 47, 0, 85019, 8, 0, 0, 'Hardened Barnacle - While on the quest'),
(30, 1, 255014, 0, 0, 2, 0, 850190, 1, 0, 0, 'Hardened Barnacle - With the tool in your bag');

-- Thel'dralor. Player-cache introductions and four concurrent errands.
-- Only the courier has a time limit. Match the original elixir's three-minute life.
-- A single-player credit spell prevents another player's hand-in from advancing your duties.
DELETE FROM `creature_queststarter` WHERE `quest` IN (85001, 85003, 85004, 85005, 85006);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916187, 85001),
(916188, 85003),
(916182, 85004),
(916183, 85005),
(916190, 85006);

DELETE FROM `creature_questender` WHERE `quest` IN (85001, 85003, 85004, 85005, 85006);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916188, 85001),
(916188, 85003),
(916181, 85004),
(916183, 85005),
(916190, 85006);

DELETE FROM `spell_dbc` WHERE `ID` IN (1844300, 1844301, 1844302, 1844303, 1844304);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844300, 384, 1, 1, -1, 90, 1, 916188, 1, 'Find High Priestess Aerithel', 16712190),
(1844301, 384, 1, 1, -1, 90, 1, 916190, 1, 'Assist Acolyte Thiandris', 16712190),
(1844302, 384, 1, 1, -1, 90, 1, 916192, 1, 'Assist Groundskeeper Dalenian', 16712190),
(1844303, 384, 1, 1, -1, 90, 1, 916183, 1, 'Assist Groundskeeper Theladrin', 16712190),
(1844304, 384, 1, 1, -1, 90, 1, 916182, 1, 'Assist Priestess Ir''lynn', 16712190);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (916181, 916183, 916188, 916190);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(916181, 0, 0, 0, 20, 0, 100, 0, 85004, 0, 0, 0, 0, 0, 134, 1844304, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85004'),
(916181, 0, 10, 0, 62, 0, 100, 0, 184404, 1, 0, 0, 0, 0, 134, 1844305, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Tell the visitor what to ask of Ir\'lynn'),
(916181, 0, 11, 12, 62, 0, 100, 0, 184404, 2, 0, 0, 0, 0, 134, 1844306, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(916181, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844312, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(916181, 0, 13, 14, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.258, 'Filaria - Borrow the focus and reveal the spirit'),
(916181, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916176, 3, 44000, 0, 0, 3, 1, 0, 0, 0, 0, 1.07, 3.31, 0, 1.84, 'Filaria - Borrow the focus and reveal the spirit'),
(916183, 0, 0, 0, 20, 0, 100, 0, 85005, 0, 0, 0, 0, 0, 134, 1844303, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85005'),
(916183, 0, 10, 11, 62, 0, 100, 0, 184406, 1, 0, 0, 0, 0, 5, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - Name the light in the ruins'),
(916183, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844303, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - Name the light in the ruins'),
(916188, 0, 0, 0, 10, 0, 100, 0, 1, 7, 0, 0, 1, 0, 134, 1844300, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(916188, 0, 1, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844300, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(916188, 0, 2, 0, 20, 0, 100, 0, 85008, 0, 0, 0, 0, 0, 134, 1844302, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85008'),
(916188, 0, 3, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844301, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85006 when retaking the parent'),
(916188, 0, 4, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844302, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85008 when retaking the parent'),
(916188, 0, 5, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844303, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85005 when retaking the parent'),
(916188, 0, 6, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844304, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85004 when retaking the parent'),
(916188, 0, 10, 0, 62, 0, 100, 0, 184411, 2, 0, 0, 0, 0, 11, 914752, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Light of Thel\'dralor on request'),
(916188, 0, 11, 0, 62, 0, 100, 0, 184514, 1, 0, 0, 0, 0, 134, 1844308, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Agree to leave at the sixth reply'),
(916190, 0, 0, 0, 20, 0, 100, 0, 85006, 0, 0, 0, 0, 0, 134, 1844301, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85006');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceGroup` <= 10 AND `SourceEntry` IN (916181, 916183, 916188, 916190);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 916188, 0, 0, 9, 0, 85001, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(22, 2, 916188, 0, 0, 9, 0, 85001, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(22, 1, 916190, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85006'),
(22, 4, 916188, 0, 0, 8, 0, 85006, 0, 0, 0, 'Duties of the Devout - Restore credit for 85006 when retaking the parent'),
(22, 3, 916188, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85008'),
(22, 5, 916188, 0, 0, 8, 0, 85008, 0, 0, 0, 'Duties of the Devout - Restore credit for 85008 when retaking the parent'),
(22, 1, 916183, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85005'),
(22, 6, 916188, 0, 0, 8, 0, 85005, 0, 0, 0, 'Duties of the Devout - Restore credit for 85005 when retaking the parent'),
(22, 1, 916181, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85004'),
(22, 7, 916188, 0, 0, 8, 0, 85004, 0, 0, 0, 'Duties of the Devout - Restore credit for 85004 when retaking the parent');

-- Six additional residents around the two sparse hunting grounds. Keep native templates and abilities.
DELETE FROM `creature` WHERE `guid` IN (12843000, 12843001, 12843002, 12843003, 12843004, 12843005);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(12843000, 8764, 1, 16, 4591.74, -7429.7, 90.005, 5.18, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843001, 8764, 1, 16, 4547.0, -7446.53, 84.602, 2.97, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843002, 8764, 1, 16, 4558.24, -7382.73, 92.547, 3.93, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843003, 8764, 1, 16, 4511.96, -7470.45, 75.416, 1.23, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843004, 8761, 1, 16, 4250.95, -7005.79, 102.38, 2.96, 180, 4, 1, 'Supplying the Faithful - Mosshoof Courser'),
(12843005, 8761, 1, 16, 4200.09, -7000.14, 92.761, 0.75, 180, 4, 1, 'Supplying the Faithful - Mosshoof Courser');

DELETE FROM `creature_questitem` WHERE (`CreatureEntry` = 8761 AND `Idx` = 3) OR (`CreatureEntry` = 8764 AND `Idx` = 1) OR (`CreatureEntry` = 6378 AND `Idx` = 1) OR (`CreatureEntry` = 6379 AND `Idx` = 1) OR (`CreatureEntry` = 6380 AND `Idx` = 1);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(8761, 3, 916003),
(8764, 1, 916005),
(6378, 1, 916006),
(6379, 1, 916006),
(6380, 1, 916006);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (6378, 6379, 6380, 8761, 8764) AND `Item` IN (916003, 916005, 916006);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(8761, 916003, 100, 1, 1, 1, 1, 'Mosshoof Courser - Mosshoof Venison'),
(8764, 916005, 100, 1, 1, 1, 1, 'Mistwing Ravager - Mistwing Hide'),
(6378, 916006, 100, 1, 1, 1, 1, 'Thunderhead Skystormer - Thunderhead Feather'),
(6379, 916006, 100, 1, 1, 1, 1, 'Thunderhead Patriarch - Thunderhead Feather'),
(6380, 916006, 100, 1, 1, 1, 1, 'Thunderhead Consort - Thunderhead Feather');

-- Ancient Relic. The captured chest uses the standard quick-open lock and grants one relic.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data8`, `VerifiedBuild`) VALUES
(1000024, 3, 403, 'Ancient Relic', 'Looting', 1, 57, 1000024, 1, 85005, 12340)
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
  `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` IN (1000024);
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`) VALUES
(1000024, 0, 916002);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (1000024);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1000024, 916002, 100, 1, 1, 1, 1, 'Ancient Relic - Thel''dralor Relic');

-- Seat the tablet backs on the actual ruin slabs and hillsides. Keep the carved faces up.
DELETE FROM `gameobject` WHERE `guid` IN (12843000, 12843001, 12843002, 12843003, 12843004, 12843005, 12843006, 12843007, 12843008, 12843009, 12843010, 12843011, 12843012, 12843013, 12843014, 12843015);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12843000, 1000024, 1, 4457.8992, -6990.0273, 115.2011, 2.63583, 0.68422599, -0.18776261, 0.68483057, 0.16609363, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843001, 1000024, 1, 4461.0806, -6960.5637, 110.1295, 3.36725, -0.70261091, -0.079611, -0.70261091, 0.079611, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843002, 1000024, 1, 4478.6644, -6952.4519, 110.1295, 3.83386, -0.66516888, -0.23989656, -0.66516888, 0.23989656, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843003, 1000024, 1, 4444.9088, -6948.8471, 111.144, 3.06408, 0.66995714, -0.01991121, 0.74128491, 0.03546353, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843004, 1000024, 1, 4488.4567, -6970.0838, 111.4443, 0.59824, 0.19068796, -0.70058441, 0.22444088, 0.64995837, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843005, 1000024, 1, 4474.4999, -6962.4865, 110.1295, 1.92793, 0.5808602, -0.40323867, 0.5808602, 0.40323867, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843006, 1000024, 1, 4508.3009, -6988.9113, 108.9707, 1.2426, 0.41890049, -0.53981656, 0.40176323, 0.6096776, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843007, 1000024, 1, 4385.8235, -7170.6656, 116.8049, 2.59809, 0.70001175, -0.20804621, 0.66113052, 0.17206617, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843008, 1000024, 1, 4349.7639, -7151.1795, 122.3651, 3.18453, -0.71206118, 0.02299555, -0.69975667, 0.05273221, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843009, 1000024, 1, 4360.6569, -7113.851, 131.7072, 2.543, 0.70071816, -0.1854164, 0.64950621, 0.22968781, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843010, 1000024, 1, 4359.2225, -7167.7255, 118.4577, 3.64038, -0.64160842, -0.14184681, -0.72419319, 0.20919452, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843011, 1000024, 1, 4345.9056, -7106.6357, 127.0618, 4.16828, -0.61033789, -0.29493818, -0.61634531, 0.40077125, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843012, 1000024, 1, 4350.7378, -7034.224, 131.1718, 2.29039, 0.64844658, -0.31911909, 0.63822235, 0.26524004, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843013, 1000024, 1, 4550.7228, -7035.4697, 107.1161, 2.78099, 0.7310927, -0.17410386, 0.65439265, 0.083436, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843014, 1000024, 1, 4567.1701, -7061.7386, 104.2563, 4.89254, -0.42812066, -0.5224704, -0.47738572, 0.56199666, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843015, 1000024, 1, 4575.4324, -7073.0698, 103.9347, 3.87756, -0.68732503, -0.25464239, -0.63143168, 0.25305256, 60, 255, 1, 'Lost Knowledge - scattered keepsake');

-- The last days of the Fading Light, from Restless Still through In Solemn Remembrance.
-- Dialogue options connect the recovered NPC replies. See evidence/azshara.md for reconstructed parts.
-- During the departure, object visibility applies to fixed spawns only. The personal cast lasts 22.8 s.
DELETE FROM `creature_queststarter` WHERE `quest` IN (85021, 85023, 85024, 85025, 85026, 85028, 85029, 85031);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916188, 85021),
(916182, 85023),
(916182, 85024),
(916183, 85029),
(916183, 85025),
(916188, 85031),
(916196, 85026),
(916199, 85028);

DELETE FROM `creature_questender` WHERE `quest` IN (85021, 85023, 85024, 85025, 85026, 85029, 85031);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916182, 85021),
(916182, 85023),
(916188, 85024),
(916188, 85029),
(916188, 85025),
(916196, 85031),
(916196, 85026);

DELETE FROM `gameobject_questender` WHERE `quest` IN (85028);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(86540, 85028);

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `unit_flags2`, `rank`, `type`, `family`, `type_flags`, `HealthModifier`, `ManaModifier`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `flags_extra`, `AIName`, `lootid`, `mingold`, `maxgold`, `speed_run`) VALUES
(916288, 'High Priestess Aerithel Sorrowsong', 'Caretaker of the Fading Light', 184517, 55, 55, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 5.0, 6.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916283, 'Groundskeeper Theladrin', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916282, 'Priestess Ir''lynn', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916281, 'Priestess Filaria', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916277, 'Groundskeeper Dalenian', 'Caretaker of the Fading Light', 0, 50, 50, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916287, 'Acolyte Leniara', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916280, 'Acolyte Thiandris', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916291, 'Acolyte Andriel', 'Caretaker of the Fading Light', 0, 45, 45, 35, 0, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916196, 'High Priestess Ir''lynn', 'Caretaker of the Fading Light', 184518, 50, 50, 35, 3, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(916199, 'Groundskeeper Theladrin', 'Caretaker of the Fading Light', 184519, 45, 45, 35, 3, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(916197, 'Groundskeeper Theladrin', 'Caretaker of the Fading Light', 184521, 45, 45, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(916198, 'Priestess Filaria', 'Caretaker of the Fading Light', 184520, 50, 50, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, '', 0, 0, 0, 1.14286),
(97530, 'Aerithel Sorrowsong', NULL, 0, 54, 54, 21, 0, 8, 0, 2048, 1, 6, 204, 1, 8.0, 6.0, 1.25, 2000, 2000, 0, 'SmartAI', 97530, 85, 402, 1.14286),
(629238, 'Ghost of Aerithel', NULL, 0, 1, 1, 35, 0, 1, 33554944, 2048, 0, 6, 224, 1, 0.9, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 0.6),
(87471, 'Arcanist Drienna', 'Thel''dralor Spirit', 184503, 53, 53, 35, 1, 8, 768, 2048, 1, 6, 0, 0, 0.93, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286),
(916176, 'Shimmering Spirit', NULL, 184505, 46, 46, 35, 1, 1, 768, 2048, 0, 7, 0, 0, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0, 1.14286)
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
  `rank` = VALUES(`rank`),
  `type` = VALUES(`type`),
  `family` = VALUES(`family`),
  `type_flags` = VALUES(`type_flags`),
  `HealthModifier` = VALUES(`HealthModifier`),
  `ManaModifier` = VALUES(`ManaModifier`),
  `DamageModifier` = VALUES(`DamageModifier`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `flags_extra` = VALUES(`flags_extra`),
  `AIName` = VALUES(`AIName`),
  `lootid` = VALUES(`lootid`),
  `mingold` = VALUES(`mingold`),
  `maxgold` = VALUES(`maxgold`),
  `speed_run` = VALUES(`speed_run`);

INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `gossip_menu_id`, `type`, `rank`, `HealthModifier`, `DamageModifier`, `unit_flags`, `dynamicflags`, `type_flags`, `flags_extra`, `CreatureImmunitiesId`, `lootid`, `AIName`, `VerifiedBuild`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags2`) VALUES
(765347, 'Speak with Priestess Filaria', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765348, 'Give Filaria the focus', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765349, 'Commune with the Shimmering Spirit', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765350, 'Speak with Aerithel', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048),
(765351, 'See the caretakers to safety', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33554944, 0, 0, 128, 0, 0, '', 12340, 1, 2000, 2000, 2048)
ON DUPLICATE KEY UPDATE
  `name` = VALUES(`name`),
  `subname` = VALUES(`subname`),
  `minlevel` = VALUES(`minlevel`),
  `maxlevel` = VALUES(`maxlevel`),
  `faction` = VALUES(`faction`),
  `npcflag` = VALUES(`npcflag`),
  `gossip_menu_id` = VALUES(`gossip_menu_id`),
  `type` = VALUES(`type`),
  `rank` = VALUES(`rank`),
  `HealthModifier` = VALUES(`HealthModifier`),
  `DamageModifier` = VALUES(`DamageModifier`),
  `unit_flags` = VALUES(`unit_flags`),
  `dynamicflags` = VALUES(`dynamicflags`),
  `type_flags` = VALUES(`type_flags`),
  `flags_extra` = VALUES(`flags_extra`),
  `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`),
  `lootid` = VALUES(`lootid`),
  `AIName` = VALUES(`AIName`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`),
  `unit_class` = VALUES(`unit_class`),
  `BaseAttackTime` = VALUES(`BaseAttackTime`),
  `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_flags2` = VALUES(`unit_flags2`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (87471, 97530, 629238, 765347, 765348, 765349, 765350, 765351, 916176, 916196, 916197, 916198, 916199, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(916288, 0, 56, 1, 1.0),
(916283, 0, 55, 1, 1.0),
(916282, 0, 56, 1, 1.0),
(916281, 0, 56, 1, 1.0),
(916277, 0, 55, 1, 1.0),
(916287, 0, 56, 1, 1.0),
(916280, 0, 56, 1, 1.0),
(916291, 0, 56, 1, 1.0),
(916196, 0, 56, 1, 1.0),
(916199, 0, 55, 1, 1.0),
(916197, 0, 55, 1, 1.0),
(916198, 0, 56, 1, 1.0),
(97530, 0, 56, 1, 1.0),
(629238, 0, 56, 1, 1.0),
(87471, 0, 56, 1, 1.0),
(916176, 0, 146, 1, 1.0),
(765347, 0, 11686, 1, 1.0),
(765348, 0, 11686, 1, 1.0),
(765349, 0, 11686, 1, 1.0),
(765350, 0, 11686, 1, 1.0),
(765351, 0, 11686, 1, 1.0);

DELETE FROM `creature_display_preset` WHERE `entry` IN (87471, 97530, 629238, 916196, 916197, 916198, 916199, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(916288, 56, 4, 1, 5, 0, 2, 5, 4, 6, 0, 145350, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916283, 55, 4, 0, 11, 0, 1, 3, 4, 4, 0, 0, 2679, 5260, 165955, 8590, 165961, 11704, 20635, 157891, 0, 0),
(916282, 56, 4, 1, 5, 2, 1, 7, 5, 4, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916281, 56, 4, 1, 5, 1, 3, 0, 6, 6, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916277, 55, 4, 0, 11, 2, 3, 4, 6, 3, 0, 0, 0, 5260, 165955, 8590, 165879, 3797, 14382, 157891, 0, 0),
(916287, 56, 4, 1, 5, 0, 5, 2, 0, 3, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20695, 0),
(916280, 56, 4, 1, 5, 2, 3, 7, 1, 4, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20695, 0),
(916291, 56, 4, 1, 5, 0, 2, 3, 5, 3, 0, 0, 2679, 5260, 165939, 165956, 25111, 14895, 20648, 0, 20604, 0),
(916196, 56, 4, 1, 5, 2, 1, 7, 5, 4, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(916199, 55, 4, 0, 11, 0, 1, 3, 4, 4, 0, 0, 2679, 5260, 165955, 8590, 165961, 11704, 20635, 157891, 0, 0),
(916197, 55, 4, 0, 11, 0, 1, 3, 4, 4, 0, 0, 2679, 5260, 165955, 8590, 165961, 11704, 20635, 157891, 0, 0),
(916198, 56, 4, 1, 5, 1, 3, 0, 6, 6, 0, 0, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(97530, 56, 4, 1, 5, 0, 2, 5, 4, 6, 0, 145350, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(629238, 56, 4, 1, 5, 0, 2, 5, 4, 6, 0, 145350, 165917, 5260, 165939, 165956, 25111, 14895, 20648, 0, 0, 0),
(87471, 56, 4, 1, 8, 6, 4, 4, 0, 7, 0, 20637, 24095, 0, 24090, 24092, 24091, 24096, 24093, 24094, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (97530, 916288);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(916288, 1, 0, 62235, 0),
(97530, 1, 0, 62235, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (87471, 97530, 629238, 916198, 916288);
INSERT INTO `creature_template_addon` (`entry`, `bytes1`, `bytes2`, `emote`, `auras`) VALUES
(916288, 0, 1, 0, NULL),
(916198, 0, 1, 0, NULL),
(97530, 0, 1, 0, '30987'),
(629238, 0, 1, 0, '22650'),
(87471, 0, 1, 0, '30987');

DELETE FROM `spell_dbc` WHERE `ID` IN (1844305, 1844306, 1844307, 1844308, 1844309, 1844310);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844305, 384, 1, 1, -1, 90, 1, 765347, 1, 'Speak with Priestess Filaria', 16712190),
(1844306, 384, 1, 1, -1, 90, 1, 765348, 1, 'Give Filaria the focus', 16712190),
(1844307, 384, 1, 1, -1, 90, 1, 765349, 1, 'Commune with the Shimmering Spirit', 16712190),
(1844308, 384, 1, 1, -1, 90, 1, 765350, 1, 'Speak with Aerithel', 16712190),
(1844309, 384, 1, 11, -1, 90, 25, 765351, 1, 'See the caretakers to safety', 16712190),
(1844310, 384, 1, 1, -1, 90, 1, 87471, 1, 'Ask Arcanist Drienna', 16712190);

DELETE FROM `spell_dbc` WHERE `ID` IN (1844311, 1844312, 1844313, 1844314, 1844315);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectAura_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844311, 384, 1, 63, 1, -1, 6, 1, 261, 1025, 1, 'A Bitter End - Farewell', 16712190),
(1844312, 384, 1, 22, 1, -1, 6, 1, 4, 0, 1, 'Voices Beyond the Veil - Focus', 16712190),
(1844313, 384, 1, 21, 1, -1, 6, 1, 261, 16385, 1, 'When Light Fades - The altar', 16712190),
(1844314, 384, 1, 21, 1, -1, 6, 1, 261, 1, 1, 'A Bitter End - The gathering', 16712190),
(1844315, 384, 1, 21, 1, -1, 6, 1, 261, 1, 1, 'In Solemn Remembrance - The chest', 16712190);

DELETE FROM `spell_area` WHERE `spell` IN (1844313, 1844314, 1844315);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(1844313, 16, 85026, 85026, 0, 0, 2, 1, 10, 10),
(1844314, 16, 85031, 85031, 0, 0, 2, 1, 8, 8),
(1844315, 16, 85028, 85028, 0, 0, 2, 1, 10, 10);

DELETE FROM `creature` WHERE `guid` IN (12844000, 12844001, 12844002, 12844003, 12844004, 12844005, 12844100, 12844101, 12844102, 12844103, 12844104, 12844105, 12844106, 12844107);
INSERT INTO `creature` (`guid`, `id`, `map`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `MovementType`, `Comment`) VALUES
(12844000, 87471, 1, 1, 0, 2473.49, -6846.8, 103.028, 1.4, 120, 0, 'Drienna above the Spitelash camp'),
(12844001, 916196, 1, 1, 0, 4654.29, -7052.53, 104.012, 3.71, 120, 0, 'Ir’lynn after the farewell'),
(12844002, 916199, 1, 1, 0, 4659.58, -7058.54, 104.301, 3.52, 120, 2, 'Theladrin retraces the vigil'),
(12844003, 916198, 1, 1, 0, 4656.29, -7049.02, 104.358, 4.12, 120, 0, 'Filaria beside Ir’lynn'),
(12844004, 97530, 1, 16384, 1, 4814.28, -7055.13, 98.619, 1.57, 90, 0, 'Aerithel between the candles'),
(12844005, 916197, 1, 1, 0, 4650.85, -7051.66, 103.966, 0.674, 120, 0, 'Theladrin faces the altar beside the priestesses'),
(12844100, 916288, 1, 1, 1, 4792.24, -6825.4, 90.356, 3.92, 120, 0, 'Farewell at the edge of the Remnants'),
(12844101, 916283, 1, 1, 0, 4793.5, -6828.1, 90.268, 2.04, 120, 0, 'Farewell at the edge of the Remnants'),
(12844102, 916282, 1, 1, 0, 4794.5, -6823.25, 90.314, 3.98, 120, 0, 'Farewell at the edge of the Remnants'),
(12844103, 916281, 1, 1, 0, 4795.4, -6829.4, 90.218, 2.23, 120, 0, 'Farewell at the edge of the Remnants'),
(12844104, 916277, 1, 1, 0, 4796.31, -6826.27, 90.184, 2.92, 120, 0, 'Farewell at the edge of the Remnants'),
(12844105, 916287, 1, 1, 0, 4797.56, -6829.9, 90.166, 2.46, 120, 0, 'Farewell at the edge of the Remnants'),
(12844106, 916280, 1, 1, 0, 4796.9, -6832.1, 90.109, 2.08, 120, 0, 'Farewell at the edge of the Remnants'),
(12844107, 916291, 1, 1, 0, 4792.76, -6821.4, 90.436, 4.49, 120, 0, 'Farewell at the edge of the Remnants');

-- The two visits to the heart share a single vigil. The priestess and widower are never visible together.
UPDATE `creature` SET `MovementType` = 2 WHERE `guid` = 12840011 AND `id` = 916188 AND `map` = 1;

DELETE FROM `waypoint_data` WHERE `id` IN (128400110);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`) VALUES
(128400110, 1, 4659.58, -7058.54, 104.301, 3.52, 16000, 0),
(128400110, 2, 4654.6, -7059.64, 103.994, NULL, 0, 0),
(128400110, 3, 4651.19, -7057.47, 103.937, NULL, 0, 0),
(128400110, 4, 4649.28, -7057.1, 103.994, NULL, 0, 0),
(128400110, 5, 4647.17, -7057.63, 104.002, NULL, 0, 0),
(128400110, 6, 4642.15, -7059.71, 103.779, NULL, 0, 0),
(128400110, 7, 4637.2, -7059.19, 103.637, NULL, 0, 0),
(128400110, 8, 4633.14, -7055.78, 103.565, NULL, 0, 0),
(128400110, 9, 4631.04, -7051.79, 103.427, NULL, 0, 0),
(128400110, 10, 4630.57, -7046.36, 103.684, NULL, 0, 0),
(128400110, 11, 4631.23, -7042.52, 103.88, NULL, 0, 0),
(128400110, 12, 4632.79, -7040.12, 103.953, NULL, 0, 0),
(128400110, 13, 4635.39, -7038.2, 103.885, NULL, 0, 0),
(128400110, 14, 4638.42, -7037.26, 103.892, NULL, 0, 0),
(128400110, 15, 4640.34, -7035.76, 103.908, NULL, 0, 0),
(128400110, 16, 4640.99, -7034.1, 103.943, 6.237, 5000, 0),
(128400110, 17, 4639.87, -7032.97, 104.003, NULL, 0, 0),
(128400110, 18, 4638.05, -7033.31, 103.908, NULL, 0, 0),
(128400110, 19, 4635.01, -7034.08, 103.82, NULL, 0, 0),
(128400110, 20, 4632.32, -7032.95, 103.924, NULL, 0, 0),
(128400110, 21, 4630.73, -7031.28, 104.037, NULL, 0, 0),
(128400110, 22, 4630.24, -7029.19, 104.223, NULL, 0, 0),
(128400110, 23, 4629.98, -7028.1, 104.073, NULL, 0, 0),
(128400110, 24, 4630.81, -7024.32, 104.158, NULL, 0, 0),
(128400110, 25, 4633.51, -7020.63, 104.053, NULL, 0, 0),
(128400110, 26, 4637.59, -7016.62, 104.177, NULL, 0, 0),
(128400110, 27, 4641.87, -7014.84, 104.919, NULL, 0, 0),
(128400110, 28, 4643.53, -7014.81, 105.106, NULL, 0, 0),
(128400110, 29, 4646.31, -7014.75, 104.996, NULL, 0, 0),
(128400110, 30, 4651.27, -7015.21, 104.424, 5.11, 5000, 0),
(128400110, 31, 4654.07, -7013.99, 104.528, NULL, 0, 0),
(128400110, 32, 4654.93, -7013.61, 104.749, NULL, 0, 0),
(128400110, 33, 4656.01, -7012.48, 105.06, NULL, 0, 0),
(128400110, 34, 4657.2, -7011.24, 105.108, NULL, 0, 0),
(128400110, 35, 4658.28, -7010.75, 105.248, NULL, 0, 0),
(128400110, 36, 4659.14, -7010.36, 105.09, NULL, 0, 0),
(128400110, 37, 4662.13, -7010.34, 105.073, NULL, 0, 0),
(128400110, 38, 4665.63, -7011.34, 104.659, NULL, 0, 0),
(128400110, 39, 4669.2, -7013.5, 104.699, NULL, 0, 0),
(128400110, 40, 4672.68, -7017.37, 104.689, NULL, 0, 0),
(128400110, 41, 4675.12, -7021.98, 104.895, NULL, 0, 0),
(128400110, 42, 4675.95, -7025.07, 105.292, NULL, 0, 0),
(128400110, 43, 4676.66, -7027.48, 104.8, NULL, 0, 0),
(128400110, 44, 4677.15, -7029.14, 104.818, NULL, 0, 0),
(128400110, 45, 4677.6, -7030.64, 104.563, NULL, 0, 0),
(128400110, 46, 4678.91, -7035.65, 104.314, 3.18, 5000, 0),
(128400110, 47, 4678.57, -7039.8, 104.326, NULL, 0, 0),
(128400110, 48, 4676.72, -7045.81, 104.738, NULL, 0, 0),
(128400110, 49, 4673.35, -7050.73, 104.657, NULL, 0, 0),
(128400110, 50, 4668.63, -7055.19, 104.534, NULL, 0, 0),
(128400110, 51, 4665.36, -7058.57, 104.385, NULL, 0, 0),
(128400110, 52, 4662.98, -7061.61, 103.998, NULL, 0, 0),
(128400110, 53, 4661.92, -7062.36, 103.853, NULL, 0, 0),
(128400110, 54, 4660.99, -7062.24, 103.875, NULL, 0, 0),
(128400110, 55, 4660.17, -7061.34, 104.015, NULL, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` IN (12840011, 12844002);
INSERT INTO `creature_addon` (`guid`, `path_id`, `bytes2`) VALUES
(12840011, 128400110, 1),
(12844002, 128400110, 1);

INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(86540, 2, 138107, 'Aerithel''s Chest', 1, 12340)
ON DUPLICATE KEY UPDATE
  `type` = VALUES(`type`),
  `displayId` = VALUES(`displayId`),
  `name` = VALUES(`name`),
  `size` = VALUES(`size`),
  `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `gameobject` WHERE `guid` IN (12844000);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12844000, 86540, 1, 4519.44, -6823.37, 141.562, 2.26, 0.90441219, 0.42665981, 0, 255, 1, 'In Solemn Remembrance - Aerithel’s Chest');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 30 AND ((`SourceGroup` = 0 AND `SourceId` IN (12835501, 12840004, 12840005, 12840006, 12840010, 12840011, 12840013, 12844000, 12844001, 12844002, 12844003, 12844004, 12844005, 12844100, 12844101, 12844102, 12844103, 12844104, 12844105, 12844106, 12844107)) OR (`SourceGroup` = 1 AND `SourceEntry` = 86540 AND `SourceId` = 0) OR (`SourceGroup` = 0 AND `SourceId` = 0 AND `SourceEntry` IN (916176, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(30, 0, 916181, 12840004, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916182, 12840005, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916183, 12840006, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916187, 12840010, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916188, 12840011, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916190, 12840013, 0, 47, 0, 85031, 1, 0, 0, 'At the original station before A Bitter End'),
(30, 0, 916191, 12835501, 0, 47, 0, 85031, 8, 0, 1, 'Andriel returns to her vigil when the farewell ends'),
(30, 0, 916288, 12844100, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916288, 12844100, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916283, 12844101, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916283, 12844101, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916282, 12844102, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916282, 12844102, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916281, 12844103, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916281, 12844103, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916277, 12844104, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916277, 12844104, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916287, 12844105, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916287, 12844105, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916280, 12844106, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916280, 12844106, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916291, 12844107, 0, 47, 0, 85031, 8, 0, 0, 'Assembled for A Bitter End'),
(30, 0, 916291, 12844107, 0, 1, 0, 1844311, 0, 0, 1, 'Stage gives way to the private farewell'),
(30, 0, 916288, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916288, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916283, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916283, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916282, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916282, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916281, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916281, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916277, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916277, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916287, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916287, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916280, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916280, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916291, 0, 0, 47, 0, 85031, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916291, 0, 0, 1, 0, 1844311, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 916176, 0, 0, 47, 0, 85024, 10, 0, 0, 'Hide private actors after abandonment'),
(30, 0, 916176, 0, 0, 1, 0, 1844312, 0, 0, 0, 'Hide private actors when their scene expires'),
(30, 0, 87471, 12844000, 0, 47, 0, 85023, 10, 0, 0, 'The optional conversation at Ravencrest'),
(30, 0, 916196, 12844001, 0, 47, 0, 85031, 66, 0, 0, 'Caretakers who return to the heart'),
(30, 0, 916199, 12844002, 0, 47, 0, 85031, 66, 0, 0, 'Caretakers who return to the heart'),
(30, 0, 916198, 12844003, 0, 47, 0, 85031, 66, 0, 0, 'Caretakers who return to the heart'),
(30, 0, 916197, 12844005, 0, 47, 0, 85031, 66, 0, 0, 'Theladrin returns with the two priestesses after the farewell'),
(30, 0, 916197, 12844005, 0, 47, 0, 85026, 64, 0, 1, 'Theladrin stays by the altar until the news arrives'),
(30, 0, 916199, 12844002, 0, 47, 0, 85026, 64, 0, 0, 'Theladrin takes up the vigil after When Light Fades'),
(30, 0, 97530, 12844004, 0, 47, 0, 85026, 10, 0, 0, 'When Light Fades - find Aerithel among the candles'),
(30, 1, 86540, 0, 0, 47, 0, 85028, 10, 0, 0, 'The chest appears when the widower offers it');

DELETE FROM `creature_questitem` WHERE (`CreatureEntry` = 7886 AND `Idx` = 2) OR (`CreatureEntry` = 97530 AND `Idx` = 0);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(7886, 2, 916017),
(97530, 0, 355003);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (7886, 97530) AND `Item` IN (355003, 916017);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(7886, 916017, 100, 1, 1, 1, 1, 'Spitelash Enchantress - Eldara''s Magical Focus'),
(97530, 355003, 100, 1, 1, 1, 1, 'Aerithel Sorrowsong - Sigil of Thel''dralor');

-- The source satchel has the same container dummy as the native server's other bags.
-- Retain it, enable container handling on this one template and supply the inferred single keepsake.
UPDATE `item_template` SET `Flags` = `Flags` | 4
WHERE `entry` = 541295 AND `displayid` = 71243 AND `spellid_1` = 93461 AND (`Flags` & 4) = 0;

DELETE FROM `item_loot_template` WHERE `Entry` IN (541295);
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(541295, 541628, 100, 0, 1, 1, 1, 'Aerithel’s Satchel - Wedding Ring');

-- Inventory already reapplies the native on-obtain spell. Start its minute timer afresh on login.
INSERT IGNORE INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(355454, 16777216);

UPDATE `spell_custom_attr` SET `attributes` = `attributes` | 16777216
WHERE `spell_id` = 355454;

DELETE FROM `npc_text` WHERE `ID` IN (23204, 23220, 23225, 55679, 55680, 55686, 55689, 57862, 59099, 59100, 59101, 59102, 59103, 59104, 60163, 61415, 61416, 184501, 184505, 184506, 556840);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(23204, 'By Elune’s grace, I lay her light upon you.$B$BMay it steel your spirit against despair, and bind your heart to the sorrow of those who came before.$B$BRemember always: the living endure not for themselves alone, but for the voices that can no longer speak, for the hands that can no longer build, for the dreams left unfinished.$B$BCarry their memory, wanderer, and be strengthened.', 'By Elune’s grace, I lay her light upon you.$B$BMay it steel your spirit against despair, and bind your heart to the sorrow of those who came before.$B$BRemember always: the living endure not for themselves alone, but for the voices that can no longer speak, for the hands that can no longer build, for the dreams left unfinished.$B$BCarry their memory, wanderer, and be strengthened.', 1),
(23220, 'You, I do not recognize you…', 'You, I do not recognize you…', 1),
(23225, 'Ah… you’re here. I’m not sure what awaits the spirits once we leave, or what awaits us outside these ruins. I must admit…I do not recognize these cliffs. It has been so long…$B$BIf we are to leave Thel’dralor behind… I will need your guidance, your steadiness.$B$BWill you continue your journey beside me, my friend?', 'Ah… you’re here. I’m not sure what awaits the spirits once we leave, or what awaits us outside these ruins. I must admit…I do not recognize these cliffs. It has been so long…$B$BIf we are to leave Thel’dralor behind… I will need your guidance, your steadiness.$B$BWill you continue your journey beside me, my friend?', 1),
(55679, '<The priestess blinks in surprise at your appearance, breaking concentration for just a moment.>$B$BOh, hello again.$B$BDid you need something...?', '<The priestess blinks in surprise at your appearance, breaking concentration for just a moment.>$B$BOh, hello again.$B$BDid you need something...?', 1),
(55680, '<The Priestess looks as if she is about to burst into tears.>', '<The Priestess looks as if she is about to burst into tears.>', 1),
(55686, '…She walked this path, day and night. Endlessly, tirelessly… as though each step alone kept the ruins alive, kept our past from fading away.$B$BNow, without her… it all feels hollow. What good is memory, when the one who cherished it most is gone?$B$BSo I shall walk where she once did. Step for step. If nothing else, her vigil will not die while I still draw breath.', '…She walked this path, day and night. Endlessly, tirelessly… as though each step alone kept the ruins alive, kept our past from fading away.$B$BNow, without her… it all feels hollow. What good is memory, when the one who cherished it most is gone?$B$BSo I shall walk where she once did. Step for step. If nothing else, her vigil will not die while I still draw breath.', 1),
(55689, 'You know, I once thought being second to Aerithel meant I could always hide behind her strength.$B$BNow I’ve inherited her place, her burdens, and her mistakes. Lucky me, hm?$B$B…Ah, don’t look so grim, my little delivery helper. If I don’t laugh, I’ll surely drown in my tears.', 'You know, I once thought being second to Aerithel meant I could always hide behind her strength.$B$BNow I’ve inherited her place, her burdens, and her mistakes. Lucky me, hm?$B$B…Ah, don’t look so grim, my little delivery helper. If I don’t laugh, I’ll surely drown in my tears.', 1),
(57862, 'No. Far from it…$B$BI should have seen this... Every restless spirit, every echo of pain… it has been her care, her love for our people… holding them close, unwilling to let them go. The spirits rise because of her, because of her ceaseless heart and the weight she carries. And now… now that I see it, I fear what this means.$B$BOh Aerithel… my Aerithel… how did it come to this?', 'No. Far from it…$B$BI should have seen this... Every restless spirit, every echo of pain… it has been her care, her love for our people… holding them close, unwilling to let them go. The spirits rise because of her, because of her ceaseless heart and the weight she carries. And now… now that I see it, I fear what this means.$B$BOh Aerithel… my Aerithel… how did it come to this?', 1),
(59099, 'Leave…?$B$BYou would have me abandon the fallen? Betray my vows? Forsake my own blood?$B$BYou do not understand what you ask.', 'Leave…?$B$BYou would have me abandon the fallen? Betray my vows? Forsake my own blood?$B$BYou do not understand what you ask.', 1),
(59100, '…Do not speak his name so lightly. He thinks my grief is a curse.$B$BBut if love, if sorrow, binds them… is that truly wrong? Is it not devotion?', '…Do not speak his name so lightly. He thinks my grief is a curse.$B$BBut if love, if sorrow, binds them… is that truly wrong? Is it not devotion?', 1),
(59101, '…Chains…?$B$BNo… no, I wanted only to honor them, to keep them close… not to bind them in torment.', '…Chains…?$B$BNo… no, I wanted only to honor them, to keep them close… not to bind them in torment.', 1),
(59102, '…Peace… They have known only unrest since the fall.$B$BAnd if it is my hand that denies them release…', '…Peace… They have known only unrest since the fall.$B$BAnd if it is my hand that denies them release…', 1),
(59103, '…To let go… after so long clinging to their memory…?$B$BTo walk away, knowing I may never hear their voices again… it is more than I know how to bear.', '…To let go… after so long clinging to their memory…?$B$BTo walk away, knowing I may never hear their voices again… it is more than I know how to bear.', 1),
(59104, '…Theladrin… long ago I gave him my heart, I gave him my trust...I have made many mistakes, but marrying him was never one…nor was welcoming you to our order.$B$B…Very well. If this is the only way, then I owe it to those I have damned… to those I have tormented…$B$BTo let them go. To grant them peace, even if it means… abandoning them to this fate once more. Moving on, when I swore I never would.$B$BI am… afraid, my friend. Will you walk with me?', '…Theladrin… long ago I gave him my heart, I gave him my trust...I have made many mistakes, but marrying him was never one…nor was welcoming you to our order.$B$B…Very well. If this is the only way, then I owe it to those I have damned… to those I have tormented…$B$BTo let them go. To grant them peace, even if it means… abandoning them to this fate once more. Moving on, when I swore I never would.$B$BI am… afraid, my friend. Will you walk with me?', 1),
(60163, 'Should I?$B$BThey feel the same, heartbroken and…and horrible… as they always have. Perhaps I’m not attuned enough to this one here, but as a whole I only feel the fog of negativity.$B$BI’ve always been sensitive to such things, and Priestess Ir’lynn usually helps me dull the weight of it. But perhaps she could try the opposite? Not to shield me from the spirits, but to strengthen the connection instead. If she can…I think I’d be willing to try…$B$BBut I must stay focused, this spell demands all of my concentration and I cannot let it slip now, not when the High Priestess herself calls.$B$BCould you speak with Priestess Ir’lynn for me?', 'Should I?$B$BThey feel the same, heartbroken and…and horrible… as they always have. Perhaps I’m not attuned enough to this one here, but as a whole I only feel the fog of negativity.$B$BI’ve always been sensitive to such things, and Priestess Ir’lynn usually helps me dull the weight of it. But perhaps she could try the opposite? Not to shield me from the spirits, but to strengthen the connection instead. If she can…I think I’d be willing to try…$B$BBut I must stay focused, this spell demands all of my concentration and I cannot let it slip now, not when the High Priestess herself calls.$B$BCould you speak with Priestess Ir’lynn for me?', 1),
(61415, 'You believe I''ll help you search for an artifact like that? You''re even more foolish than you look, mortal.$B$B<Drienna pauses to reconsider.>$B$BThe only one to have the power you seek is my Mistress, Eldara herself. All other enchanted objects would have perished after all these years if it was not imbued by the great magus herself.$B$BI despise the thought of my Mistress'' trinkets in the hands of those traitorous naga moreso than I cringe at the thought of them in yours. Very well, I shall assist you.', 'You believe I''ll help you search for an artifact like that? You''re even more foolish than you look, mortal.$B$B<Drienna pauses to reconsider.>$B$BThe only one to have the power you seek is my Mistress, Eldara herself. All other enchanted objects would have perished after all these years if it was not imbued by the great magus herself.$B$BI despise the thought of my Mistress'' trinkets in the hands of those traitorous naga moreso than I cringe at the thought of them in yours. Very well, I shall assist you.', 1),
(61416, 'Have you found everything you needed yet? I despise this place, almost as much as I despise you.', 'Have you found everything you needed yet? I despise this place, almost as much as I despise you.', 1),
(556840, '<Theladrin stares at the remnants of the spirits in shock.>', '<Theladrin stares at the remnants of the spirits in shock.>', 1),
(184501, '<Filaria cups the focus in both hands.>$B$BWait. There, by the water. Can you see her?$B$BGo on. I’m afraid to move.', '<Filaria cups the focus in both hands.>$B$BWait. There, by the water. Can you see her?$B$BGo on. I’m afraid to move.', 1),
(184505, '<A woman’s face takes shape in the light. Her lips move, but you hear only the water.>', '<A woman’s face takes shape in the light. Her lips move, but you hear only the water.>', 1),
(184506, 'I was nearly home. I could hear my little boy calling me.$B$BThen the light shone again, and here I was. Back among the stones.$B$BPlease. Tell her to stop calling us back.', 'I was nearly home. I could hear my little boy calling me.$B$BThen the light shone again, and here I was. Back among the stones.$B$BPlease. Tell her to stop calling us back.', 1);

DELETE FROM `gossip_menu` WHERE (`MenuID`,`TextID`) IN ((184404, 55679), (184503, 23220), (184503, 61416), (184517, 23225), (184518, 55689), (184519, 55686), (184520, 55680), (184521, 556840), (184522, 23204), (184500, 60163), (184504, 61415), (184507, 57862), (184501, 184501), (184505, 184505), (184506, 184506), (184510, 59099), (184511, 59100), (184512, 59101), (184513, 59102), (184514, 59103), (184515, 59104));
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184404, 55679),
(184503, 23220),
(184503, 61416),
(184517, 23225),
(184518, 55689),
(184519, 55686),
(184520, 55680),
(184521, 556840),
(184522, 23204),
(184500, 60163),
(184504, 61415),
(184507, 57862),
(184501, 184501),
(184505, 184505),
(184506, 184506),
(184510, 59099),
(184511, 59100),
(184512, 59101),
(184513, 59102),
(184514, 59103),
(184515, 59104);

DELETE FROM `gossip_menu_option` WHERE (`MenuID`,`OptionID`) IN ((184404, 1), (184404, 2), (184503, 1), (184505, 1), (184406, 1), (184411, 2), (184411, 1), (184510, 1), (184511, 1), (184512, 1), (184513, 1), (184514, 1), (184517, 1));
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(184404, 1, 0, 'Do you feel any change in the spirits, Priestess?', 1, 1, 184500),
(184404, 2, 0, 'Ir’lynn sent this. Can you use it to reach the spirits?', 1, 1, 184501),
(184503, 1, 0, 'I need a focus powerful enough to speak to the dead. Where should I look?', 1, 1, 184504),
(184505, 1, 0, 'Can you hear me? What keeps you here?', 1, 1, 184506),
(184406, 1, 0, 'The dead spoke of a shining light. Could it be Elune?', 1, 1, 184507),
(184411, 2, 0, 'May I have your blessing, High Priestess?', 1, 1, 184522),
(184411, 1, 0, 'Aerithel, it’s time to leave Thel’dralor.', 1, 1, 184510),
(184510, 1, 0, 'Theladrin knows what you’ve given them. He’s afraid of what it costs them.', 1, 1, 184511),
(184511, 1, 0, 'You hear their prayers. What if they’re prayers to be free of their chains?', 1, 1, 184512),
(184512, 1, 0, 'You came here to give them peace.', 1, 1, 184513),
(184513, 1, 0, 'Then let them go.', 1, 1, 184514),
(184514, 1, 0, 'Theladrin’s still here. Take his hand. You needn’t walk away alone.', 1, 1, 184515),
(184517, 1, 0, 'I’ll walk with you. Tell the others we’re ready.', 1, 1, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`) IN ((14, 184404, 55679), (14, 184503, 61416), (15, 184404, 1), (15, 184404, 2), (15, 184406, 1), (15, 184411, 1), (15, 184411, 2), (15, 184503, 1), (15, 184505, 1), (15, 184510, 1), (15, 184511, 1), (15, 184512, 1), (15, 184513, 1), (15, 184514, 1), (15, 184517, 1));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(14, 184404, 55679, 0, 0, 8, 0, 85004, 0, 0, 0, 'Remember this visitor'),
(14, 184503, 61416, 0, 0, 48, 0, 85023, 0, 1, 0, 'Remember this visitor'),
(15, 184404, 1, 0, 0, 9, 0, 85021, 0, 0, 0, 'Conversation for quest 85021'),
(15, 184404, 2, 0, 0, 9, 0, 85024, 0, 0, 0, 'Conversation for quest 85024'),
(15, 184404, 2, 0, 0, 2, 0, 916017, 1, 0, 0, 'Conversation for quest 85024'),
(15, 184404, 2, 0, 0, 1, 0, 1844312, 0, 0, 1, 'Conversation for quest 85024'),
(15, 184503, 1, 0, 0, 9, 0, 85023, 0, 0, 0, 'Conversation for quest 85023'),
(15, 184503, 1, 0, 0, 48, 0, 85023, 0, 1, 1, 'Conversation for quest 85023'),
(15, 184505, 1, 0, 0, 9, 0, 85024, 0, 0, 0, 'Conversation for quest 85024'),
(15, 184505, 1, 0, 0, 48, 0, 85024, 0, 1, 0, 'Conversation for quest 85024'),
(15, 184505, 1, 0, 0, 2, 0, 916017, 1, 0, 0, 'Conversation for quest 85024'),
(15, 184505, 1, 0, 0, 1, 0, 1844312, 0, 0, 0, 'Conversation for quest 85024'),
(15, 184406, 1, 0, 0, 9, 0, 85029, 0, 0, 0, 'Conversation for quest 85029'),
(15, 184411, 2, 0, 0, 8, 0, 85011, 0, 0, 0, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 8, 0, 85024, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 914752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 14752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 14818, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 14819, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 25312, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 27681, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 27841, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 32999, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 39234, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 48073, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 48074, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 614752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1114752, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1114818, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1114819, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1125312, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1127681, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1127841, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1132999, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1139234, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1148073, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 2, 0, 0, 1, 0, 1148074, 0, 0, 1, 'Light of Thel''dralor - Optional prayer'),
(15, 184411, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184510, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184511, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184512, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184513, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184514, 1, 0, 0, 9, 0, 85025, 0, 0, 0, 'Conversation for quest 85025'),
(15, 184517, 1, 0, 0, 9, 0, 85031, 0, 0, 0, 'Conversation for quest 85031'),
(15, 184517, 1, 0, 0, 1, 0, 1844311, 0, 0, 1, 'Conversation for quest 85031');

DELETE FROM `creature_text` WHERE `CreatureID` IN (97530, 916281, 916282, 916283, 916288);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(916288, 0, 0, 'I’ve said every name on those stones a thousand times. I never once said goodbye.', 15, 0, 100, 1, 'Thel''dralor - reconstructed event dialogue'),
(916288, 1, 0, 'Goodbye, my dears.', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(916288, 2, 0, 'Theladrin… I can’t feel your hand.', 15, 0, 100, 20, 'Thel''dralor - reconstructed event dialogue'),
(916283, 0, 0, 'I’m here, love. I’m right here.', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(916283, 1, 0, 'Aerithel?', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(916282, 0, 0, 'Filaria, get them clear! Let me through!', 15, 0, 100, 5, 'Thel''dralor - reconstructed event dialogue'),
(916281, 0, 0, 'Take my arm, Thiandris. This way.', 15, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue'),
(97530, 0, 0, 'I said goodbye. Why can I still hear you?', 12, 0, 100, 0, 'Thel''dralor - reconstructed event dialogue');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (87471, 97530, 629238, 916176, 916182, 916277, 916280, 916281, 916282, 916283, 916287, 916288, 916291);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(87471, 0, 0, 0, 62, 0, 100, 0, 184503, 1, 0, 0, 0, 0, 134, 1844310, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Drienna - Give the optional lead on Eldara'),
(97530, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - A voice from the altar'),
(97530, 0, 1, 0, 0, 0, 100, 0, 1800, 3000, 14500, 18000, 0, 0, 11, 355451, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Holy Barrage on the attacker'),
(97530, 0, 2, 0, 0, 0, 100, 0, 9000, 11000, 18000, 22000, 0, 0, 11, 355432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Discordant Wail among the candles'),
(97530, 0, 3, 0, 2, 0, 100, 1, 1, 35, 0, 0, 0, 0, 11, 355460, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - One final volley below 35 percent'),
(629238, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghost of Aerithel - Follow the ring bearer until the spell expires'),
(629238, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 2, 180, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ghost of Aerithel - Follow the ring bearer until the spell expires'),
(916176, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 4.4, 'Shimmering Spirit - Turn to Filaria'),
(916176, 0, 1, 2, 62, 0, 100, 0, 184505, 1, 0, 0, 0, 0, 134, 1844307, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(916176, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 10000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(916182, 0, 10, 0, 20, 0, 100, 0, 85021, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - Shock at the proposed ritual'),
(916277, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844404, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse'),
(916280, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844406, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse'),
(916281, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844403, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Lead the acolytes away'),
(916282, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844402, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - Turn back for Aerithel'),
(916283, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844401, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - Stay by his wife'),
(916287, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844405, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse'),
(916288, 0, 0, 1, 62, 0, 100, 0, 184517, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844308, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844311, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916288, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916283, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2, 0, 0.191, 1.52, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916282, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0.3, -2.34, -0.021, -2.19, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916281, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2.27, -2.41, 0.174, -2.42, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916277, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0.58, -4.72, -0.108, -2.3, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916287, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2.43, -4.58, -0.092, -2.66, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916280, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, -2.4, -6.86, -0.104, -2.38, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916291, 3, 73000, 0, 0, 3, 1, 0, 0, 0, 0, 0.24, -6.98, -0.193, -2.08, 'Aerithel - Gather the caretakers for a private farewell'),
(916288, 0, 11, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844400, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - The last vigil'),
(916291, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 1844407, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Caretaker - Flee the sudden collapse');
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (1844400, 1844401, 1844402, 1844403, 1844404, 1844405, 1844406, 1844407);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(1844400, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 3.9, 'Aerithel - 0.05s - Gather at the inner end of the path'),
(1844400, 9, 1, 0, 0, 0, 100, 0, 70, 70, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.12s - Close gossip'),
(1844400, 9, 2, 0, 0, 0, 100, 0, 80, 80, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.20s - Walk'),
(1844400, 9, 3, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.35s - Set pace to 1.8 yards per second'),
(1844400, 9, 4, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 116, 120, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 0.50s - Retain the body through the scene'),
(1844400, 9, 5, 0, 0, 0, 100, 0, 800, 800, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 1.30s - Remember their names'),
(1844400, 9, 6, 0, 0, 0, 100, 0, 6800, 6800, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 8.10s - Say goodbye'),
(1844400, 9, 7, 0, 0, 0, 100, 0, 1100, 1100, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Aerithel - 9.20s - Turn to the arch'),
(1844400, 9, 8, 0, 0, 0, 100, 0, 1300, 1300, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.15, -6803.34, 90.213, 0, 'Aerithel - 10.50s - Walk through the pillars and halt'),
(1844400, 9, 9, 0, 0, 0, 100, 0, 12800, 12800, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 3.142, 'Aerithel - 23.30s - Turn to her husband'),
(1844400, 9, 10, 0, 0, 0, 100, 0, 1100, 1100, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 24.40s - Lose feeling in her hand'),
(1844400, 9, 11, 0, 0, 0, 100, 0, 5800, 5800, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - 30.20s - Fall dead on the path'),
(1844401, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 5.42, 'Theladrin - 0.05s - Gather at the inner end of the path'),
(1844401, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 0.20s - Walk'),
(1844401, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 0.35s - Set pace to 1.8 yards per second'),
(1844401, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Theladrin - 9.20s - Turn to the arch'),
(1844401, 9, 4, 0, 0, 0, 100, 0, 1300, 1300, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4786.15, -6803.34, 90.582, 0, 'Theladrin - 10.50s - Walk through the pillars and halt'),
(1844401, 9, 5, 0, 0, 0, 100, 0, 13300, 13300, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0.001, 'Theladrin - 23.80s - Look at Aerithel'),
(1844401, 9, 6, 0, 0, 0, 100, 0, 4400, 4400, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 28.20s - Reassure her'),
(1844401, 9, 7, 0, 0, 0, 100, 0, 2700, 2700, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 30.90s - Kneel beside her'),
(1844401, 9, 8, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - 32.10s - Call her name'),
(1844402, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.71, 'Ir\'lynn - 0.05s - Gather at the inner end of the path'),
(1844402, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 0.20s - Walk'),
(1844402, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 0.35s - Set pace to 1.8 yards per second'),
(1844402, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Ir\'lynn - 9.20s - Turn to the arch'),
(1844402, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.45, -6805.68, 90.106, 0, 'Ir\'lynn - 10.62s - Walk through the pillars and halt'),
(1844402, 9, 5, 0, 0, 0, 100, 0, 13280, 13280, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.698, 'Ir\'lynn - 23.90s - Watch Aerithel'),
(1844402, 9, 6, 0, 0, 0, 100, 0, 6700, 6700, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4789.57, -6804.1, 90.53, 0, 'Ir\'lynn - 30.60s - Step to her side'),
(1844402, 9, 7, 0, 0, 0, 100, 0, 1600, 1600, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 2.65, 'Ir\'lynn - 32.20s - Face Aerithel'),
(1844402, 9, 8, 0, 0, 0, 100, 0, 600, 600, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 32.80s - Kneel to examine her'),
(1844402, 9, 9, 0, 0, 0, 100, 0, 3700, 3700, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 36.50s - Speak to her husband'),
(1844402, 9, 10, 0, 0, 0, 100, 0, 4900, 4900, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 41.40s - Send the others ahead'),
(1844402, 9, 11, 0, 0, 0, 100, 0, 9300, 9300, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 50.70s - Sense her spirit'),
(1844402, 9, 12, 0, 0, 0, 100, 0, 4300, 4300, 0, 0, 0, 0, 11, 1844309, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Ir\'lynn - 55.00s - Credit the nearby owner after the last line'),
(1844403, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.48, 'Filaria - 0.05s - Gather at the inner end of the path'),
(1844403, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - 0.20s - Walk'),
(1844403, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - 0.35s - Set pace to 1.8 yards per second'),
(1844403, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Filaria - 9.20s - Turn to the arch'),
(1844403, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4785.88, -6805.75, 90.602, 0, 'Filaria - 10.62s - Walk through the pillars and halt'),
(1844403, 9, 5, 0, 0, 0, 100, 0, 13220, 13220, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0.815, 'Filaria - 23.84s - Watch Aerithel'),
(1844403, 9, 6, 0, 0, 0, 100, 0, 19460, 19460, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 4.683, 'Filaria - 43.30s - Turn to Thiandris'),
(1844403, 9, 7, 0, 0, 0, 100, 0, 2200, 2200, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - 45.50s - Guide Thiandris'),
(1844403, 9, 8, 0, 0, 0, 100, 0, 700, 700, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.55, -6804.6, 91.059, 0, 'Filaria - 46.20s - Step to the side of the road'),
(1844403, 9, 9, 0, 0, 0, 100, 0, 1209, 1209, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.55, -6761.04, 95.75, 0, 'Filaria - 47.41s - Walk on past the couple'),
(1844404, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.6, 'Dalenian - 0.05s - Gather at the inner end of the path'),
(1844404, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dalenian - 0.20s - Walk'),
(1844404, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dalenian - 0.35s - Set pace to 1.8 yards per second'),
(1844404, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Dalenian - 9.20s - Turn to the arch'),
(1844404, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.73, -6808.06, 90.141, 0, 'Dalenian - 10.62s - Walk through the pillars and halt'),
(1844404, 9, 5, 0, 0, 0, 100, 0, 13300, 13300, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.693, 'Dalenian - 23.92s - Watch Aerithel'),
(1844404, 9, 6, 0, 0, 0, 100, 0, 22780, 22780, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.98, -6806.91, 90.574, 0, 'Dalenian - 46.70s - Step to the side of the road'),
(1844404, 9, 7, 0, 0, 0, 100, 0, 1624, 1624, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.98, -6762.44, 95.828, 0, 'Dalenian - 48.32s - Walk on past the couple'),
(1844405, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.24, 'Leniara - 0.05s - Gather at the inner end of the path'),
(1844405, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Leniara - 0.20s - Walk'),
(1844405, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Leniara - 0.35s - Set pace to 1.8 yards per second'),
(1844405, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Leniara - 9.20s - Turn to the arch'),
(1844405, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4785.72, -6807.92, 90.392, 0, 'Leniara - 10.62s - Walk through the pillars and halt'),
(1844405, 9, 5, 0, 0, 0, 100, 0, 13380, 13380, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.083, 'Leniara - 24.00s - Watch Aerithel'),
(1844405, 9, 6, 0, 0, 0, 100, 0, 23300, 23300, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.75, -6806.77, 90.803, 0, 'Leniara - 47.30s - Step to the side of the road'),
(1844405, 9, 7, 0, 0, 0, 100, 0, 1066, 1066, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.75, -6764.2, 95.46, 0, 'Leniara - 48.37s - Walk on past the couple'),
(1844406, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.52, 'Thiandris - 0.05s - Gather at the inner end of the path'),
(1844406, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Thiandris - 0.20s - Walk'),
(1844406, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Thiandris - 0.35s - Set pace to 1.8 yards per second'),
(1844406, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Thiandris - 9.20s - Turn to the arch'),
(1844406, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4785.75, -6810.2, 90.448, 0, 'Thiandris - 10.62s - Walk through the pillars and halt'),
(1844406, 9, 5, 0, 0, 0, 100, 0, 13460, 13460, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.234, 'Thiandris - 24.08s - Watch Aerithel'),
(1844406, 9, 6, 0, 0, 0, 100, 0, 23720, 23720, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.5, -6809.05, 90.632, 0, 'Thiandris - 47.80s - Step to the side of the road'),
(1844406, 9, 7, 0, 0, 0, 100, 0, 1149, 1149, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4784.5, -6766.75, 95.157, 0, 'Thiandris - 48.95s - Walk on past the couple'),
(1844407, 9, 0, 0, 0, 0, 100, 0, 50, 50, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.82, 'Andriel - 0.05s - Gather at the inner end of the path'),
(1844407, 9, 1, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Andriel - 0.20s - Walk'),
(1844407, 9, 2, 0, 0, 0, 100, 0, 150, 150, 0, 0, 0, 0, 136, 0, 0, 72, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Andriel - 0.35s - Set pace to 1.8 yards per second'),
(1844407, 9, 3, 0, 0, 0, 100, 0, 8850, 8850, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.571, 'Andriel - 9.20s - Turn to the arch'),
(1844407, 9, 4, 0, 0, 0, 100, 0, 1420, 1420, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4788.39, -6810.32, 90.037, 0, 'Andriel - 10.62s - Walk through the pillars and halt'),
(1844407, 9, 5, 0, 0, 0, 100, 0, 13540, 13540, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.605, 'Andriel - 24.16s - Watch Aerithel'),
(1844407, 9, 6, 0, 0, 0, 100, 0, 23940, 23940, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.83, -6809.17, 90.462, 0, 'Andriel - 48.10s - Step to the side of the road'),
(1844407, 9, 7, 0, 0, 0, 100, 0, 1717, 1717, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 4790.83, -6765.32, 95.263, 0, 'Andriel - 49.82s - Walk on past the couple');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` IN (87471, 916176, 916181, 916183, 916188, 916288) AND (`SourceGroup` > 10 OR `SourceEntry` NOT IN (916181, 916182, 916183, 916188, 916190));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 11, 916181, 0, 0, 9, 0, 85021, 0, 0, 0, 'Filaria - Tell the visitor what to ask of Ir''lynn'),
(22, 1, 87471, 0, 0, 9, 0, 85023, 0, 0, 0, 'Drienna - Give the optional lead on Eldara'),
(22, 1, 87471, 0, 0, 48, 0, 85023, 0, 1, 1, 'Drienna - Give the optional lead on Eldara'),
(22, 12, 916181, 0, 0, 9, 0, 85024, 0, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(22, 12, 916181, 0, 0, 2, 0, 916017, 1, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(22, 12, 916181, 0, 0, 1, 0, 1844312, 0, 0, 1, 'Filaria - Borrow the focus and reveal the spirit'),
(22, 2, 916176, 0, 0, 9, 0, 85024, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 2, 916176, 0, 0, 48, 0, 85024, 0, 1, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 2, 916176, 0, 0, 2, 0, 916017, 1, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 2, 916176, 0, 0, 1, 0, 1844312, 0, 0, 0, 'Shimmering Spirit - Tell the bearer why the dead return'),
(22, 11, 916183, 0, 0, 9, 0, 85029, 0, 0, 0, 'Theladrin - Name the light in the ruins'),
(22, 11, 916188, 0, 0, 8, 0, 85011, 0, 0, 0, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 8, 0, 85024, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 914752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 14752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 14818, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 14819, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 25312, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 27681, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 27841, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 32999, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 39234, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 48073, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 48074, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 614752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1114752, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1114818, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1114819, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1125312, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1127681, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1127841, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1132999, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1139234, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1148073, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 11, 916188, 0, 0, 1, 0, 1148074, 0, 0, 1, 'Aerithel - Light of Thel''dralor on request'),
(22, 12, 916188, 0, 0, 9, 0, 85025, 0, 0, 0, 'Aerithel - Agree to leave at the sixth reply'),
(22, 1, 916288, 0, 0, 9, 0, 85031, 0, 0, 0, 'Aerithel - Gather the caretakers for a private farewell'),
(22, 1, 916288, 0, 0, 1, 0, 1844311, 0, 0, 1, 'Aerithel - Gather the caretakers for a private farewell');

-- A Word with Theladrin bridges the two conversations without changing the return to Aerithel.
REPLACE INTO `quest_template`
    (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `AllowableRaces`, `RewardNextQuest`,
     `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`, `VerifiedBuild`)
SELECT 1844325, 2, `QuestLevel`, `MinLevel`, `QuestSortID`, `AllowableRaces`, 85029,
       'A Word with Theladrin', 'Speak with Groundskeeper Theladrin in the Remnants of Thel’dralor.',
       '<Aerithel falls silent.>$B$B<You should ask Groundskeeper Theladrin about the shining light. Look for him in the ruins southeast of the Heart.>', 'Speak with Groundskeeper Theladrin', 12340
FROM `quest_template` WHERE `ID` = 85029;
REPLACE INTO `quest_template_addon` (`ID`, `PrevQuestID`) VALUES (1844325, 85024);
REPLACE INTO `creature_queststarter` (`id`, `quest`) VALUES (916188, 1844325);
REPLACE INTO `creature_questender` (`id`, `quest`) VALUES (916183, 1844325);
REPLACE INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES (1844325, 'Of course I have a moment. What does Aerithel need?');
REPLACE INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Flags`)
VALUES (1844325, 0, -1, 1, 181, 1);
REPLACE INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`)
VALUES (1844325, 0, 0, 4372, -7184);

-- Groundskeeper Theladrin at the study, farewell, shrine and Heart.
-- Silver-thread Armor, Silver Embroidered Sash, Dusky Leather Leggings and Silver-thread Boots and Cuffs.
-- The local outfit is inferred. Keep the caretaker's mantle, hand wraps and original face.
UPDATE `creature_display_preset` AS `p`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `p`.`entry` AND `t`.`name` = 'Groundskeeper Theladrin'
INNER JOIN `creature_template_model` AS `m` ON `m`.`CreatureID` = `p`.`entry` AND `m`.`Idx` = 0 AND `m`.`CreatureDisplayID` = 55
SET `p`.`item_chest` = 6032, `p`.`item_waist` = 165956, `p`.`item_legs` = 11493,
    `p`.`item_feet` = 8603, `p`.`item_wrists` = 2295
WHERE `p`.`entry` IN (916183, 916197, 916199, 916283) AND `p`.`display_id` = 55
    AND `p`.`race` = 4 AND `p`.`gender` = 0 AND `p`.`class` = 11
    AND `p`.`item_head` = 0 AND `p`.`item_shoulders` = 2679 AND `p`.`item_body` = 5260
    AND `p`.`item_chest` = 165955 AND `p`.`item_waist` = 8590 AND `p`.`item_legs` = 165961
    AND `p`.`item_feet` = 11704 AND `p`.`item_wrists` = 20635 AND `p`.`item_hands` = 157891
    AND `p`.`item_back` = 0 AND `p`.`item_tabard` = 0
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 7110 AND `displayid` = 6032 AND `InventoryType` = 5)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 500843 AND `displayid` = 165956 AND `InventoryType` = 6)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 7373 AND `displayid` = 11493 AND `InventoryType` = 7)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 6394 AND `displayid` = 8603 AND `InventoryType` = 8)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 4036 AND `displayid` = 2295 AND `InventoryType` = 9);

-- Priestess Filaria at the study of the spirits. A Focused Mind (85004) describes an ongoing ritual.
-- She faces the eventual private apparition at 4468.70, -6962.90 in Voices Beyond the Veil (85024).
-- Visual only. Two blue hand effects, no spell cast, quest credit or extra spirit. The effect is inferred.
UPDATE `creature` AS `c`
INNER JOIN `creature_template_addon` AS `a` ON `a`.`entry` = `c`.`id`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `c`.`id` AND `t`.`name` = 'Priestess Filaria'
LEFT JOIN `creature_addon` AS `own` ON `own`.`guid` = `c`.`guid`
SET `c`.`orientation` = 1.258, `a`.`auras` = '900901'
WHERE `c`.`guid` = 12840004 AND `c`.`id` = 916181 AND `c`.`map` = 1 AND `c`.`MovementType` = 0
    AND ABS(`c`.`position_x` - 4467.63) < 0.006 AND ABS(`c`.`position_y` + 6966.21) < 0.006
    AND ABS(`c`.`position_z` - 110.012) < 0.001 AND ABS(`c`.`orientation` - 2.56) < 0.0001
    AND `a`.`emote` = 468 AND `a`.`auras` IS NULL AND `own`.`guid` IS NULL
    AND `t`.`AIName` = 'SmartAI' AND `a`.`path_id` = 0
    AND EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916181 AND `source_type` = 0
        AND `action_type` = 12 AND `action_param1` = 916176 AND `action_param2` = 3 AND `action_param3` = 44000);

-- Thel'dralor and the adjoining coast. Correct older homes where the replacement terrain,
-- collision, shorelines or navmesh cut across the spawn or its roaming area.
-- Move the single Monnos the Elder to the Bitter Reaches. Preserve all 61 ordinary giants outside the ruins.
-- GUIDs, AI, orientation, loot, respawns and movement types stay intact.
-- The two offshore creatures and the shark are placed in open water.
CREATE TEMPORARY TABLE `tmp_azshara_home` (
    `guid` INT UNSIGNED PRIMARY KEY, `entry` INT UNSIGNED,
    `x0` DOUBLE, `y0` DOUBLE, `z0` DOUBLE, `r0` DOUBLE,
    `x1` DOUBLE, `y1` DOUBLE, `z1` DOUBLE, `r1` DOUBLE
);

REPLACE INTO `tmp_azshara_home` (`guid`, `entry`, `x0`, `y0`, `z0`, `r0`, `x1`, `y1`, `z1`, `r1`) VALUES
(35175, 6148, 4920.54, -6734.43, 117.816, 5, 4941.51, -6757.6, 116.4598, 2.5),
(35692, 8761, 4350.96, -6852.76, 118.21, 5, 4362, -6862.92, 119.7838, 2),
(35712, 8761, 4591.56, -6981.39, 107.27, 10, 4589.79, -6986.07, 106.8182, 2),
(35755, 8761, 4451.71, -6743.29, 93.2445, 10, 4452.55, -6733.12, 93.5215, 10),
(35765, 8761, 4318.18, -6877.79, 95.6833, 10, 4309.52, -6911.7, 101.6244, 10),
(35849, 8764, 4437.73, -6882.73, 122.21, 5, 4427.77, -6890.28, 118.2911, 2.5),
(35854, 8766, 4911.64, -7066.33, 95.9828, 5, 4918.24, -7062.76, 95.3738, 3),
(35926, 6348, 4220.84, -6714.37, -10.3509, 10, 4205, -6677, -4.8, 6),
(36059, 6352, 4183.68, -6744.64, -9.27974, 10, 4151, -6707, -2.5, 7),
(36314, 6379, 4344.72, -7114.71, 125.665, 5, 4352.51, -7123.7, 126.0681, 3),
(36315, 6379, 4785.11, -7187.06, 85.2539, 5, 4784.26, -7164.98, 86.3725, 3),
(36326, 6379, 4505.94, -7240.23, 100.657, 10, 4501.96, -7252.08, 99.6594, 3),
(36327, 6379, 4484.07, -6792.42, 122.38, 10, 4464.14, -6807.52, 120.289, 2.5),
(36335, 6380, 4452.51, -7149, 116.944, 5, 4434.11, -7152.34, 118.3095, 4),
(36336, 6380, 4651.23, -6908.66, 129.39, 10, 4637.66, -6909.5, 128.0713, 3),
(36339, 6380, 4382.75, -6826.05, 95.745, 5, 4385.54, -6821.78, 96.6892, 3),
(36341, 6380, 4259.48, -6945.37, 96.2022, 10, 4256.12, -6925.25, 96.047, 6),
(36342, 6380, 4419.16, -7175.88, 110.595, 10, 4415.3, -7170.28, 111.8677, 3),
(36344, 6380, 4765.74, -6899.47, 98.2043, 10, 4765.21, -6901.09, 99.3592, 3),
(36345, 6380, 4287.56, -6922.32, 99.6699, 10, 4284.26, -6921.51, 100.0063, 10),
(36357, 6380, 4368.95, -6983.95, 119.362, 10, 4367.74, -6987.13, 121.1135, 3),
(36361, 6380, 4317.43, -6827.14, 92.0794, 5, 4322.03, -6810.78, 92.902, 3),
(36362, 6380, 4543.4, -6685.34, 102.429, 5, 4543.4, -6685.34, 101.9133, 5),
(36364, 6380, 4425.56, -6976.66, 108.08, 10, 4400.64, -6953.53, 109.9492, 3),
(36443, 6135, 4274.66, -7285.48, 12.0445, 5, 4247.25, -7276.31, 10.0329, 3),
(36478, 6137, 4256.19, -7298.26, 8.90849, 10, 4242.37, -7313.27, 7.4181, 3),
(1976945, 12125, 4146.76, -6796.36, -12.8561, 10, 4137, -6797, -9.85, 7);

UPDATE `creature` AS `c`
INNER JOIN `tmp_azshara_home` AS `h` ON `h`.`guid` = `c`.`guid` AND `h`.`entry` = `c`.`id`
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`position_x` = `h`.`x1`, `c`.`position_y` = `h`.`y1`, `c`.`position_z` = `h`.`z1`, `c`.`wander_distance` = `h`.`r1`
WHERE `c`.`map` = 1 AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
    AND `c`.`MovementType` = 1 AND `c`.`currentwaypoint` = 0 AND `c`.`wander_distance` = `h`.`r0`
    AND ABS(`c`.`position_x` - `h`.`x0`) < 0.0056 AND ABS(`c`.`position_y` - `h`.`y0`) < 0.0056
    AND ABS(`c`.`position_z` - `h`.`z0`) < 0.0006 AND COALESCE(`a`.`path_id`, 0) = 0 AND `m`.`SpawnId` IS NULL;

DROP TEMPORARY TABLE `tmp_azshara_home`;

-- No grid registration for a zero spawn mask. Retain the original homes and addon rows for rollback.
-- The Love Potion (4201) still has 17 Breakers, 21 Thunderers and 23 Walkers for Giant Silver Veins.
UPDATE `creature` AS `c`
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`spawnMask` = 0
WHERE `c`.`map` = 1 AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
    AND `c`.`MovementType` = 1 AND `c`.`currentwaypoint` = 0 AND COALESCE(`a`.`path_id`, 0) = 0
    AND `m`.`SpawnId` IS NULL AND (
        (`c`.`guid` = 35110 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4779.32) < 0.0056 AND ABS(`c`.`position_y` + 6981.46) < 0.0056 AND ABS(`c`.`position_z` - 96.0951) < 0.0006 AND `c`.`wander_distance` = 10)
        OR (`c`.`guid` = 35111 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4655.88) < 0.0056 AND ABS(`c`.`position_y` + 7123.48) < 0.0056 AND ABS(`c`.`position_z` - 99.5417) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35116 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4793.03) < 0.0056 AND ABS(`c`.`position_y` + 7113.05) < 0.0056 AND ABS(`c`.`position_z` - 93.3701) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35117 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4431.58) < 0.0056 AND ABS(`c`.`position_y` + 7059.42) < 0.0056 AND ABS(`c`.`position_z` - 162.62) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35118 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4856.27) < 0.0056 AND ABS(`c`.`position_y` + 7023.75) < 0.0056 AND ABS(`c`.`position_z` - 100.45) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35121 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4714.61) < 0.0056 AND ABS(`c`.`position_y` + 7050.92) < 0.0056 AND ABS(`c`.`position_z` - 103.23) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35128 AND `c`.`id` = 6146 AND ABS(`c`.`position_x` - 4714.57) < 0.0056 AND ABS(`c`.`position_y` + 7192.86) < 0.0056 AND ABS(`c`.`position_z` - 86.8969) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35131 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4657.74) < 0.0056 AND ABS(`c`.`position_y` + 6970.29) < 0.0056 AND ABS(`c`.`position_z` - 108.299) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35134 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4871.07) < 0.0056 AND ABS(`c`.`position_y` + 7087.96) < 0.0056 AND ABS(`c`.`position_z` - 107.956) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35135 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4920.03) < 0.0056 AND ABS(`c`.`position_y` + 6854.17) < 0.0056 AND ABS(`c`.`position_z` - 103.275) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35140 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4644.14) < 0.0056 AND ABS(`c`.`position_y` + 6889.65) < 0.0056 AND ABS(`c`.`position_z` - 137.863) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35145 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4706.55) < 0.0056 AND ABS(`c`.`position_y` + 6917.1) < 0.0056 AND ABS(`c`.`position_z` - 110.863) < 0.0006 AND `c`.`wander_distance` = 10)
        OR (`c`.`guid` = 35147 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4841.36) < 0.0056 AND ABS(`c`.`position_y` + 7197.41) < 0.0056 AND ABS(`c`.`position_z` - 99.9027) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35155 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4923.96) < 0.0056 AND ABS(`c`.`position_y` + 6928.36) < 0.0056 AND ABS(`c`.`position_z` - 134.68) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35156 AND `c`.`id` = 6147 AND ABS(`c`.`position_x` - 4486.49) < 0.0056 AND ABS(`c`.`position_y` + 6844.93) < 0.0056 AND ABS(`c`.`position_z` - 138.299) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35166 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4595.43) < 0.0056 AND ABS(`c`.`position_y` + 7162.85) < 0.0056 AND ABS(`c`.`position_z` - 121.56) < 0.0006 AND `c`.`wander_distance` = 3)
        OR (`c`.`guid` = 35169 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4830.12) < 0.0056 AND ABS(`c`.`position_y` + 6922.74) < 0.0056 AND ABS(`c`.`position_z` - 93.41) < 0.0006 AND `c`.`wander_distance` = 5)
        OR (`c`.`guid` = 35183 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4586.81) < 0.0056 AND ABS(`c`.`position_y` + 7025.36) < 0.0056 AND ABS(`c`.`position_z` - 103.963) < 0.0006 AND `c`.`wander_distance` = 10)
        OR (`c`.`guid` = 35184 AND `c`.`id` = 6148 AND ABS(`c`.`position_x` - 4528.15) < 0.0056 AND ABS(`c`.`position_y` + 6987.72) < 0.0056 AND ABS(`c`.`position_z` - 110.1) < 0.0006 AND `c`.`wander_distance` = 10)
    );

UPDATE `creature` SET `position_x` = 4482.87, `position_y` = -7272.63, `position_z` = 99.6713
WHERE `guid` = 51862 AND `id` = 6646 AND `map` = 1 AND `spawnMask` = 1 AND `phaseMask` = 1
    AND `MovementType` = 0 AND `wander_distance` = 0 AND `spawntimesecs` = 43200
    AND ABS(`position_x` - 4483.47) < 0.0056 AND ABS(`position_y` + 7141.17) < 0.0056 AND ABS(`position_z` - 108.877) < 0.0006;

-- Groundskeeper Dalenian at the cave, groundskeeper's post and farewell.
-- Dark Leather Tunic, Silver Embroidered Sash, Forestwalker Kilt and Silver-thread Boots and Cuffs.
-- The local outfit is inferred. Keep the unarmored shoulders, hand wraps and original face.
UPDATE `creature_display_preset` AS `p`
INNER JOIN `creature_template` AS `t` ON `t`.`entry` = `p`.`entry` AND `t`.`name` = 'Groundskeeper Dalenian'
INNER JOIN `creature_template_model` AS `m` ON `m`.`CreatureID` = `p`.`entry` AND `m`.`Idx` = 0 AND `m`.`CreatureDisplayID` = 55
SET `p`.`item_chest` = 13514, `p`.`item_waist` = 165956, `p`.`item_legs` = 35315,
    `p`.`item_feet` = 8603, `p`.`item_wrists` = 2295
WHERE `p`.`entry` IN (916177, 916192, 916277) AND `p`.`display_id` = 55
    AND `p`.`race` = 4 AND `p`.`gender` = 0 AND `p`.`class` = 11
    AND `p`.`item_head` = 0 AND `p`.`item_shoulders` = 0 AND `p`.`item_body` = 5260
    AND `p`.`item_chest` = 165955 AND `p`.`item_waist` = 8590 AND `p`.`item_legs` = 165879
    AND `p`.`item_feet` = 3797 AND `p`.`item_wrists` = 14382 AND `p`.`item_hands` = 157891
    AND `p`.`item_back` = 0 AND `p`.`item_tabard` = 0
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 2317 AND `displayid` = 13514 AND `InventoryType` = 5)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 500843 AND `displayid` = 165956 AND `InventoryType` = 6)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 30535 AND `displayid` = 35315 AND `InventoryType` = 7)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 6394 AND `displayid` = 8603 AND `InventoryType` = 8)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 4036 AND `displayid` = 2295 AND `InventoryType` = 9);

-- Prayer responses and the spirits at the memorials.
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 916180, 14, 0, 'Mother Moon, lead the lost ones home.', 15, 0, 100, 'Well-Watcher Karania - First prayer - Whisper'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 916180 AND `t`.`name` = 'Well-Watcher Karania' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 916180 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916180 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 916179, 14, 0, 'It''s been so long since anyone knelt beside me.', 15, 0, 100, 'Well-Watcher Delvanna - First prayer - Whisper'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 916179 AND `t`.`name` = 'Well-Watcher Delvanna' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 916179 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916179 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 916178, 14, 0, 'Leave that candle burning, won''t you? It''s for my sister.', 15, 0, 100, 'Well-Watcher Nerielle - First prayer - Whisper'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 916178 AND `t`.`name` = 'Well-Watcher Nerielle' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 916178 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 916178 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97524, 14, 0, 'Behind me! Get the children behind me!', 12, 0, 100, 'Forgotten Champion - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97524 AND `t`.`name` = 'Forgotten Champion' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97524 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97524 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97525, 14, 0, 'Tell your queen that Thel''dralor will never kneel!', 12, 0, 100, 'Forgotten Noble - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97525 AND `t`.`name` = 'Forgotten Noble' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97525 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97525 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97527, 14, 0, 'Ha! You heard me coming this time.', 12, 0, 100, 'Forgotten Ranger - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97527 AND `t`.`name` = 'Forgotten Ranger' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97527 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97527 AND `source_type` = 0 AND `id` = 14);
REPLACE INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `comment`)
SELECT 97526, 14, 0, 'Halt! Give the watchword!', 12, 0, 100, 'Forgotten Sentinel - Summoned at the monument - Speak'
FROM `creature_template` AS `t` WHERE `t`.`entry` = 97526 AND `t`.`name` = 'Forgotten Sentinel' AND `t`.`AIName` = 'SmartAI'
    AND NOT EXISTS (SELECT 1 FROM `creature_text` WHERE `CreatureID` = 97526 AND `GroupID` = 14)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 97526 AND `source_type` = 0 AND `id` = 14);
UPDATE `creature_template_addon` SET `auras` = '365039'
WHERE `entry` IN (97524, 97525, 97526, 97527) AND `auras` = '22650';
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (916180, 916179, 916178, 97524, 97525, 97527, 97526);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(97524, 0, 0, 0, 0, 0, 100, 0, 1600, 2600, 4100, 6400, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Strike'),
(97524, 0, 1, 0, 0, 0, 100, 0, 4800, 6300, 9100, 12500, 0, 0, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - In combat - Cleave'),
(97524, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Champion - Summoned at the monument - Speak'),
(97525, 0, 0, 0, 0, 0, 100, 0, 450, 1250, 3300, 4700, 0, 0, 11, 20829, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Arcane Bolt'),
(97525, 0, 1, 0, 0, 0, 100, 0, 4200, 6600, 9900, 14400, 0, 0, 11, 13339, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - In combat - Fire Blast'),
(97525, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Noble - Summoned at the monument - Speak'),
(97526, 0, 0, 0, 0, 0, 100, 0, 1400, 2400, 4800, 7200, 0, 0, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - In combat - Strike'),
(97526, 0, 1, 0, 9, 0, 100, 0, 0, 0, 2600, 3300, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - At range - Shoot'),
(97526, 0, 2, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 2306, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - On spawn - Wear the recorded appearance'),
(97526, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Sentinel - Summoned at the monument - Speak'),
(97527, 0, 0, 0, 9, 0, 100, 0, 0, 0, 2600, 3400, 6, 28, 11, 15620, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Shoot'),
(97527, 0, 1, 0, 9, 0, 100, 0, 2500, 4500, 10200, 14400, 6, 28, 11, 12551, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - At range - Frost Shot'),
(97527, 0, 2, 0, 9, 0, 100, 0, 1500, 2600, 6100, 8400, 0, 5, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - Close combat - Strike'),
(97527, 0, 14, 0, 54, 0, 100, 1, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgotten Ranger - Summoned at the monument - Speak'),
(916178, 0, 0, 14, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844202, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Nerielle - Receive /pray - Credit only this visitor'),
(916178, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Nerielle - First prayer - Whisper'),
(916179, 0, 0, 14, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844201, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Delvanna - Receive /pray - Credit only this visitor'),
(916179, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Delvanna - First prayer - Whisper'),
(916180, 0, 0, 14, 22, 0, 100, 0, 74, 0, 0, 0, 0, 0, 134, 1844200, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Karania - Receive /pray - Credit only this visitor'),
(916180, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Well-Watcher Karania - First prayer - Whisper');

-- Thel'dralor and the adjoining coast. Correct older homes where the replacement terrain,
-- collision, shorelines or navmesh cut across the spawn or its roaming area.
-- Grounding and roaming corrections for coursers, oozes and Thunderheads inside the ruins.
-- GUIDs, AI, orientation, loot, respawns and movement types stay intact.
CREATE TEMPORARY TABLE `tmp_azshara_footing` (
    `guid` INT UNSIGNED PRIMARY KEY, `entry` INT UNSIGNED,
    `x0` DOUBLE, `y0` DOUBLE, `z0` DOUBLE, `r0` DOUBLE,
    `x1` DOUBLE, `y1` DOUBLE, `z1` DOUBLE, `r1` DOUBLE
);

REPLACE INTO `tmp_azshara_footing` (`guid`, `entry`, `x0`, `y0`, `z0`, `r0`, `x1`, `y1`, `z1`, `r1`) VALUES
(35682, 8761, 4383.1, -7144.98, 119.559, 10, 4383.1, -7144.98, 119.93, 4),
(35710, 8761, 4285.98, -6975.06, 116.813, 10, 4284.6, -6974.06, 115.9031, 4),
(35754, 8761, 4579.11, -7113.99, 96.359, 10, 4564.02, -7111.47, 98.6936, 10),
(35856, 8766, 4345.18, -6914.16, 99.9526, 10, 4333.4, -6915.85, 100.4587, 2),
(35857, 8766, 4345.43, -6712.21, 96.2752, 3, 4356.53, -6704.35, 96.108, 2),
(35860, 8766, 4481.29, -7172.04, 102.208, 10, 4480.87, -7166.96, 103.5587, 2),
(35861, 8766, 4519.39, -6906.98, 133.26, 10, 4561.41, -6890.89, 125.8381, 3),
(36309, 6379, 4377.24, -6959.85, 113.38, 10, 4371.22, -6956.69, 114.963, 4),
(36316, 6379, 4311.88, -6944.29, 108.64, 10, 4315.74, -6938.69, 108.5427, 2),
(36325, 6379, 4449.21, -6825.27, 116.79, 5, 4448.37, -6815.1, 115.2512, 5),
(36353, 6380, 4519.92, -7023.91, 122.26, 10, 4532.43, -7046.13, 109.8018, 4),
(36354, 6380, 4431.4, -7183.47, 107.79, 10, 4431.4, -7183.47, 107.8029, 3);

UPDATE `creature` AS `c`
INNER JOIN `tmp_azshara_footing` AS `h` ON `h`.`guid` = `c`.`guid` AND `h`.`entry` = `c`.`id`
LEFT JOIN `creature_addon` AS `a` ON `a`.`guid` = `c`.`guid`
LEFT JOIN `creature_movement_override` AS `m` ON `m`.`SpawnId` = `c`.`guid`
SET `c`.`position_x` = `h`.`x1`, `c`.`position_y` = `h`.`y1`, `c`.`position_z` = `h`.`z1`, `c`.`wander_distance` = `h`.`r1`
WHERE `c`.`map` = 1 AND `c`.`spawnMask` = 1 AND `c`.`phaseMask` = 1
    AND `c`.`MovementType` = 1 AND `c`.`currentwaypoint` = 0 AND `c`.`wander_distance` = `h`.`r0`
    AND ABS(`c`.`position_x` - `h`.`x0`) < 0.0056 AND ABS(`c`.`position_y` - `h`.`y0`) < 0.0056
    AND ABS(`c`.`position_z` - `h`.`z0`) < 0.0006 AND COALESCE(`a`.`path_id`, 0) = 0 AND `m`.`SpawnId` IS NULL;

DROP TEMPORARY TABLE `tmp_azshara_footing`;

-- The world sends the whole display row at login, including ModelName. An empty string
-- produces the missing-model cube even when GameObjectDisplayInfo.dbc has the right path.
-- World\Expansion02\Doodads\BoreanTundra\Barnacles\borean_barnacleSM03.mdx
-- Preserve the corrected interaction bounds and both the 32 usable and 27 decorative shells.
UPDATE `gameobjectdisplayinfo_dbc`
SET `ModelName` = 0x576F726C645C457870616E73696F6E30325C446F6F646164735C426F7265616E54756E6472615C4261726E61636C65735C626F7265616E5F6261726E61636C65534D30332E6D6478
WHERE `ID` = 62717 AND `ModelName` = ''
    AND ABS(`GeoBoxMinX` + 0.08954428881) < 0.000001 AND ABS(`GeoBoxMinY` + 0.07499358803) < 0.000001
    AND ABS(`GeoBoxMinZ` + 0.008130323142) < 0.000001 AND ABS(`GeoBoxMaxX` - 0.06156802922) < 0.000001
    AND ABS(`GeoBoxMaxY` - 0.08210810274) < 0.000001 AND ABS(`GeoBoxMaxZ` - 0.06459286809) < 0.000001
    AND EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry` = 255014 AND `displayId` = 62717 AND `Data0` = 5001)
    AND NOT EXISTS (SELECT 1 FROM `gameobject_template` WHERE `displayId` = 62717 AND `entry` NOT IN (255014, 1000030));

-- The Shattered Strand. Reposition the existing refinery and its own sentries as one group.
-- ADT 834793, Altartidalmastery01. Top at 3.9724, the three altar feet start at local -0.174.
-- The inset seats the feet on the bevel. A three-yard focus accommodates the height from the sand.
-- The spell, recipe, models, drops, respawn times and phase are unchanged.
UPDATE `gameobject` AS `g`
INNER JOIN `gameobject_template` AS `t` ON `t`.`entry` = `g`.`id`
INNER JOIN `creature` AS `a` ON `a`.`guid` = 12101003 AND `a`.`map` = `g`.`map`
INNER JOIN `creature` AS `b` ON `b`.`guid` = 12101004 AND `b`.`map` = `g`.`map`
LEFT JOIN `gameobject` AS `other` ON `other`.`id` = `g`.`id` AND `other`.`guid` <> `g`.`guid`
SET `g`.`position_x` = 4114.29,
    `g`.`position_y` = -6933.06,
    `g`.`position_z` = 4.052,
    `t`.`Data1` = 3,
    `a`.`position_x` = 4118.84,
    `a`.`position_y` = -6931.991,
    `a`.`position_z` = 1.654,
    `a`.`orientation` = 3.37256,
    `b`.`position_x` = 4109.65,
    `b`.`position_y` = -6931.9,
    `b`.`position_z` = 1.621,
    `b`.`orientation` = 6.038207
WHERE `g`.`guid` = 12101006 AND `g`.`id` = 395912 AND `g`.`map` = 1 AND `other`.`guid` IS NULL
    AND `t`.`type` = 8 AND `t`.`displayId` = 402 AND `t`.`Data0` = 1670 AND `t`.`Data1` = 1
    AND `g`.`orientation` = 0 AND `g`.`rotation3` = 1 AND `g`.`phaseMask` = 1 AND `g`.`spawnMask` = 1
    AND `a`.`id` = 918578 AND `b`.`id` = 918578 AND `a`.`MovementType` = 0 AND `b`.`MovementType` = 0
    AND `a`.`phaseMask` = 1 AND `b`.`phaseMask` = 1 AND `a`.`spawnMask` = 1 AND `b`.`spawnMask` = 1
    AND ABS(`g`.`position_x` - 4123.84) < 0.0006
    AND ABS(`g`.`position_y` + 6933.991) < 0.0006
    AND ABS(`g`.`position_z` - 1.665) < 0.0006
    AND ABS(`a`.`position_x` - 4128.84) < 0.0006
    AND ABS(`a`.`position_y` + 6931.991) < 0.0006
    AND ABS(`a`.`position_z` - 2.625) < 0.0006
    AND ABS(`a`.`orientation` - 3.5221) < 0.0006
    AND ABS(`b`.`position_x` - 4118.84) < 0.0006
    AND ABS(`b`.`position_y` + 6931.991) < 0.0006
    AND ABS(`b`.`position_z` - 1.654) < 0.0006
    AND ABS(`b`.`orientation` - 5.9027) < 0.0006;

-- Ruins of Faith (85019). Move the existing spawns together so an edited world never gets a mixed layout.
-- Bases follow the HD temple mesh. Only the small, decorative shells use the pillars.
-- Keep the model path, interaction bounds, lock, counts, credit and respawn timers intact.
CREATE TEMPORARY TABLE `tmp_arkkoran_shells` (
    `guid` INT UNSIGNED PRIMARY KEY, `entry` INT UNSIGNED,
    `x0` DOUBLE, `y0` DOUBLE, `z0` DOUBLE, `o0` DOUBLE,
    `qx0` DOUBLE, `qy0` DOUBLE, `qz0` DOUBLE, `qw0` DOUBLE,
    `x1` DOUBLE, `y1` DOUBLE, `z1` DOUBLE, `o1` DOUBLE,
    `qx1` DOUBLE, `qy1` DOUBLE, `qz1` DOUBLE, `qw1` DOUBLE
);

REPLACE INTO `tmp_arkkoran_shells` (`guid`, `entry`, `x0`, `y0`, `z0`, `o0`, `qx0`, `qy0`, `qz0`, `qw0`, `x1`, `y1`, `z1`, `o1`, `qx1`, `qy1`, `qz1`, `qw1`) VALUES
(12842008, 255014, 3902.7529, -7199.9436, 27.2926, 4.4585722, -0.08026309, -0.64930969, -0.35559528, 0.66746293, 3902.1435, -7200.8605, 27.4886, 3.30265132, -0.60853137, 0.24028068, 0.73523661, 0.17714936),
(12842009, 255014, 3900.1042, -7203.7815, 27.5626, 1.59559572, -0.63984348, 0.13654873, 0.6959152, 0.2960689, 3900.7171, -7202.6711, 26.7599, 0.5846128, -0.35436094, -0.48812315, 0.00030092, 0.79759891),
(12842010, 255014, 3895.7556, -7209.9519, 27.6749, 0.18361766, -0.26421579, -0.54224191, -0.13820514, 0.78553362, 3894.321, -7211.387, 27.1308, 4.47163467, -0.21077796, -0.56752283, -0.47203501, 0.64083807),
(12842011, 255014, 3886.5704, -7216.493, 27.2048, 3.85140157, 0.03827709, -0.60418902, -0.69187777, 0.39344077, 3885.5578, -7217.0751, 26.9273, 0.72428091, -0.61775745, -0.01301243, 0.41905764, 0.66527972),
(12842012, 255014, 3882.7005, -7219.1495, 27.5648, 3.55024249, 0.3308318, -0.50701124, -0.7959189, 0.00173643, 3884.0214, -7218.2795, 27.5528, 1.95728484, -0.54001393, 0.27366857, 0.69015447, 0.39645591),
(12842013, 255014, 3870.517, -7224.0961, 27.5642, 5.12099066, -0.40722203, -0.46639644, -0.4848076, 0.6177428, 3872.0733, -7223.8075, 27.5922, 3.74267733, -0.26777252, -0.55825917, -0.63225995, 0.46571658),
(12842014, 255014, 3855.5177, -7226.58, 27.2037, 1.1191651, -0.40975331, 0.47755928, 0.47452814, 0.61551799, 3857.4972, -7226.2976, 26.2848, 0.56599527, -0.56704933, 0.27114198, 0.46203476, 0.62566841),
(12842015, 255014, 3851.7374, -7225.84, 27.4137, 2.82650551, -0.08899002, 0.62292971, 0.73093055, 0.26415882, 3850.2563, -7225.572, 27.5967, 6.12248712, -0.61579883, 0.12943124, 0.00176488, 0.77719768),
(12842016, 255014, 3834.1673, -7221.5279, 27.414, 2.55167713, 0.19422179, 0.59352287, 0.75032233, 0.21685228, 3832.0548, -7220.0729, 27.351, 2.45973746, 0.0719933, 0.62032932, 0.69202599, 0.36208911),
(12842017, 255014, 3827.0257, -7216.7081, 27.564, 5.11700053, -0.59263498, -0.19691441, -0.62062701, 0.47416307, 3828.824, -7217.7883, 27.037, 2.36143349, -0.03137791, 0.6237042, 0.62277333, 0.47134051),
(12842018, 255014, 3820.6833, -7212.4375, 27.4097, 2.58973624, -0.12474297, 0.70176772, 0.51363313, 0.4776424, 3819.3793, -7211.5964, 27.3777, 2.56527878, 0.2660922, 0.66123648, 0.68869751, 0.13287964),
(12842019, 255014, 3812.3691, -7202.023, 27.5631, 1.36959231, -0.12942182, 0.62909983, 0.28246915, 0.71252689, 3812.888, -7202.5292, 26.6862, 2.11012688, 0.23908089, 0.59532508, 0.6292822, 0.43867105),
(12842020, 255014, 3810.8826, -7199.5961, 27.0732, 4.09825167, -0.62076637, -0.16192602, -0.72694054, 0.24492148, 3810.6305, -7199.3929, 27.6301, 5.21130281, -0.61777864, 0.1756875, -0.50158945, 0.57956146),
(12842021, 255014, 3805.7551, -7189.4232, 27.6763, 2.30398119, 0.53423029, 0.19841323, 0.81015666, 0.13739129, 3806.1646, -7190.1376, 26.9573, 2.09550433, 0.50376175, 0.26644683, 0.7852925, 0.24196255),
(12842022, 255014, 3803.8478, -7179.1564, 27.5663, 1.70920605, 0.33194723, 0.46323193, 0.59482077, 0.56693515, 3803.7623, -7177.8735, 27.2947, 4.29001046, -0.46494774, 0.12297876, -0.79980311, 0.35918632),
(12842023, 255014, 3803.6336, -7167.866, 27.5721, 0.59595703, 0.16148561, 0.37120645, 0.18213881, 0.8960768, 3803.0525, -7169.8626, 27.7401, 4.8864767, -0.16135029, 0.37126528, -0.53113071, 0.7443308),
(12842024, 255014, 3804.1244, -7165.0818, 27.6821, 2.85398918, 0.40355427, -0.03183428, 0.90655717, 0.1195183, 3816.7365, -7137.6202, 26.8215, 2.5485445, 0.43643872, -0.13334591, 0.85096517, 0.25999691),
(12842025, 255014, 3816.0109, -7138.0811, 27.3005, 1.36560966, 0.44869816, 0.08324571, 0.63476211, 0.62355207, 3817.8343, -7135.4387, 27.2515, 1.72890711, 0.45628694, -0.0078815, 0.74633536, 0.48448286),
(12842026, 255014, 3820.0326, -7132.8999, 27.081, 0.66901065, 0.42982212, 0.0969348, 0.31744317, 0.83969424, 3832.4981, -7124.1278, 27.7106, 0.83589991, 0.4530138, 0.03664764, 0.42673605, 0.78187709),
(12842027, 255014, 3831.5265, -7124.8861, 27.5706, 5.35214449, 0.22293983, 0.39605856, -0.40957772, 0.79100034, 3843.0996, -7120.1179, 27.7369, 0.89166392, 0.38390189, -0.14449049, 0.47482037, 0.77864463),
(12842028, 255014, 3843.618, -7120.0691, 27.6819, 3.94761718, 0.12760741, 0.38983909, -0.7986149, 0.44040444, 3851.4814, -7119.1304, 27.0679, 1.6534132, 0.32488227, -0.250419, 0.68172663, 0.60579752),
(12842029, 255014, 3850.0758, -7119.2673, 27.2119, 4.2873975, 0.18702062, 0.36507733, -0.7198882, 0.55991323, 3853.1381, -7118.2192, 27.7289, 4.18391803, 0.17091817, 0.37288758, -0.74362609, 0.52797923),
(12842030, 255014, 3854.6362, -7118.2119, 27.4219, 0.56697436, 0.40380472, -0.07211043, 0.32497274, 0.85213529, 3863.2841, -7118.6263, 27.3182, 2.67884642, 0.06185791, -0.43068484, 0.85715, 0.27564115),
(12842031, 255014, 3873.9785, -7120.7126, 27.2952, 5.83885396, 0.5776235, 0.14530231, -0.35061758, 0.72270716, 3885.8461, -7126.8371, 26.9852, 4.82408075, 0.55650005, 0.21228248, -0.65896558, 0.4593563),
(12842032, 255014, 3884.829, -7126.0309, 27.2952, 5.82632288, 0.5151913, -0.29888808, -0.05771358, 0.80119472, 3896.8966, -7134.9255, 27.7132, 2.08123672, -0.21672453, -0.55541957, 0.65509431, 0.46410239),
(12842033, 255014, 3894.8205, -7132.9153, 27.0752, 6.10071928, 0.41767455, -0.42696379, 0.15811369, 0.78628872, 3907.4617, -7152.1679, 26.7759, 1.76438907, -0.39401707, -0.45768913, 0.62181929, 0.49861005),
(12842034, 255014, 3897.7821, -7136.5489, 27.2052, 1.86232727, -0.05523461, -0.59364094, 0.50179311, 0.62669231, 3908.0695, -7154.1882, 27.5859, 5.16075179, 0.28143427, -0.53434403, -0.23601801, 0.76129279),
(12842035, 255014, 3907.6198, -7152.3582, 27.2049, 2.11140447, -0.5547779, -0.23864255, 0.77746374, 0.17556011, 3897.1749, -7206.2945, 26.2468, 5.20842815, -0.00275614, 0.00559838, -0.51186057, 0.85904588),
(12842036, 255014, 3909.4776, -7161.5098, 27.6756, 1.36429291, -0.13304871, -0.57061497, 0.32799061, 0.74102548, 3820.7898, -7133.4417, 26.3519, 0.811537, 0.01717552, -0.00755423, 0.39481685, 0.91856823),
(12842037, 255014, 3911.3989, -7171.6294, 27.6756, 4.98378893, 0.39866135, -0.42938621, -0.43092795, 0.68629273, 3886.6842, -7128.3259, 26.4493, 0.28692294, 0.00603793, -0.00467989, 0.14299457, 0.98969399),
(12842038, 255014, 3910.7519, -7175.3528, 27.2958, 4.37954355, 0.46939787, -0.34620278, -0.72637603, 0.36357551, 3905.6116, -7150.146, 26.2904, 1.37251764, 0.0016084, -0.01729955, 0.63344342, 0.77359393),
(12842039, 255014, 3909.2392, -7183.5871, 27.2928, 1.25648325, -0.33443917, -0.5577567, 0.26046696, 0.71359293, 3910.192, -7178.871, 27.5768, 1.37526027, -0.49413603, -0.4228154, 0.4734329, 0.59406903),
(12842040, 1000030, 3902.0796, -7200.8568, 27.0239, 4.04104783, 0.40803637, -0.51142111, -0.72579724, 0.21253972, 3901.8613, -7201.3984, 27.8704, 1.18944416, -0.58292382, -0.08564223, 0.5847229, 0.55764179),
(12842041, 1000030, 3895.0494, -7210.762, 27.2881, 3.97697957, 0.37021348, -0.4762124, -0.7660016, 0.22227298, 3901.669, -7201.5782, 27.5659, 4.08730194, 0.32666337, -0.56686531, -0.68568023, 0.31905702),
(12842042, 1000030, 3896.0501, -7209.4037, 27.3322, 4.20724945, 0.15474056, -0.58300226, -0.61828364, 0.50387406, 3901.8059, -7201.2832, 27.1701, 0.7998118, -0.40769892, -0.51169017, 0.04555361, 0.75490372),
(12842043, 1000030, 3881.7114, -7219.8412, 27.6466, 6.03015545, -0.34889755, -0.49475305, -0.29246431, 0.74023952, 3902.502, -7200.2324, 26.9325, 2.40839307, -0.62550768, 0.19179516, 0.71907114, 0.23428926),
(12842044, 1000030, 3854.8381, -7226.4427, 27.1596, 1.86789563, -0.3687301, 0.50990074, 0.52394723, 0.57403715, 3901.0537, -7202.3718, 27.2411, 4.24782572, 0.05079975, -0.65227649, -0.4815273, 0.58316912),
(12842045, 1000030, 3856.1069, -7226.806, 27.6181, 5.75668079, -0.57864192, -0.24725327, -0.44441309, 0.63760204, 3884.9851, -7217.4964, 27.0213, 0.59556305, -0.59625942, -0.16207496, 0.2456641, 0.74689729),
(12842046, 1000030, 3850.7316, -7225.5467, 26.9632, 6.1935573, -0.58972518, 0.21951051, 0.11724804, 0.76830479, 3884.1188, -7218.0268, 26.8804, 3.52893493, -0.3693272, 0.49536956, 0.78496256, 0.04516857),
(12842047, 1000030, 3826.5465, -7216.3904, 27.5358, 3.09794667, -0.49431244, -0.38163688, -0.74242413, 0.24251786, 3883.6005, -7218.3488, 26.8119, 5.77458215, -0.32554167, -0.52518207, -0.32971537, 0.71378861),
(12842048, 1000030, 3827.4889, -7217.0644, 27.655, 2.66117001, 0.32344772, 0.53420321, 0.77992701, 0.04150128, 3850.7014, -7225.5436, 26.9778, 0.07403171, -0.52851373, 0.34151704, 0.28017039, 0.72494407),
(12842049, 1000030, 3811.718, -7201.0221, 27.4646, 2.32280512, 0.49734162, 0.40640856, 0.76226972, 0.08017651, 3851.1037, -7225.6569, 27.1148, 2.97711915, 0.12405252, 0.61690487, 0.77718349, 0.00501743),
(12842050, 1000030, 3805.5775, -7188.8848, 27.8371, 2.24472642, 0.52784395, 0.21482687, 0.8055242, 0.16236053, 3851.2249, -7225.5801, 26.6453, 5.94899079, -0.61944453, -0.11067575, -0.28950701, 0.72126628),
(12842051, 1000030, 3805.8915, -7190.0141, 27.5756, 2.49159366, 0.54779295, 0.1571391, 0.81826887, 0.07527446, 3828.2833, -7217.5342, 27.395, 1.85651034, -0.21747712, 0.58540174, 0.45221466, 0.63679699),
(12842052, 1000030, 3803.6547, -7178.4954, 27.7068, 4.7464521, -0.50452631, 0.26500185, -0.64343749, 0.51109237, 3813.1891, -7203.0732, 26.8709, 2.47204246, -0.55208657, -0.32675992, -0.76628915, 0.03506159),
(12842053, 1000030, 3804.4426, -7164.5789, 27.4353, 5.83883623, 0.0102267, 0.40467874, -0.16778538, 0.8988763, 3803.4394, -7177.4503, 27.7509, 5.02010258, -0.37294125, 0.43091485, -0.41241254, 0.71073421),
(12842054, 1000030, 3804.1007, -7165.6398, 27.5603, 4.72570553, -0.20034735, 0.35175334, -0.60811248, 0.6828834, 3803.9519, -7178.5618, 27.1528, 1.49946685, 0.22812074, 0.42339237, 0.5359723, 0.6938541),
(12842055, 1000030, 3820.446, -7132.4472, 27.254, 5.06808561, 0.18103917, 0.40170665, -0.47998063, 0.75860081, 3818.0897, -7135.7194, 26.716, 3.17748152, 0.40109219, -0.21768083, 0.88571684, 0.08512223),
(12842056, 1000030, 3844.7885, -7119.7819, 27.7344, 2.64702395, 0.20975304, -0.35250791, 0.856977, 0.31198119, 3818.3607, -7135.2026, 26.8054, 5.13240706, 0.05553329, 0.45296351, -0.40381553, 0.7928891),
(12842057, 1000030, 3842.8466, -7120.0978, 27.7928, 1.97741346, 0.29593689, -0.28404141, 0.74316502, 0.52862803, 3818.6836, -7134.974, 26.6105, 1.26672425, 0.44179823, 0.11434253, 0.58971907, 0.66631189),
(12842058, 1000030, 3851.0182, -7118.6657, 27.6606, 0.43569044, 0.40858657, -0.03626542, 0.24865873, 0.87744554, 3864.0806, -7118.5765, 27.5275, 2.79678547, 0.02408587, -0.43443723, 0.877912, 0.19988671),
(12842059, 1000030, 3874.714, -7120.9118, 27.1016, 0.19281419, 0.4963189, -0.32928592, 0.29833809, 0.74581011, 3885.4656, -7126.4365, 27.3259, 5.23525698, 0.58176473, 0.12769479, -0.58383022, 0.55171198),
(12842060, 1000030, 3873.2777, -7120.5051, 27.449, 4.42795007, 0.45773642, 0.38110241, -0.6289951, 0.49960333, 3885.1758, -7126.1869, 27.4695, 0.33454054, 0.33287258, -0.49592938, 0.2987558, 0.74430832),
(12842061, 1000030, 3895.3877, -7133.294, 27.0509, 2.50692005, -0.1391979, -0.58083909, 0.74983912, 0.28458952, 3908.1605, -7154.9037, 27.3898, 1.9421592, -0.50778207, -0.32693448, 0.73782551, 0.30147093),
(12842062, 1000030, 3907.7215, -7153.0955, 27.0322, 5.17359381, 0.27475495, -0.53780899, -0.22651463, 0.76417428, 3907.9657, -7154.5229, 26.9566, 4.85853051, 0.49028834, -0.35262748, -0.55090781, 0.57599635),
(12842063, 1000030, 3907.5247, -7151.5936, 27.3223, 1.61795642, -0.26687012, -0.54176483, 0.47717046, 0.63841958, 3910.2782, -7178.2563, 27.3397, 1.02346181, -0.24104411, -0.53112, 0.20460844, 0.78609457),
(12842064, 1000030, 3909.6506, -7162.2632, 27.7232, 5.36083051, 0.21479768, -0.54512875, -0.15123615, 0.79613079, 3887.0552, -7204.0271, 26.9614, 6.26290871, 0.23412445, 0.5489068, -0.16819832, 0.78459951),
(12842065, 1000030, 3910.6023, -7175.98, 27.1353, 4.75762269, 0.22614759, -0.53763183, -0.43804704, 0.68404976, 3887.1447, -7204.125, 26.5315, 0.91413124, 0.50874058, 0.30999538, 0.31840657, 0.73736229),
(12842066, 1000030, 3910.9024, -7174.6947, 27.3619, 4.30488757, 0.49770308, -0.30410913, -0.75521886, 0.2990882, 3885.8703, -7140.5772, 27.8386, 5.02096811, -0.48168328, 0.63519241, 0.17827154, 0.57682847);

START TRANSACTION;

SELECT (
    EXISTS (
        SELECT 1
        FROM `gameobject` AS `g`
        INNER JOIN `tmp_arkkoran_shells` AS `s` ON `g`.`guid` = `s`.`guid` AND `g`.`id` = `s`.`entry`
        INNER JOIN `gameobject_template` AS `t` ON `t`.`entry` = `g`.`id` AND `t`.`displayId` = 62717
        WHERE `g`.`map` = 1 AND `g`.`phaseMask` = 1 AND `g`.`spawnMask` = 1
            AND ABS(`g`.`position_x` - `s`.`x0`) < 0.0055
            AND ABS(`g`.`position_y` - `s`.`y0`) < 0.0055
            AND ABS(`g`.`position_z` - `s`.`z0`) < 0.0001
            AND ABS(`g`.`orientation` - `s`.`o0`) < 0.00001
            AND ABS(`g`.`rotation0` - `s`.`qx0`) < 0.000001
            AND ABS(`g`.`rotation1` - `s`.`qy0`) < 0.000001
            AND ABS(`g`.`rotation2` - `s`.`qz0`) < 0.000001
            AND ABS(`g`.`rotation3` - `s`.`qw0`) < 0.000001
        HAVING COUNT(*) = 59
    )
) INTO @arkkoran_layout_ok;

UPDATE `gameobject` AS `g`
INNER JOIN `tmp_arkkoran_shells` AS `s` ON `g`.`guid` = `s`.`guid` AND `g`.`id` = `s`.`entry`
SET `g`.`position_x` = `s`.`x1`,
    `g`.`position_y` = `s`.`y1`,
    `g`.`position_z` = `s`.`z1`,
    `g`.`orientation` = `s`.`o1`,
    `g`.`rotation0` = `s`.`qx1`,
    `g`.`rotation1` = `s`.`qy1`,
    `g`.`rotation2` = `s`.`qz1`,
    `g`.`rotation3` = `s`.`qw1`
WHERE @arkkoran_layout_ok = 1 AND `g`.`map` = 1;

COMMIT;

DROP TEMPORARY TABLE `tmp_arkkoran_shells`;

-- A Bitter End. The public gathering stays silent. Only the personal actors speak and move.
UPDATE `spell_dbc` SET `RangeIndex` = 34 WHERE `ID`=1844309 AND `Name_Lang_enUS`='See the caretakers to safety';
UPDATE `creature` SET `position_x`=4788.15, `position_y`=-6824.94, `position_z`=89.849, `orientation`=3.9
WHERE `guid`=12844100 AND `id`=916288 AND `map`=1;
UPDATE `creature` SET `position_x`=4786.15, `position_y`=-6824.94, `position_z`=90.04, `orientation`=5.42
WHERE `guid`=12844101 AND `id`=916283 AND `map`=1;
UPDATE `creature` SET `position_x`=4788.45, `position_y`=-6827.28, `position_z`=89.828, `orientation`=1.71
WHERE `guid`=12844102 AND `id`=916282 AND `map`=1;
UPDATE `creature` SET `position_x`=4785.88, `position_y`=-6827.35, `position_z`=90.023, `orientation`=1.48
WHERE `guid`=12844103 AND `id`=916281 AND `map`=1;
UPDATE `creature` SET `position_x`=4788.73, `position_y`=-6829.66, `position_z`=89.741, `orientation`=1.6
WHERE `guid`=12844104 AND `id`=916277 AND `map`=1;
UPDATE `creature` SET `position_x`=4785.72, `position_y`=-6829.52, `position_z`=89.757, `orientation`=1.24
WHERE `guid`=12844105 AND `id`=916287 AND `map`=1;
UPDATE `creature` SET `position_x`=4785.75, `position_y`=-6831.8, `position_z`=89.745, `orientation`=1.52
WHERE `guid`=12844106 AND `id`=916280 AND `map`=1;
UPDATE `creature` SET `position_x`=4788.39, `position_y`=-6831.92, `position_z`=89.656, `orientation`=1.82
WHERE `guid`=12844107 AND `id`=916291 AND `map`=1;
UPDATE `spell_dbc` SET `DurationIndex` = 62
WHERE `ID` = 1844311 AND `Name_Lang_enUS` = 'A Bitter End - Farewell';
DELETE FROM `creature_text` WHERE `CreatureID` IN (916288,916283,916282,916281);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Emote`, `comment`, `Probability`) VALUES
    (916281, 0, 0, 'Take my arm, Thiandris. This way.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916282, 0, 0, 'I’m so sorry, Theladrin. She’s dead.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916282, 1, 0, 'Filaria, take the others down the path.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916282, 2, 0, 'I can still feel her spirit. She’s here with us.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916283, 0, 0, 'I’m here, love. I’m right here.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916283, 1, 0, 'Aerithel?', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916288, 0, 0, 'I spent so long saying their names... I never said goodbye.', 12, 1, 'A Bitter End - Local farewell dialogue', 100),
    (916288, 1, 0, 'Goodbye, my dears.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916288, 2, 0, 'Theladrin… I can’t feel your hand.', 12, 0, 'A Bitter End - Local farewell dialogue', 100);

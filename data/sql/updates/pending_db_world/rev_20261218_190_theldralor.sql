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
(916190, 'Acolyte Thiandris', 'Caretaker of the Fading Light', 184413, 45, 45, 35, 3, 2, 768, 2048, 0, 0, 7, 1.312, 1.0, 1, 2000, 2000, 2, 'SmartAI', 0, 0, 0) AS incoming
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
(916188, 1, 0, 34206, 0);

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

-- Silverpine quest objectives, spawns, encounters and local NPCs.

-- Creatures. Names, subnames, types, ranks and health from the realm creaturecache or the client Creature.dbc.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `HealthModifier`, `ManaModifier`, `RegenHealth`, `flags_extra`, `VerifiedBuild`) VALUES
(360121, 'Jenna Bates', NULL, 0, 15, 15, 68, 2, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(255540, 'Alkuin Denholm', NULL, 0, 11, 11, 35, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, 'SmartAI', 1.912, 1, 1, 0, 0),
(255541, 'Marlis Denholm', NULL, 0, 11, 11, 35, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, 'SmartAI', 1.912, 1, 1, 0, 0),
(255285, 'Archmage Henricus', NULL, 0, 15, 15, 76, 0, 1, 1, 2000, 2000, 8, 0, 2048, 0, 7, 0, 255285, 22, 48, 'SmartAI', 6, 5, 1, 0, 0),
(254029, 'Arkorius', NULL, 0, 16, 16, 76, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 254029, 0, 0, '', 1.31, 1, 1, 0, 0),
(254962, 'Lilly''s Device', 'Worgen Suppression Enchantment', 0, 16, 16, 98, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 0, 0, 0, 0, 0, 'SmartAI', 3, 1, 0, 64, 0),
(254964, 'Amarion', 'Moonrage Packleader', 0, 16, 16, 24, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, 'SmartAI', 2.4, 1, 1, 64, 0),
(254965, 'Moonrage Worgen', NULL, 0, 14, 15, 24, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 0.4, 1, 1, 64, 0),
(254967, 'Gilnean Villager', NULL, 254967, 15, 15, 35, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, 'SmartAI', 1.3, 1, 1, 0, 0),
(500336, 'Apothecary Janice', NULL, 500336, 15, 15, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360008, 'Vivian Florentine', 'First Aid Trainer', 360008, 15, 15, 68, 81, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.136, 1, 1, 0, 0),
(500337, 'Marcie', 'Scrolls Vendor', 0, 15, 15, 68, 128, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360002, 'Marcus Finch', NULL, 0, 17, 17, 68, 0, 0, 1, 2000, 2000, 8, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.328, 1, 1, 0, 0),
(500335, 'Dalton Grimframe', 'Enchanting Trainer & Supplies', 0, 15, 15, 68, 128, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360001, 'Domina Shadebinder', NULL, 360001, 21, 21, 68, 1, 0, 1, 2000, 2000, 8, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.448, 1, 1, 0, 0),
(360004, 'Gordon Drest', NULL, 360004, 14, 14, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360007, 'Thalia Darkrend', NULL, 360007, 14, 14, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360018, 'Sierra Mogart', 'Food & Drink', 360018, 14, 14, 68, 129, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.336, 1, 1, 0, 0),
(360003, 'Chemist Glinda Vought', 'Alchemy Trainer', 0, 30, 30, 68, 80, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 134217728, 0, 0, 0, '', 1.328, 1, 1, 0, 0),
(360017, 'Father Killian', NULL, 360017, 45, 45, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360118, 'Brother Greyson', NULL, 360118, 15, 15, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360119, 'Sister Florence', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360120, 'Exhausted Adventurer', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360122, 'Ghoulish Altar Boy', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360123, 'Suspicious Remains', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(361226, '"Cuddles"', NULL, 0, 45, 45, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1, 1, 1, 0, 0),
(361229, 'Fodder', NULL, 0, 15, 15, 68, 1, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1, 1, 1, 0, 0),
(500340, 'Silverpine Scientist', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(500338, 'Verminister Nibblewhisker', 'Rat Vendor', 0, 15, 15, 68, 128, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.02, 1, 1, 0, 0),
(360009, 'Groundskeeper Moriarty', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360011, 'William Bentley', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360013, 'Aliana Treese', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(360016, 'Frederick Lind', NULL, 0, 15, 15, 68, 0, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1.2, 1, 1, 0, 0),
(764544, 'Troubled Fisherman', NULL, 0, 30, 30, 35, 0, 3, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 3, 1, 1, 0, 0),
(449255, 'Marcel Holloway', NULL, 0, 14, 14, 68, 4224, 0, 1, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, 0, 0, '', 1, 1, 1, 0, 0) ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `RegenHealth` = VALUES(`RegenHealth`), `flags_extra` = VALUES(`flags_extra`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 500341 AND `AIName` = '';
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (360121,255540,255541,255285,254029,254962,254964,254965,254967,500336,360008,500337,360002,500335,360001,360004,360007,360018,360003,360017,360118,360119,360120,360122,360123,361226,361229,500340,500338,360009,360011,360013,360016,764544,449255);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(360121, 0, 58, 1, 1, 0),
(255540, 0, 49, 1, 1, 0),
(255541, 0, 50, 1, 1, 0),
(255285, 0, 49, 1, 1, 0),
(254029, 0, 16838, 1, 1, 0),
(254962, 0, 407284, 0.3, 1, 0),
(254964, 0, 524, 1, 1, 0),
(254965, 0, 11180, 1, 1, 0),
(254967, 0, 254963, 1, 1, 0),
(500336, 0, 58, 1, 1, 0),
(360008, 0, 58, 1, 1, 0),
(500337, 0, 519, 1, 1, 0),
(360002, 0, 57, 1, 1, 0),
(500335, 0, 57, 1, 1, 0),
(360001, 0, 58, 1, 1, 0),
(360004, 0, 57, 1, 1, 0),
(360007, 0, 58, 1, 1, 0),
(360018, 0, 58, 1, 1, 0),
(360003, 0, 58, 1, 1, 0),
(360017, 0, 57, 1, 1, 0),
(360118, 0, 57, 1, 1, 0),
(360119, 0, 58, 1, 1, 0),
(360120, 0, 57, 1, 1, 0),
(360122, 0, 519, 1, 1, 0),
(360122, 1, 570, 1, 1, 0),
(360122, 2, 569, 1, 1, 0),
(360123, 0, 569, 1, 1, 0),
(361226, 0, 15961, 3, 1, 0),
(361229, 0, 137, 1, 1, 0),
(361229, 1, 987, 1, 1, 0),
(361229, 2, 570, 1, 1, 0),
(500340, 0, 57, 1, 1, 0),
(500338, 0, 57, 1, 1, 0),
(360009, 0, 57, 1, 1, 0),
(360011, 0, 57, 1, 1, 0),
(360013, 0, 58, 1, 1, 0),
(360016, 0, 57, 1, 1, 0),
(764544, 0, 49, 1, 1, 0),
(449255, 0, 1631, 1, 1, 0);

-- Looks rebuilt from footage or new designs (the live displays are not in the client).
DELETE FROM `creature_display_preset` WHERE `entry` IN (360121,255540,255541,255285,500336,360008,360002,500335,360001,360004,360007,360018,360003,360017,360118,360119,360120,500340,500338,360009,360011,360013,360016,764544);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`,
  `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`,
  `item_hands`, `item_back`, `item_tabard`) VALUES
(360121, 58, 5, 1, 1, 0, 2, 0, 9, 0, 0, 0, 0, 147271, 8792, 0, 10097, 6663, 0, 0, 0, 0),
(255540, 49, 1, 0, 1, 2, 3, 1, 4, 7, 0, 0, 0, 46125, 0, 0, 7025, 13153, 0, 0, 0, 0),
(255541, 50, 1, 1, 1, 1, 2, 4, 22, 0, 0, 0, 0, 0, 10025, 0, 0, 66193, 0, 0, 0, 0),
(255285, 49, 1, 0, 1, 3, 4, 3, 9, 2, 0, 12491, 13873, 0, 19487, 3306, 0, 16492, 0, 0, 0, 0),
(500336, 58, 5, 1, 1, 0, 0, 8, 11, 0, 0, 0, 0, 0, 16459, 0, 0, 0, 0, 0, 0, 0),
(360008, 58, 5, 1, 1, 6, 1, 2, 12, 0, 0, 0, 0, 0, 142384, 0, 142386, 142383, 0, 142385, 0, 0),
(360002, 57, 5, 0, 8, 0, 2, 1, 9, 0, 0, 34866, 14945, 0, 9679, 0, 0, 0, 0, 20496, 0, 0),
(500335, 57, 5, 0, 1, 0, 0, 3, 14, 0, 0, 0, 0, 0, 9670, 0, 0, 0, 0, 0, 0, 0),
(360001, 58, 5, 1, 1, 2, 3, 1, 11, 0, 0, 0, 0, 0, 167351, 0, 0, 0, 0, 167349, 0, 0),
(360004, 57, 5, 0, 1, 1, 3, 7, 4, 0, 0, 0, 0, 7889, 13227, 0, 7012, 0, 0, 0, 0, 0),
(360007, 58, 5, 1, 1, 4, 3, 2, 6, 0, 0, 23166, 0, 7947, 14483, 0, 13297, 11071, 0, 13390, 0, 0),
(360018, 58, 5, 1, 1, 22, 4, 9, 20, 0, 0, 0, 0, 147369, 78248, 0, 11064, 6663, 0, 0, 0, 0),
(360003, 58, 5, 1, 1, 2, 3, 8, 12, 0, 0, 0, 0, 5260, 88389, 2201, 1174, 13153, 0, 15993, 0, 0),
(360017, 57, 5, 0, 1, 3, 4, 0, 14, 0, 0, 0, 21185, 0, 21227, 0, 21234, 21230, 0, 21229, 0, 52440),
(360118, 57, 5, 0, 1, 2, 6, 0, 14, 0, 0, 0, 0, 0, 9673, 1238, 0, 13165, 0, 0, 0, 0),
(360119, 58, 5, 1, 1, 6, 5, 1, 7, 0, 0, 0, 0, 0, 16459, 0, 0, 0, 0, 0, 0, 0),
(360120, 57, 5, 0, 1, 3, 4, 4, 2, 0, 0, 0, 2176, 0, 10910, 11062, 11064, 11071, 0, 11063, 17880, 0),
(500340, 57, 5, 0, 1, 1, 4, 6, 13, 0, 0, 9300, 0, 0, 13054, 0, 0, 4211, 0, 15993, 0, 0),
(500338, 57, 5, 0, 1, 1, 2, 3, 9, 0, 0, 0, 0, 0, 66195, 0, 66200, 66190, 0, 0, 0, 0),
(360009, 57, 5, 0, 1, 8, 5, 4, 2, 0, 0, 0, 0, 9805, 10910, 0, 9399, 4211, 0, 0, 0, 0),
(360011, 57, 5, 0, 1, 3, 0, 3, 6, 0, 0, 0, 0, 9805, 6633, 0, 7025, 11071, 0, 0, 0, 0),
(360013, 58, 5, 1, 1, 2, 3, 4, 4, 0, 0, 0, 0, 0, 10025, 0, 0, 13198, 0, 0, 0, 0),
(360016, 57, 5, 0, 1, 2, 4, 5, 9, 0, 0, 0, 0, 7900, 6633, 0, 11166, 13198, 0, 0, 0, 0),
(764544, 49, 1, 0, 1, 3, 0, 2, 1, 0, 0, 7614, 0, 4617, 5010, 3408, 2897, 1098, 2161, 0, 0, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (255540,255285,360002,360007,360017,360119,360009);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(255540, 1, 3335, 0, 0, 0),
(255285, 1, 2089482, 0, 0, 0),
(360002, 1, 2075719, 0, 0, 0),
(360007, 1, 3334, 0, 0, 0),
(360017, 1, 936, 0, 0, 0),
(360119, 1, 0, 13353, 0, 0),
(360009, 1, 3334, 0, 0, 0);

-- Say lines of the Denholm spirits (hqHRzjdCkS8 0:30-0:31 bubbles; SS 073126-190615).
DELETE FROM `creature_text` WHERE `CreatureID` IN (255540,255541);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(255540, 0, 0, 'More invaders?! You''ll never take my home!', 12, 0, 100, 0, 0, 0, 0, 0, 'Alkuin Denholm - Release Spirit'),
(255540, 1, 0, 'I lost it a long time ago...thank you...', 12, 0, 100, 0, 0, 0, 0, 0, 'Alkuin Denholm - put to rest'),
(255541, 0, 0, 'Are you the one who broke everything?! Get out!', 12, 0, 100, 0, 0, 0, 0, 0, 'Marlis Denholm - Release Spirit'),
(255541, 1, 0, 'So tired...I''ll rebuild after I rest a bit...', 12, 0, 100, 0, 0, 0, 0, 0, 'Marlis Denholm - put to rest');

-- Greetings from the realm npccache (live npc_text ids).
DELETE FROM `npc_text` WHERE `ID` IN (360001,360004,360007,360008,360017,360018,360118,500336,254256);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(360001, 'Go away, I''m trying to concentrate...', 'Go away, I''m trying to concentrate...', 0, 0, 1),
(360004, 'My coffin was one of the unlucky ones that was robbed before I was brought back. I never had much to my name, just a decent pair of boots.$B$BBut truly, a man’s nothing without his boots.$B$BI never swung a sword in life, and but you can bet your hide I''m going to learn... I’ll be damned twice over if I don’t get my shoes back.', 'My coffin was one of the unlucky ones that was robbed before I was brought back. I never had much to my name, just a decent pair of boots.$B$BBut truly, a man’s nothing without his boots.$B$BI never swung a sword in life, and but you can bet your hide I''m going to learn... I’ll be damned twice over if I don’t get my shoes back.', 0, 0, 1),
(360007, 'Hey now, I’m not looking for trouble. My coin might be a little dirty, but it spends the same as any other gold here.$B$BNo need to ask where it came from. I just… dig where others don’t bother. You’d be surprised what turns up, odd gems, forgotten things.$B$BTake these boots, for example. Never seen a pair this fine.$B$B…Just hope no one comes looking for them.', 'Hey now, I’m not looking for trouble. My coin might be a little dirty, but it spends the same as any other gold here.$B$BNo need to ask where it came from. I just… dig where others don’t bother. You’d be surprised what turns up, odd gems, forgotten things.$B$BTake these boots, for example. Never seen a pair this fine.$B$B…Just hope no one comes looking for them.', 0, 0, 1),
(360008, 'Those hooligans from the Royal Apothecary Society think they can walk in here and do as they please.$B$BTwo of those buffoons stormed into my tent with an injured man between them and promptly kicked me out! Out of my OWN tent, with my OWN supplies.$B$BThe nerve.$B$BI assume they’re now rummaging through my most expensive items trying to fix whatever “experiment gone wrong” they pulled out of that crypt… though of course, no one bothers to tell me anything.$B$BI just hope that man is alright.', 'Those hooligans from the Royal Apothecary Society think they can walk in here and do as they please.$B$BTwo of those buffoons stormed into my tent with an injured man between them and promptly kicked me out! Out of my OWN tent, with my OWN supplies.$B$BThe nerve.$B$BI assume they’re now rummaging through my most expensive items trying to fix whatever “experiment gone wrong” they pulled out of that crypt… though of course, no one bothers to tell me anything.$B$BI just hope that man is alright.', 0, 0, 1),
(360017, 'This… is my grave.$B$BTo think I once earned a place upon this respected hill is nothing short of astonishing.$B$BYet this plaque feels like a mockery of my undeath.$B$BMy battles are never over and I shall know no eternal rest.', 'This… is my grave.$B$BTo think I once earned a place upon this respected hill is nothing short of astonishing.$B$BYet this plaque feels like a mockery of my undeath.$B$BMy battles are never over and I shall know no eternal rest.', 0, 0, 1),
(360018, 'I swear on the Dark Lady''s blackened heart, that none of this is rotted, moldy, or plagued.', 'I swear on the Dark Lady''s blackened heart, that none of this is rotted, moldy, or plagued.', 0, 0, 1),
(360118, 'Clear off, $R.', 'Clear off, $R.', 0, 0, 1),
(500336, 'Not now, I''m busy and you''re in my way.', 'Not now, I''m busy and you''re in my way.', 0, 0, 1),
(254256, 'The forsaken, t-they''re everywhere.', 'The forsaken, t-they''re everywhere.', 0, 0, 1);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (360001,360004,360007,360008,360017,360018,360118,500336,254967);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(360001, 360001),
(360004, 360004),
(360007, 360007),
(360008, 360008),
(360017, 360017),
(360018, 360018),
(360118, 360118),
(500336, 500336),
(254967, 254256);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (360008,360018);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(360008, 0, 3, 'Train me.', 3266, 5, 16, 0, 0, 0, 0, '', 0, 0),
(360018, 0, 1, 'I want to browse your goods', 3370, 3, 128, 0, 0, 0, 0, '', 0, 0);

-- Trainers: the stock Undercity first aid (83) and alchemy (67) lists.
DELETE FROM `creature_default_trainer` WHERE `CreatureId` IN (360008,360003);
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(360008, 83),
(360003, 67);
-- Vendors: Sierra and Marcie from live merchant windows, Dalton and Nibblewhisker from the Exiles export.
DELETE FROM `npc_vendor` WHERE `entry` IN (360018,500337,500335,500338);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(360018, 0, 1179, 0, 0, 0, 0),
(360018, 1, 1205, 0, 0, 0, 0),
(360018, 2, 4605, 0, 0, 0, 0),
(360018, 3, 4606, 0, 0, 0, 0),
(360018, 4, 772065, 0, 0, 0, 0),
(360018, 5, 772066, 0, 0, 0, 0),
(360018, 6, 772067, 0, 0, 0, 0),
(500337, 0, 1711, 0, 0, 0, 0),
(500337, 1, 3013, 0, 0, 0, 0),
(500337, 2, 3012, 0, 0, 0, 0),
(500337, 3, 1712, 0, 0, 0, 0),
(500337, 4, 955, 0, 0, 0, 0),
(500335, 0, 52510, 0, 0, 0, 0),
(500335, 1, 52511, 0, 0, 0, 0),
(500338, 0, 23015, 0, 0, 0, 0);

-- Objects from the realm gameobjectcache.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(254680, 3, 10, 'Collector''s Chest', '', 'Looting', '', 1, 43, 254680, 0, 0, 0, 0, 0, 0, 254065, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(254681, 3, 188487, 'Curse-Binding Rod', '', 'Looting', '', 1, 43, 254681, 0, 0, 0, 0, 0, 0, 254065, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(254682, 10, 980926, 'Device Installation Point', '', 'Setting Up', '', 1, 1689, 254066, 0, 45000, 0, 1, 45, 0, 0, 0, 355196, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', 0),
(255079, 9, 66377, 'Memorial Plaque', '', '', '', 1, 20031, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', 0),
(99021, 5, 1009682, 'Cart undead RPG PROP', '', 'Inspecting', '', 1, 43, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(99022, 5, 1074449, 'Pouch RPG PROP', '', 'Inspecting', '', 0.99, 43, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326569, 5, 518, 'Sepulcher Target Dummy', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326568, 5, 220009, 'Sepulcher Warlock Circle', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326553, 5, 220003, 'Sepulcher Tesla Coil', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326543, 5, 112185, 'Sepulcher Green Vat', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326547, 5, 220001, 'Sepulcher Orange Vat', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326545, 5, 11359, 'Sepulcher Green BodyJar', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(326552, 5, 220002, 'Sepulcher Hanging Cage', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `unk1` = VALUES(`unk1`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`), `Data4` = VALUES(`Data4`), `Data5` = VALUES(`Data5`), `Data6` = VALUES(`Data6`), `Data7` = VALUES(`Data7`), `Data8` = VALUES(`Data8`), `Data9` = VALUES(`Data9`), `Data10` = VALUES(`Data10`), `Data11` = VALUES(`Data11`), `Data12` = VALUES(`Data12`), `Data13` = VALUES(`Data13`), `Data14` = VALUES(`Data14`), `Data15` = VALUES(`Data15`), `Data16` = VALUES(`Data16`), `Data17` = VALUES(`Data17`), `Data18` = VALUES(`Data18`), `Data19` = VALUES(`Data19`), `Data20` = VALUES(`Data20`), `Data21` = VALUES(`Data21`), `Data22` = VALUES(`Data22`), `Data23` = VALUES(`Data23`), `AIName` = VALUES(`AIName`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (254680,254681,254682);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(254680, 0, 4, 0, 0, 0, 0, 0, 0),
(254681, 0, 4, 0, 0, 0, 0, 0, 0),
(254682, 0, 4, 0, 0, 0, 0, 0, 0);
DELETE FROM `page_text` WHERE `ID` = 20031;
INSERT INTO `page_text` (`ID`, `Text`, `NextPageID`, `VerifiedBuild`) VALUES
(20031, 'Here lies Father Killian,\n\nMay his battles to safeguard Lordaeron finally be at an end.', 0, 0);

-- Loot. Spellbook and staff drop chances estimated from comparable drops and footage.
DELETE FROM `creature_loot_template` WHERE (`Entry` = 1867 AND `Item` IN (355077)) OR
  (`Entry` = 1888 AND `Item` IN (355077)) OR
  (`Entry` = 1889 AND `Item` IN (355077)) OR
  (`Entry` = 1912 AND `Item` IN (355077)) OR
  (`Entry` = 1913 AND `Item` IN (355077)) OR
  (`Entry` = 1914 AND `Item` IN (355077)) OR
  (`Entry` = 1915 AND `Item` IN (355077)) OR
  (`Entry` = 1920 AND `Item` IN (355077)) OR
  (`Entry` = 2120 AND `Item` IN (355077)) OR
  (`Entry` = 254029 AND `Item` IN (354657)) OR
  (`Entry` = 255285 AND `Item` IN (1,414,1179,2589,2592,5110,355078));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1867, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1888, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1889, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1912, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1913, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1914, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1915, 355077, 0, 40, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(1920, 355077, 0, 100, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(2120, 355077, 0, 100, 1, 1, 0, 1, 1, 'Dalaran Spellbook - quest 255025'),
(255285, 355078, 0, 100, 1, 1, 0, 1, 1, 'Archmage Henricus - Jannik''s Staff - quest 255026'),
(255285, 1, 1000115, 0, 0, 1, 5, 1, 1, 'Archmage Henricus - World Loot Level 15'),
(255285, 414, 0, 4.355, 0, 1, 0, 1, 1, 'Archmage Henricus - Dalaran Sharp'),
(255285, 1179, 0, 2.194, 0, 1, 0, 1, 1, 'Archmage Henricus - Ice Cold Milk'),
(255285, 2589, 0, 17.985, 0, 1, 0, 1, 3, 'Archmage Henricus - Linen Cloth'),
(255285, 2592, 0, 21.277, 0, 1, 0, 1, 2, 'Archmage Henricus - Wool Cloth'),
(255285, 5110, 0, 4, 0, 1, 0, 1, 1, 'Archmage Henricus - Dalaran Wizard''s Robe'),
(254029, 354657, 0, 100, 1, 1, 0, 1, 1, 'Arkorius - Arcane Amplification Crystal - quest 254065');
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (254680,254681);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(254680, 354658, 0, 100, 1, 1, 0, 1, 1, 'Collector''s Chest - Curious Dreamcatcher - quest 254065'),
(254681, 354656, 0, 100, 1, 1, 0, 1, 1, 'Curse-Binding Rod - Curse-Binding Rod - quest 254065');

DELETE FROM `creature` WHERE `guid` BETWEEN 12105100 AND 12105104 OR `guid` BETWEEN 12105107 AND 12105134 OR `guid` BETWEEN 12105136 AND 12105142;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`,
  `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12105100, 360121, 0, 0, 0, 1, 1, 0, 429.986, 1624.29, 141.882, 0.62, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Jenna Bates (inn)'),
(12105101, 255540, 0, 0, 0, 1, 1, 1, 1057.92, 1601.58, 29.064, 3.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Alkuin Denholm (Dead Field barn)'),
(12105102, 255541, 0, 0, 0, 1, 1, 0, 1008.06, 1562.41, 34.03, 0.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marlis Denholm (Dead Field hay loft)'),
(12105103, 255285, 0, 0, 0, 1, 1, 1, -226.2, 1123.2, 97.52, 2.8, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Archmage Henricus (Ambermill tower top)'),
(12105104, 254029, 0, 0, 0, 1, 1, 0, -47.41, 874.45, 65.784, 1.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Arkorius (lumbermill)'),
(12105107, 500336, 0, 0, 0, 1, 1, 0, 463.5, 1546.5, 131.26, 2.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Apothecary Janice (first-aid tent)'),
(12105108, 360008, 0, 0, 0, 1, 1, 0, 467.5, 1543, 130.5, 2.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Vivian Florentine (outside her tent)'),
(12105109, 500337, 0, 0, 0, 1, 1, 0, 582, 1628, 94.45, 0.3, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marcie (crypt library)'),
(12105110, 360002, 0, 0, 0, 1, 1, 1, 588, 1632, 94.45, 3.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marcus Finch (crypt library)'),
(12105111, 500335, 0, 0, 0, 1, 1, 0, 586, 1604, 94.45, 1.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Dalton Grimframe (library stairs)'),
(12105112, 360001, 0, 0, 0, 1, 1, 0, 533.7, 1535.3, 134.7, 0.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Domina Shadebinder (rune circle)'),
(12105113, 360004, 0, 0, 0, 1, 1, 0, 553.8, 1537.8, 134.78, 5.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Gordon Drest (Morghast''s counter)'),
(12105114, 360007, 0, 0, 0, 1, 1, 1, 456, 1533, 131.89, 5, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Thalia Darkrend (book stall)'),
(12105115, 360018, 0, 0, 0, 1, 1, 0, 563.2, 1602, 131.65, 3.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Sierra Mogart (food stall)'),
(12105116, 360003, 0, 0, 0, 1, 1, 0, 579.5, 1599.4, 132.02, 4.7, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Chemist Glinda Vought (alchemy tent)'),
(12105117, 360017, 0, 0, 0, 1, 1, 1, 545.3, 1653.6, 137.34, 0.882, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Father Killian (by his obelisk)'),
(12105118, 360118, 0, 0, 0, 1, 1, 0, 535.5, 1421.5, 100.94, 1.5, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Brother Greyson (chapel)'),
(12105119, 360119, 0, 0, 0, 1, 1, 1, 486, 1543, 127.95, 3.8, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Sister Florence (road)'),
(12105120, 360120, 0, 0, 0, 1, 1, 0, 426, 1619.5, 146.88, 1.96, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Exhausted Adventurer (inn upper floor)'),
(12105121, 360122, 0, 0, 0, 1, 1, 0, 533.5, 1424.5, 100.94, 0.8, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Ghoulish Altar Boy (chapel)'),
(12105122, 360123, 0, 0, 0, 1, 1, 0, 540, 1427, 100.94, 2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Suspicious Remains (chapel)'),
(12105123, 361226, 0, 0, 0, 1, 1, 0, 533.5, 1713, 103.48, 4.7, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, '"Cuddles" (crypt operation hall)'),
(12105124, 361229, 0, 0, 0, 1, 1, 0, 540, 1693, 103.31, 2.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Fodder (crypt operation hall)'),
(12105125, 361229, 0, 0, 0, 1, 1, 0, 541.8, 1694.5, 103.31, 2.9, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Fodder (crypt operation hall)'),
(12105126, 361229, 0, 0, 0, 1, 1, 0, 538.6, 1695.2, 103.36, 4.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Fodder (crypt operation hall)'),
(12105127, 500341, 0, 0, 0, 1, 1, 0, 576.8, 1677, 94.35, 2.85, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105128, 500341, 0, 0, 0, 1, 1, 0, 576.8, 1689.5, 94.35, 2.805, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105129, 500341, 0, 0, 0, 1, 1, 0, 576.3, 1711, 94.35, 2.743, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105130, 500341, 0, 0, 0, 1, 1, 0, 588.8, 1673.5, 94.42, 6.038, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105131, 500341, 0, 0, 0, 1, 1, 0, 589, 1696, 94.35, 0.291, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105132, 500341, 0, 0, 0, 1, 1, 0, 588.6, 1708, 94.35, 0.245, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard (training hall)'),
(12105133, 500340, 0, 0, 0, 1, 1, 0, 636, 1670, 94.16, 1.4, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Scientist (crypt north wing)'),
(12105134, 500338, 0, 0, 0, 1, 1, 0, 582.8, 1681.8, 94.35, 4.7, 300, 0, 0, 0, 0, 2, 0, 0, 0, '', 0, 0, 'Verminister Nibblewhisker (walks the crypt)'),
(12105136, 360009, 0, 0, 0, 1, 1, 1, 510, 1607.5, 126.63, 4.1, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Groundskeeper Moriarty (lower graveyard)'),
(12105137, 360011, 0, 0, 0, 1, 1, 0, 499, 1610.5, 126.61, 5.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'William Bentley (lower graveyard)'),
(12105138, 360013, 0, 0, 0, 1, 1, 0, 516.5, 1596, 127.33, 2.6, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Aliana Treese (lower graveyard)'),
(12105139, 360016, 0, 0, 0, 1, 1, 0, 508, 1589.5, 127.34, 1.2, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Frederick Lind (lower graveyard)'),
(12105140, 764544, 0, 0, 0, 1, 1, 0, 1185, 1048.2, 34.39, 1.9, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Troubled Fisherman (The Shining Strand)'),
(12105141, 449255, 0, 0, 0, 1, 1, 0, 131, 1286, 69.56, 3, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Marcel Holloway (road by Olsen''s Farthing)'),
(12105142, 12342, 0, 0, 0, 1, 1, 0, 127.5, 1289, 69.43, 3, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Brown Skeletal Horse (Marcel Holloway''s wagon)');
DELETE FROM `creature_addon` WHERE `guid` IN (12105120,12105122,12105134);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105120, 0, 0, 1, 1, 0, 0, ''),
(12105122, 0, 0, 7, 1, 0, 0, ''),
(12105134, 121051340, 0, 0, 1, 0, 0, '');
DELETE FROM `waypoint_data` WHERE `id` = 121051340;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051340, 1, 582.8, 1681.8, 94.35, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 2, 582.8, 1673.4, 94.38, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 3, 582.8, 1669.2, 94.51, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 4, 585.6, 1665, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 5, 585.6, 1660.8, 94.52, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 6, 591.2, 1660.8, 94.46, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 7, 596.8, 1660.8, 94.4, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 8, 602.4, 1660.8, 94.31, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 9, 608, 1660.8, 94.2, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 10, 613.6, 1660.8, 94.16, NULL, 0, 6000, 0, 0, 0, 100, 0),
(121051340, 11, 599.6, 1660.8, 94.36, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 12, 588.4, 1660.8, 94.49, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 13, 580, 1656.6, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 14, 568.8, 1656.6, 94.4, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 15, 577.2, 1660.8, 94.51, NULL, 0, 6000, 0, 0, 0, 100, 0),
(121051340, 16, 582.8, 1660.8, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051340, 17, 582.8, 1665, 94.53, NULL, 0, 0, 0, 0, 0, 100, 0);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12105101 AND 12105114;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12105101, 326569, 0, 0, 0, 1, 1, 574.8, 1677.6, 94.35, 5.992, 0, 0, 0.145, -0.989, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105102, 326569, 0, 0, 0, 1, 1, 574.8, 1690.2, 94.35, 5.947, 0, 0, 0.167, -0.986, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105103, 326569, 0, 0, 0, 1, 1, 574.4, 1711.8, 94.35, 5.885, 0, 0, 0.198, -0.98, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105104, 326569, 0, 0, 0, 1, 1, 590.8, 1673, 94.43, 2.897, 0, 0, 0.993, 0.122, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105105, 326569, 0, 0, 0, 1, 1, 591, 1696.6, 94.35, 3.433, 0, 0, 0.989, -0.145, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105106, 326569, 0, 0, 0, 1, 1, 590.6, 1708.5, 94.35, 3.387, 0, 0, 0.992, -0.122, 300, 0, 1, '', 0, 'Sepulcher Target Dummy (training hall)'),
(12105107, 184724, 0, 0, 0, 1, 1, 582.5, 1692, 94.35, 0, 0, 0, 0, 1, 300, 0, 1, '', 0, 'Campfire (training hall)'),
(12105108, 255078, 0, 0, 0, 1, 1, 556.26, 1645.05, 138.6, 4.017, 0, 0, 0.906, -0.424, 300, 0, 1, '', 0, 'Memorial Plaque (Father Dayton''s obelisk)'),
(12105109, 255079, 0, 0, 0, 1, 1, 546.74, 1655.35, 138.6, 4.024, 0, 0, 0.904, -0.427, 300, 0, 1, '', 0, 'Memorial Plaque (Father Killian''s obelisk)'),
(12105110, 99021, 0, 0, 0, 1, 1, 771.107, 1349.32, 70.293, 0, 0, 0, 0, 1, 300, 0, 1, '', 0, 'Cart undead RPG PROP'),
(12105111, 99022, 0, 0, 0, 1, 1, 772.893, 1350.05, 71.135, 0, 0, 0, 0, 1, 300, 0, 1, '', 0, 'Pouch RPG PROP'),
(12105112, 254680, 0, 0, 0, 1, 1, -215.648, 813.574, 75.426, 0, 0, 0, 0, 1, 60, 100, 1, '', 0, 'Collector''s Chest (254065)'),
(12105113, 254681, 0, 0, 0, 1, 1, 61.301, 778.367, 70.082, 0, 0, 0, 0, 1, 60, 100, 1, '', 0, 'Curse-Binding Rod (254065)'),
(12105114, 254682, 0, 0, 0, 1, 1, 217.088, 1625.49, 152.215, 0, 0, 0, 0, 1, 60, 0, 1, '', 0, 'Device Installation Point (254066)');

-- Release Spirit (355837) reaches only the Denholm spirits; Lilly's Device appears on the install point.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 355837;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 355837, 0, 0, 31, 0, 3, 255540, 0, 0, 0, 0, '', 'Release Spirit - Alkuin Denholm'),
(13, 1, 355837, 0, 1, 31, 0, 3, 255541, 0, 0, 0, 0, '', 'Release Spirit - Marlis Denholm');
DELETE FROM `spell_target_position` WHERE `ID` = 355197 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(355197, 0, 0, 217.088, 1625.49, 151.827, 0, 0);

DELETE FROM `smart_scripts` WHERE (`entryorguid` = 255540 AND `source_type` = 0) OR
  (`entryorguid` = 255541 AND `source_type` = 0) OR
  (`entryorguid` = 255285 AND `source_type` = 0) OR
  (`entryorguid` = 254962 AND `source_type` = 0) OR
  (`entryorguid` = 25496200 AND `source_type` = 9) OR
  (`entryorguid` = 254964 AND `source_type` = 0) OR
  (`entryorguid` = 254967 AND `source_type` = 0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(255540, 0, 0, 1, 8, 0, 100, 0, 355837, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - On Spellhit Release Spirit - Set Faction Hostile'),
(255540, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Say Line 0'),
(255540, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Store Invoker'),
(255540, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Set Invincibility 50%'),
(255540, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Attack Invoker'),
(255540, 0, 5, 6, 2, 0, 100, 0, 0, 50, 5000, 5000, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Between 0-50% Health - Restore Faction'),
(255540, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Say Line 1'),
(255540, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 255540, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Quest Credit to Stored Player'),
(255540, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alkuin Denholm - Linked - Evade'),
(255541, 0, 0, 1, 8, 0, 100, 0, 355837, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - On Spellhit Release Spirit - Set Faction Hostile'),
(255541, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Say Line 0'),
(255541, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Store Invoker'),
(255541, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Set Invincibility 50%'),
(255541, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Attack Invoker'),
(255541, 0, 5, 6, 2, 0, 100, 0, 0, 50, 5000, 5000, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Between 0-50% Health - Restore Faction'),
(255541, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Say Line 1'),
(255541, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 255541, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Quest Credit to Stored Player'),
(255541, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marlis Denholm - Linked - Evade'),
(255285, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3400, 4800, 0, 0, 11, 13748, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Henricus - In Combat - Cast Arcane Bolt'),
(254962, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 25496200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Just Summoned - Run Event'),
(254962, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - On Death - Despawn Moonrage Worgen'),
(254962, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Linked - Despawn Amarion'),
(25496200, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Set Passive'),
(25496200, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 187.7, 1614.3, 138.75, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 189.2, 1612, 138.6, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 186, 1616.8, 139.6, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 4, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 195.8, 1606.2, 137.55, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 197.9, 1604.5, 137.4, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 193.6, 1607.4, 138.1, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 7, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 188.5, 1630, 139.01, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254965, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 190, 1632.4, 138.9, 0, 'Lilly''s Device - Actionlist - Summon Moonrage Worgen'),
(25496200, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254964, 1, 90000, 0, 1, 0, 8, 0, 0, 0, 0, 190.5, 1624.5, 138.11, 0, 'Lilly''s Device - Actionlist - Summon Amarion'),
(25496200, 9, 10, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 33, 254961, 0, 0, 0, 0, 0, 18, 40, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Quest Credit to Players in 40 yd'),
(25496200, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254965, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Despawn Worgen'),
(25496200, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 254964, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Despawn Amarion'),
(25496200, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 214.1, 1625.5, 149.27, 0.2, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 221.1, 1623.5, 148.89, 3.6, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 15, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 204, 1619.5, 140.11, 1.2, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 16, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 254967, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 0, 199.5, 1625.5, 138.14, 0.2, 'Lilly''s Device - Actionlist - Summon Gilnean Villager'),
(25496200, 9, 17, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lilly''s Device - Actionlist - Despawn'),
(254964, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 0, 20, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - Just Summoned - Set Invincibility 20%'),
(254964, 0, 1, 0, 32, 0, 100, 0, 1, 100000, 15000, 16000, 0, 0, 11, 355199, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Amarion - On Damaged - Cast Dazed'),
(254967, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilnean Villager - Just Summoned - Lie Down');

-- Quest givers and turn-ins.
DELETE FROM `creature_queststarter` WHERE `quest` IN (255147,255148,255025,255026,254065,254066);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(360121, 255147),
(360117, 255148),
(255284, 255025),
(255284, 255026),
(5757, 254065),
(5757, 254066);
DELETE FROM `creature_questender` WHERE `quest` IN (255147);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(360121, 255147);

-- Map markers: turn-ins (-1) and objectives (0-3 creatures, 4-6 items).
DELETE FROM `quest_poi` WHERE `QuestID` IN (254065,254066,255025,255026,255147,255148);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(255147, 0, -1, 0, 21, 0, 0, 1),
(255147, 1, 0, 0, 21, 0, 0, 1),
(255147, 2, 1, 0, 21, 0, 0, 1),
(255148, 0, -1, 0, 21, 0, 0, 1),
(255148, 1, 0, 0, 21, 0, 0, 1),
(255148, 2, 1, 0, 21, 0, 0, 1),
(255025, 0, -1, 0, 21, 0, 0, 1),
(255025, 1, 4, 0, 21, 0, 0, 1),
(255026, 0, -1, 0, 21, 0, 0, 1),
(255026, 1, 4, 0, 21, 0, 0, 1),
(254065, 0, -1, 0, 21, 0, 0, 1),
(254065, 1, 4, 0, 21, 0, 0, 1),
(254065, 2, 5, 0, 21, 0, 0, 1),
(254065, 3, 6, 0, 21, 0, 0, 1),
(254066, 0, -1, 0, 21, 0, 0, 1),
(254066, 1, 0, 0, 21, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (254065,254066,255025,255026,255147,255148);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(255147, 0, 0, 430, 1624),
(255147, 1, 0, 133, 1512),
(255147, 1, 1, 144, 1454),
(255147, 1, 2, 196, 1428),
(255147, 1, 3, 267, 1421),
(255147, 1, 4, 139, 1537),
(255147, 2, 0, 83, 1539),
(255147, 2, 1, 100, 1451),
(255147, 2, 2, 189, 1430),
(255147, 2, 3, 182, 1495),
(255147, 2, 4, 154, 1522),
(255147, 2, 5, 124, 1531),
(255148, 0, 0, 555, 1643),
(255148, 1, 0, 1058, 1602),
(255148, 2, 0, 1008, 1562),
(255025, 0, 0, 579, 1591),
(255025, 1, 0, -290, 810),
(255025, 1, 1, 16, 658),
(255025, 1, 2, 92, 699),
(255025, 1, 3, 96, 708),
(255025, 1, 4, 95, 740),
(255025, 1, 5, -44, 1129),
(255025, 1, 6, -94, 1140),
(255025, 1, 7, -225, 1162),
(255025, 1, 8, -252, 1123),
(255026, 0, 0, 579, 1591),
(255026, 1, 0, -226, 1123),
(254065, 0, 0, 244, 1643),
(254065, 1, 0, 61, 778),
(254065, 2, 0, -47, 874),
(254065, 3, 0, -216, 814),
(254066, 0, 0, 244, 1643),
(254066, 1, 0, 217, 1625);

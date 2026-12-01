-- CoA Darkshore restore: Auberdine Sentinels and lorekeepers, the Moonblade sisters at the Ruins of Mathystra,
-- Moonrest Sanctuary, the Grove of the Ancients and the book exchange. Sources and open items: zone NOTES.md.
-- Creature guids 12140000-12140099, npc_text and gossip menus 9925401-9925420.

-- Templates: live names, QC HealthModifier and types; levels from video and screenshots, the ancients from Onu.
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `rank`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `lootid`, `AIName`, `HealthModifier`, `flags_extra`)
VALUES
(256300, 'Sentinel Melynna Shadowbough', NULL, 0, 40, 40, 80, 2, 0, 1, 0, 2048, 7, 0, '', 1.264, 0),
(256301, 'Sentinel Cylaeth Moonblade', NULL, 9925403, 20, 20, 80, 3, 0, 1, 0, 2048, 7, 0, '', 1.264, 0),
(254996, 'Sentinel Fadrieth Moonblade', NULL, 9925404, 10, 10, 80, 3, 0, 1, 0, 2048, 7, 0, '', 0.98, 0),
(256288, 'Captain Amayla Duskveil', NULL, 9925401, 50, 50, 80, 3, 0, 1, 0, 2048, 7, 0, '', 1, 0),
(256298, 'Lorekeeper Farnae', NULL, 9925405, 10, 10, 80, 3, 0, 1, 0, 2048, 7, 0, '', 0.98, 0),
(255171, 'Lorekeeper Thelaesa', NULL, 9925406, 32, 32, 80, 3, 0, 1, 0, 2048, 7, 0, '', 1, 0),
(255426, 'Lorekeeper Kynrela', 'Librarian', 0, 28, 28, 80, 2, 0, 1, 0, 2048, 7, 0, '', 1.072, 0),
(749267, 'Eldrin Tidecaller', NULL, 0, 50, 50, 80, 2, 0, 1, 0, 2048, 7, 0, '', 2, 0),
(255161, 'Losir', 'Ancient of Wind', 0, 55, 55, 124, 2, 0, 1, 0, 2048, 10, 0, '', 1.384, 0),
(255159, 'Servei', 'Ancient of War', 0, 55, 55, 124, 2, 0, 1, 0, 2048, 10, 0, '', 1.384, 0),
(255160, 'Arvekor', 'Ancient of the Arcane', 0, 55, 55, 124, 2, 0, 1, 0, 2048, 10, 0, '', 1.384, 0),
(254995, 'Lady Srass''Ta', 'Stormscale High Priestess', 0, 21, 21, 74, 0, 3, 8, 0, 2048, 7, 254995, '', 8, 0),
(255364, 'Slain Cultists Purified', NULL, 0, 1, 1, 35, 0, 0, 1, 33554432, 2048, 10, 0, '', 1, 128)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `rank` = VALUES(`rank`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `lootid` = VALUES(`lootid`), `AIName` = VALUES(`AIName`), `HealthModifier` = VALUES(`HealthModifier`), `flags_extra` = VALUES(`flags_extra`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (256300, 256301, 254996, 256288, 256298, 255171, 255426, 749267, 255161, 255159, 255160, 254995, 255364);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(256300, 0, 56, 1, 1, 0),
(256301, 0, 56, 1, 1, 0),
(254996, 0, 56, 1, 1, 0),
(256288, 0, 56, 1, 1, 0),
(256298, 0, 56, 1, 1, 0),
(255171, 0, 56, 1, 1, 0),
(255426, 0, 56, 1, 1, 0),
(749267, 0, 56, 1, 1, 0),
(255161, 0, 89531, 1, 1, 0),
(255159, 0, 16975, 1, 1, 0),
(255160, 0, 31898, 1, 1, 0),
(254995, 0, 29930, 1, 1, 0),
(255364, 0, 11686, 1, 1, 0);

-- Looks rebuilt from footage and screenshots (zone looks.json; Duskveil's glaive and Eldrin's pole are guesses).
DELETE FROM `creature_display_preset` WHERE (`entry`, `display_id`) IN ((256300, 56), (256301, 56), (254996, 56), (256288, 56), (256298, 56), (255171, 56), (255426, 56), (749267, 55), (749267, 56));
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(256300, 56, 4, 1, 1, 16, 0, 0, 23, 0, 0, 0, 146027, 0, 3511, 0, 152489, 154679, 0, 157131, 0, 0),
(256301, 56, 4, 1, 1, 15, 0, 3, 18, 0, 0, 145102, 0, 49652, 0, 0, 152489, 154679, 0, 157131, 0, 0),
(254996, 56, 4, 1, 1, 31, 0, 4, 18, 0, 0, 145102, 146027, 0, 3511, 0, 152489, 154679, 0, 157131, 0, 0),
(256288, 56, 4, 1, 1, 16, 0, 0, 7, 4, 0, 145102, 146027, 0, 3511, 0, 152489, 154679, 0, 157131, 0, 0),
(256298, 56, 4, 1, 1, 15, 0, 0, 24, 0, 0, 0, 0, 147062, 0, 165901, 25741, 0, 140539, 0, 0, 0),
(255171, 56, 4, 1, 1, 16, 0, 11, 1, 0, 0, 0, 0, 0, 13157, 0, 0, 0, 0, 0, 0, 0),
(255426, 56, 4, 1, 1, 31, 0, 1, 8, 0, 0, 0, 0, 0, 9683, 0, 0, 0, 0, 0, 0, 0),
(749267, 56, 4, 1, 1, 3, 0, 4, 4, 3, 0, 12928, 0, 0, 6839, 6840, 6841, 6842, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (256288, 749267);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(256288, 1, 5598, 0, 0, 0),
(749267, 1, 6256, 0, 0, 0);

-- Stormscale Plans: 100% (Exiles), looted by every group member (video 6:22:30-39); quest-only per QC questItem1.
DELETE FROM `creature_loot_template` WHERE `Entry` = 254995;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(254995, 354314, 0, 100, 1, 1, 0, 1, 1, 'Lady Srass''Ta - Stormscale Plans');
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 254995;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(254995, 0, 354314, 0);

-- Spawns: SuperTrack points where they exist; Melynna and Fadrieth from frames. Orientations need an in-game check.
DELETE FROM `creature` WHERE `guid` BETWEEN 12140000 AND 12140099;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12140000, 256300, 1, 0, 0, 1, 1, 0, 6398.94, 393.205, 12.881, 6.2799, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Melynna: 2:56:26 frame, tent behind, fountain to her right; faces the camera'),
(12140001, 256301, 1, 0, 0, 1, 1, 0, 7336.16, -747.132, 17.048, 3.142, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Cylaeth: SuperTrack 21307; lies wounded'),
(12140002, 254996, 1, 0, 0, 1, 1, 0, 7334.66, -747.132, 17.048, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Fadrieth: kneels 1.5 yd beside Cylaeth (SS 004258)'),
(12140003, 256288, 1, 0, 0, 1, 1, 1, 6302.943, 499.697, 59.14, 3.5899, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Duskveil: SuperTrack 21308'),
(12140004, 256298, 1, 0, 0, 1, 1, 0, 6333.26, 463.564, 31.504, 4.54, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Farnae: SuperTrack 21305'),
(12140005, 255171, 1, 0, 0, 1, 1, 0, 6328.83, 438.05, 31.504, 1.399, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Thelaesa: SuperTrack 21329'),
(12140006, 255426, 1, 0, 0, 1, 1, 0, 10142, 2352.31, 1331.971, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Kynrela: SuperTrack 21327; faces north (SS 001233 minimap)'),
(12140007, 749267, 1, 0, 0, 1, 1, 1, 5455, 515.032, 16.984, 5.9642, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Eldrin: SuperTrack 8621; faces the sea'),
(12140008, 255161, 1, 0, 0, 1, 1, 0, 4956.41, 73.298, 53.004, 0.328, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Losir: SuperTrack 21319'),
(12140009, 255159, 1, 0, 0, 1, 1, 0, 4965.44, 124.38, 52.689, 5.512, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Servei: SuperTrack 21321'),
(12140010, 255160, 1, 0, 0, 1, 1, 0, 4952.52, 98.732, 51.493, 6.085, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Arvekor: SuperTrack 21320'),
(12140011, 254995, 1, 0, 0, 1, 1, 0, 7331.89, -928.327, 4.638, 5.426, 413, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Lady Srass''Ta: SuperTrack 8518');
DELETE FROM `creature_addon` WHERE `guid` IN (12140001, 12140002);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12140001, 0, 0, 3, 0, 0, 0, NULL),
(12140002, 0, 0, 8, 0, 0, 0, NULL);

-- Gossip: live npccache texts under fresh ids. Alanndarian leaves the menu he shares with Aleanna Edune.
DELETE FROM `npc_text` WHERE `ID` IN (9925401, 9925402, 9925403, 9925404, 9925405, 9925406);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `VerifiedBuild`) VALUES
(9925401, 'Normally, civilians would not be permitted within our tower. But with the corruption spreading through the wilds and my sisters-in-arms vanishing, we are pressed on all sides.$B$BDarkshore is no longer safe, and I do not have the numbers to face these threats alone.', 'Normally, civilians would not be permitted within our tower. But with the corruption spreading through the wilds and my sisters-in-arms vanishing, we are pressed on all sides.$B$BDarkshore is no longer safe, and I do not have the numbers to face these threats alone.', 0, 0, 100, 1, 0, 0),
(9925402, 'Our sentinels have reported sightings of naga lurking the northern regions of Darkshore, $r.$B$BAuberdine is awaiting reinforcements, yet there is no telling when they will arrive. Should you wish to aid the moon mother in cleansing evil from these lands, seek out our enemies far to the north.', 'Our sentinels have reported sightings of naga lurking the northern regions of Darkshore, $r.$B$BAuberdine is awaiting reinforcements, yet there is no telling when they will arrive. Should you wish to aid the moon mother in cleansing evil from these lands, seek out our enemies far to the north.', 0, 0, 1, 0, 0, 0),
(9925403, 'Damn these naga... nng... it hurts...', 'Damn these naga... nng... it hurts...', 0, 0, 1, 0, 0, 0),
(9925404, 'This is bad... this is really bad...', 'This is bad... this is really bad...', 0, 0, 0, 0, 0, 0),
(9925405, 'Apologies, I''m quite busy with a task for the Sentinels… did you need something?', 'Apologies, I''m quite busy with a task for the Sentinels… did you need something?', 0, 0, 0, 0, 0, 0),
(9925406, 'The library has become much more active now that the Sentinels are gathering information from the old ruins. We''ve imported some texts from Darnassus as well - our collection is growing larger and larger every day!$B$BAs I learn more about our ancestors, it makes me wonder about what happened to the rest of the Highborne. I know many turned away from Azshara and joined us Kal''dorei after the Sundering, such as Lorekeeper Farnae, but still - I wonder who else we might find…', 'The library has become much more active now that the Sentinels are gathering information from the old ruins. We''ve imported some texts from Darnassus as well - our collection is growing larger and larger every day!$B$BAs I learn more about our ancestors, it makes me wonder about what happened to the rest of the Highborne. I know many turned away from Azshara and joined us Kal''dorei after the Sundering, such as Lorekeeper Farnae, but still - I wonder who else we might find…', 0, 0, 1, 0, 0, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (9925401, 9925402, 9925403, 9925404, 9925405, 9925406);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(9925401, 9925401),
(9925402, 9925402),
(9925403, 9925403),
(9925404, 9925404),
(9925405, 9925405),
(9925406, 9925406);
UPDATE `creature_template` SET `gossip_menu_id` = 9925402 WHERE `entry` = 3702;

-- Say lines seen on video 6:15:51-54; what triggers them is not known, so nothing calls them yet.
DELETE FROM `creature_text` WHERE `CreatureID` IN (256301, 254996);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(256301, 0, 0, 'Nng...', 12, 0, 100, 0, 0, 0, 0, 0, 'Sentinel Cylaeth Moonblade'),
(254996, 0, 0, 'Hold on sister, just a bit longer...', 12, 0, 100, 0, 0, 0, 0, 0, 'Sentinel Fadrieth Moonblade');

-- Quests: QC questcache 2026-09-04 values; texts QC, screenshots and AscensionES (NOTES.md per field).
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `StartItem`, `Flags`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardFactionID1`, `RewardFactionValue1`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredItemId1`, `RequiredItemCount1`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `VerifiedBuild`)
VALUES
(1314, 2, 18, 15, 148, 0, 0, 0, 2, 0, 540, 0, 0, 0, 0, 0, 0, 69, 2, 'The Missing Sentinel', 'Find Sentinel Cylaeth Moonblade outside the Ruins of Mathystra.', 'Have you seen a group of Sentinels to the north?$B$BCylaeth was sent to go check on her sister, Fadrieth, ages ago but neither have returned. I''m beginning to fear the worst, Cylaeth is capable, for something to delay them both...$B$BThe Captain wishes to wait a little longer before sending a larger search party, but I want to enlist as many eyes and ears as I can. If you''re venturing along the northern road - please find her!', '', '', 0, 0, 0, 0, 0, 0, 0, 0, 'Find Sentinel Cylaeth Moonblade', '', '', 0),
(88850, 2, 18, 15, 148, 0, 0, 0, 5, 0, 630, 0, 8, 375250, 100, 1397885, 1, 69, 5, 'Cull Their Numbers', 'Thin the ranks of the naga in the Ruins of Mathystra.', 'I was supposed to check of Fadrieth... and it''s damn good thing I did too.$B$B<The Sentinel cringes in pain.>$B$BThere are naga crawling all over these ruins, I fear if I speak too loudly they might investigate and I am in no shape to defend us... not anymore.$B$BNot to mention should their eyes turn southward, if they coordinate an attack on Auberdine, we''d be helpless to repel them. Thin their numbers, and hurry, please...', '', 'Return to Sentinel Cylaeth Moonblade', 2181, 2182, 2183, 8, 6, 6, 0, 0, '', '', '', 0),
(254079, 2, 21, 13, 148, 1, 3, 0, 6, 0, 765, 0, 8, 375250, 125, 1397885, 1, 69, 6, 'Ritual Beneath the Ruins', 'Investigate the Stormscale activity at the Ruins of Mathysra', 'I was supposed to investigate these ruins, those naga are definitely up to something. But whatever is going on in those depths is more concerning than their usual schemes.$B$BI''ve seen several spellcasters going deep into the ruins, and they still haven''t come back out. Those guards are vigilant, and terrifying, if they managed to get the better of Cylaeth... I certainly don''t stand a chance.$B$BInjuries aside, I cannot fail my mission. Perhaps you will have better luck figuring out what they''re doing down there - just please, don''t get hurt.', '', 'Return to Sentinel Fadrieth Moonblade', 0, 0, 0, 0, 0, 0, 354314, 1, '', '', '', 0),
(255076, 2, 19, 16, 148, 0, 0, 0, 5, 0, 630, 0, 8, 375250, 100, 1397885, 1, 69, 5, 'Unfriendly Adversaries', 'Defeat Blackwood Ursas and Blackwood Warriors for Serevei.', 'The furbolgs of the Blackwood tribe have been corrupted. It is a great tragedy, but that tragedy does not make them any less a threat.$B$BThough the others hope to find a cure, they offer no solution, and we cannot leave them unchecked simply out of pity. I would ask you to strike down the strongest amongst them. It is the only way.', '', 'Return to Servei in the Grove of the Ancients.', 2168, 2170, 0, 4, 8, 0, 0, 0, '', '', '', 0),
(255077, 2, 19, 16, 148, 0, 0, 0, 5, 0, 630, 355117, 8, 375250, 100, 1397885, 1, 69, 5, 'The Taint of Darkshore', 'Purify slain Twight Hammer cultists using the Pure Shard of Arvekor.', 'You do not look upon me with fear, as others do. Perhaps, then, you would be willing to aid me.$B$BThe kind of power they should truly fear has long been buried to the south, but now it has servants who seek to unearth it. They too are a blight upon the land.$B$BNature alone cannot resist it, and even if they die, it will continue to fester.$B$BBut I know how to tear it apart. Take this, a pure shard of my power, and drive it into the corpses of those servants. It will stymie their corruption, if only a little.', '', 'Return to Arvekor in the Grove of the Ancients.', 255364, 0, 0, 10, 0, 0, 355117, 1, 'Slain Cultists Purified', '', '', 0),
(500009, 2, -1, 10, 148, 0, 0, 500008, 3, 500, 450, 0, 8, 375250, 95, 1397884, 1, 47, 5, 'Old Friends, Fishy Waters', 'Gubber Blump has asked you to travel south to Moonrest Sanctuary and check on his old fishing companion, Eldrin Tidecaller.', 'Say, $N... you look like you have still got your sea legs, and that is lucky, because I got a friend in a real salt slick mess.$B$BUsed to fish these shores with a fella named Eldrin Tidecaller. Real calm sort. Knew the fish by name, talked to the waves like they talked back. He set off to Moonrest Sanctuary a while back to find some quiet waters, but I just got a message carved into a driftwood plank floatin'' near shore. Said only three things: Frenzies. Greymist. Help.$B$BNow, I know Eldrin is not the panicky type, so if he is sendin'' cryptic driftwood messages, things are serious.$B$BHead south to the Moonrest coast and find him, would ya? If he is tangled in murlocs or bait for a frenzy, he is gonna need someone with a sharp blade and sharper reflexes.', '', 'Find Eldrin Tidecaller at Moonrest Sanctuary.', 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', 0),
(500008, 2, 14, 10, 148, 0, 0, 0, 5, 0, 450, 0, 8, 375250, 100, 1397885, 1, 47, 5, 'Blood in the Brine', 'Slay the local murlocs and frenzied sea creatures that have turned the waters deadly.', 'The sea has been restless lately, $C. Fish vanish, the tides churn, and something dark stirs in the kelp.$B$BI came here to fish in peace, not to watch the coast get torn apart by scales and teeth.$B$BThe Greymist murlocs have overrun the cove, poisoning the waters and dragging nets across the seabed. Their Seers chant vile things to the surf, and their Netters have taken to hauling in anything that moves. As if that were not enough, the shoreline teems with Coastal Frenzies, mindless, razor finned beasts drawn by the scent of blood and magic.$B$BCut down the creatures defiling this place and help restore the stillness of the tide.', '', 'Return to Eldrin Tidecaller at the Moonrest Sanctuary in Darkshore.', 2174, 2203, 2204, 2, 4, 2, 0, 0, '', '', '', 0),
(255097, 2, -1, 10, 148, 0, 0, 255098, 2, 0, 90, 355135, 0, 0, 0, 0, 0, 69, 2, 'A Book Exchange', 'Bring Thelaesa''s Book to Caylais Moonfeather the hippogryph master.', 'There seems to have been a bit of a mistake. One of these new books I imported from Darnassus is a copy of a text I already had.$B$BNormally I''d take it back myself, but with the Sentinels coming by so much recently, I don''t feel I can leave Farnae on her own right now.$B$BWould you be able to take the book back for me? I got it from Kynrela, she''s usually at her library in the Craftsmen Terrace.', '', '', 0, 0, 0, 0, 0, 0, 355135, 1, '', '', '', 0),
(255098, 2, 10, 10, 148, 0, 0, 255099, 3, 175, 180, 355135, 0, 0, 0, 0, 0, 69, 3, 'Continue to Darnassus', 'Buy a hippogryph ride from the hippogryph master Caylais Moonfeather, then bring Thelaesa''s Book to Lorekeeper Kynrela, in the Craftsmen Terrace of Darnassus.', 'For a small fee, you can take a hippogryph to Darnassus, so you can deliver Thelaesa''s book to Kynrela. You won''t get there faster any other way.$B$BIf that sounds acceptable, then just speak to me again when you''re ready for the ride. I''ll charge you a little, but trust me; it''ll be worth it!', '', '', 0, 0, 0, 0, 0, 0, 355135, 1, '', '', '', 0),
(255099, 2, 10, 10, 148, 0, 0, 0, 2, 0, 90, 355136, 0, 0, 0, 0, 0, 69, 2, 'Vesprystus', 'Bring Kynrela''s Book to Vesprystus the hippogryph master.', 'I''d hate to send you back empty handed.$B$BI got an extra copy of Aftermath of the Second War in recently. Since people usually end up just reading it here in the library, it''s just been collecting dust.$B$BWhy don''t you bring it back to Thelaesa? Consider it a favor for sending the other book back to me.$B$BYou should go talk to Vesprystus, in Rut''theran Village. Since you''ve already met Caylais, he''ll let you take a hippogryph back to her stop in Auberdine.', '', '', 0, 0, 0, 0, 0, 0, 355136, 1, '', '', '', 0),
(255100, 2, 10, 10, 148, 0, 0, 0, 6, 350, 495, 355136, 0, 0, 0, 0, 0, 69, 6, 'Return to Thelaesa', 'Buy a hippogryph ride to Auberdine from the hippogryph master Vesprystus, then take Kynrela''s Book to Lorekeeper Thelaesa at Auberdine.', 'The hippogrpyh master in Auberdine is Caylais Moonfeather. If you''ve spoken to her before, then you can take one of my hippogrphs to her.$B$BThat''s a good lesson to know: hippogrpyhs are always trained to fly to their capital city, but they''ll only take you to a remote hippogrpyh master after you''ve already been there.$B$BYou''ve already been to Caylais, so just speak with me again when you''re ready to take a hippogrpyh to Auberdine. Once there, you can deliver Kynrela''s book to Thelaesa.', '', '', 0, 0, 0, 0, 0, 0, 355136, 1, '', '', '', 0)
ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`), `MinLevel` = VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`), `QuestInfoID` = VALUES(`QuestInfoID`), `SuggestedGroupNum` = VALUES(`SuggestedGroupNum`), `RewardNextQuest` = VALUES(`RewardNextQuest`), `RewardXPDifficulty` = VALUES(`RewardXPDifficulty`), `RewardMoney` = VALUES(`RewardMoney`), `RewardMoneyDifficulty` = VALUES(`RewardMoneyDifficulty`), `StartItem` = VALUES(`StartItem`), `Flags` = VALUES(`Flags`), `RewardItem1` = VALUES(`RewardItem1`), `RewardAmount1` = VALUES(`RewardAmount1`), `RewardItem2` = VALUES(`RewardItem2`), `RewardAmount2` = VALUES(`RewardAmount2`), `RewardFactionID1` = VALUES(`RewardFactionID1`), `RewardFactionValue1` = VALUES(`RewardFactionValue1`), `LogTitle` = VALUES(`LogTitle`), `LogDescription` = VALUES(`LogDescription`), `QuestDescription` = VALUES(`QuestDescription`), `AreaDescription` = VALUES(`AreaDescription`), `QuestCompletionLog` = VALUES(`QuestCompletionLog`), `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGo2` = VALUES(`RequiredNpcOrGo2`), `RequiredNpcOrGo3` = VALUES(`RequiredNpcOrGo3`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`), `RequiredNpcOrGoCount2` = VALUES(`RequiredNpcOrGoCount2`), `RequiredNpcOrGoCount3` = VALUES(`RequiredNpcOrGoCount3`), `RequiredItemId1` = VALUES(`RequiredItemId1`), `RequiredItemCount1` = VALUES(`RequiredItemCount1`), `ObjectiveText1` = VALUES(`ObjectiveText1`), `ObjectiveText2` = VALUES(`ObjectiveText2`), `ObjectiveText3` = VALUES(`ObjectiveText3`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `quest_template_addon` WHERE `ID` IN (1314, 88850, 254079, 255076, 255077, 500009, 500008, 255097, 255098, 255099, 255100);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(1314, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(88850, 0, 0, 0, 1314, 0, 0, 0, 0, 0),
(254079, 0, 0, 0, 1314, 0, 0, 0, 0, 0),
(255076, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(255077, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(500009, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(500008, 0, 0, 0, 500009, 0, 0, 0, 0, 0),
(255097, 0, 0, 0, 0, 0, 0, 0, 1, 0),
(255098, 0, 0, 0, 255097, 0, 0, 0, 1, 0),
(255099, 0, 0, 0, 255098, 0, 0, 0, 1, 0),
(255100, 0, 0, 0, 255099, 0, 0, 0, 1, 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (1314, 88850, 254079, 255076, 255077, 500009, 500008, 255097, 255098, 255099, 255100);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(88850, 0, 0, 'Are they still nearby...?', 0),
(254079, 0, 0, 'Did you make it into the ruins? What did you find down there, and more importantly… are we in danger?', 0),
(255076, 0, 0, 'The power of the arcane is, in truth, the power of order, and I only wish to see the order of these lands preserved.', 0),
(255077, 0, 0, 'We cannot ignore an enemy because it was once our friend. Even if it pains us, we must take action if we are to survive.', 0),
(500008, 0, 0, 'The tides are still rough, $C. Did you find the source of the trouble, or are the Greymist still churning the coast? I need to know if this shoreline has a future.', 0),
(255097, 0, 0, 'You look like you''re in a hurry. Well, then you came to the right place!', 0),
(255098, 0, 0, 'Hello. Are you looking for me?', 0),
(255099, 0, 0, 'Going somewhere? You should think about taking one of my hippogrpyhs.', 0),
(255100, 0, 0, 'You''re back already? Did Kynrela take the book?', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (1314, 88850, 254079, 255076, 255077, 500009, 500008, 255097, 255098, 255099, 255100);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(1314, 0, 0, 0, 0, 0, 0, 0, 0, 'Melynna sent you...?$B$B<Cylaeth cringes in pain.>$B$BWell... praise Elune she did. I dare not send little Fadrieth in there, not after seeing what these naga can do.$B$BBut you... perhaps you can help.', 0),
(88850, 0, 0, 0, 0, 0, 0, 0, 0, 'Thank you.$B$B<The Sentinel smiles through bloodied teeth.>$B$BI feel better already....', 0),
(254079, 0, 0, 0, 0, 0, 0, 0, 0, 'This looks to be plans for a ritual of some kind...$B$BAnd a powerful one as well from the looks of this, with how many spellcasters have gathered here... This isn''t good.$B$BThank Elune you got here when you did, we must inform the Captain and get a larger party here immediately!', 0),
(255076, 0, 0, 0, 0, 0, 0, 0, 0, 'In time, I hope, the children of the moon will see that it was not the arcane, but those who wielded it, which brought about the tragedy of their past.$B$BBut even if they do not, I am glad these lands are now a bit safer.', 0),
(255077, 0, 0, 0, 0, 0, 0, 0, 0, 'Please, do not assume I am heartless. It is only because I care for this land that I cannot allow danger to go unchecked.$B$BThe rest of their tribe still remains, though weakened. I will leave that for now. Perhaps the others will still find their solution they search for.', 0),
(500009, 0, 0, 0, 0, 0, 0, 0, 0, 'So Gubber sent you? Hmph… always had a good sense for tides and trouble. Glad he did. You came just in time.', 0),
(500008, 0, 0, 0, 0, 0, 0, 0, 0, 'You have given the sea a moment of peace, $C. The fish may return, and the tide may settle, for now. You have done more than just slay beasts… you have helped mend the bond between land and sea.', 0),
(255097, 0, 0, 0, 0, 0, 0, 0, 0, 'You have to get this book to Darnassus? That''s not a problem, you can take one of my hippogryphs!', 0),
(255098, 0, 0, 0, 0, 0, 0, 0, 0, 'You have a duplicate book from Thelaesa? Alright, let me see.$B$BHer library is quite well stocked these days, so I can''t say I''m surprised, but this one actually made it into the shipment by mistake anyways, so it''s just as well.', 0),
(255099, 0, 0, 0, 0, 0, 0, 0, 0, 'You''re taking a book to Auberdine? Have you been to Auberdine before? If so, then it''s no problem, my friend. I have plenty of hippogrphs trained to fly that route!', 0),
(255100, 0, 0, 0, 0, 0, 0, 0, 0, 'She sent another book with you in return?$B$BShe''s always been very thoughtful. I have a good collection of tomes relating to our history now, but anything beyond our own people is a bit limited, and now that we''ve joined the Alliance, it would do us all well to learn more about our new allies. I''d be happy to add this to the shelves.', 0);

DELETE FROM `creature_queststarter` WHERE `quest` IN (1314, 88850, 254079, 255076, 255077, 500009, 500008, 255097, 255098, 255099, 255100);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(256300, 1314),
(256301, 88850),
(254996, 254079),
(255159, 255076),
(255160, 255077),
(10216, 500009),
(749267, 500008),
(255171, 255097),
(3841, 255098),
(255426, 255099),
(3838, 255100);
DELETE FROM `creature_questender` WHERE `quest` IN (1314, 88850, 254079, 255076, 255077, 500009, 500008, 255097, 255098, 255099, 255100);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(256301, 1314),
(256301, 88850),
(254996, 254079),
(255159, 255076),
(255160, 255077),
(749267, 500009),
(749267, 500008),
(3841, 255097),
(255426, 255098),
(3838, 255099),
(255171, 255100);

-- The Taint of Darkshore: the Pure Shard (spell 355624, dead enemy target) purifies a slain Twilight Disciple or Thug
-- once per corpse.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 355624;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 355624, 0, 0, 31, 1, 3, 2338, 0, 0, 0, 0, '', 'Purify Cultist - target is a Twilight Disciple'),
(17, 0, 355624, 0, 0, 36, 1, 0, 0, 0, 1, 0, 0, '', 'Purify Cultist - target is dead'),
(17, 0, 355624, 0, 1, 31, 1, 3, 2339, 0, 0, 0, 0, '', 'Purify Cultist - target is a Twilight Thug'),
(17, 0, 355624, 0, 1, 36, 1, 0, 0, 0, 1, 0, 0, '', 'Purify Cultist - target is dead');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (2338, 2339) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2338, 0, 0, 0, 2, 0, 100, 1, 40, 80, 0, 0, 0, 0, 11, 2054, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Disciple - Between 40-80% Health - Cast ''2054'' (No Repeat)'),
(2338, 0, 1, 0, 2, 0, 100, 1, 5, 20, 0, 0, 0, 0, 11, 6074, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Disciple - Between 5-20% Health - Cast ''6074'' (No Repeat)'),
(2338, 0, 2, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Disciple - On Aggro - Talk 0'),
(2338, 0, 3, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Disciple - On Death - Talk 1'),
(2338, 0, 4, 0, 8, 0, 100, 1, 355624, 0, 0, 0, 0, 0, 33, 255364, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Disciple - On Spellhit ''Purify Cultist'' - Quest Credit ''Slain Cultists Purified'' (No Repeat)'),
(2339, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 7165, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thug - On Aggro - Cast ''7165'''),
(2339, 0, 1, 0, 0, 0, 100, 1, 6500, 10000, 0, 0, 0, 0, 11, 5242, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thug - In Combat - Cast ''5242'' (No Repeat)'),
(2339, 0, 2, 0, 2, 0, 100, 1, 20, 40, 0, 0, 0, 0, 11, 6713, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thug - Between 20-40% Health - Cast ''6713'' (No Repeat)'),
(2339, 0, 3, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thug - On Aggro - Talk 0'),
(2339, 0, 4, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thug - On Death - Talk 1'),
(2339, 0, 5, 0, 8, 0, 100, 1, 355624, 0, 0, 0, 0, 0, 33, 255364, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Thug - On Spellhit ''Purify Cultist'' - Quest Credit ''Slain Cultists Purified'' (No Repeat)');

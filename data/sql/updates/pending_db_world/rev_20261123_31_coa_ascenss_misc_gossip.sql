-- AscenSS single-NPC dialogue: live gossip and quest text from the July 2026 screenshots (AscenSS folder)
-- and the realm client cache (wdb_npccache), with the Exiles DB export of 2026-09-13 for clipped text.

-- Sally Vernal greets players (frame 072326-112808; wdb_npccache 39).
DELETE FROM `npc_text` WHERE `ID` = 39;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `VerifiedBuild`) VALUES
(39, 'Are you waiting too? Sermons don''t start til midday but I simply can’t help myself from arriving early.$B$BThe Defias are still at large and I have a little one on the way. I need to know that the Light will protect us and this nightmare will be all over soon…!', 'Are you waiting too? Sermons don''t start til midday but I simply can’t help myself from arriving early.$B$BThe Defias are still at large and I have a little one on the way. I need to know that the Light will protect us and this nightmare will be all over soon…!', 0, 0, 1, 0, 0, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` = 39;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(39, 39);

UPDATE `creature_template` SET `gossip_menu_id` = 39, `npcflag` = `npcflag` | 1 WHERE `entry` = 776782;

-- Lightspeaker Shaylan's own greeting and "Train me." option (frames 073126-195103/195109/195120; wdb_npccache 40070).
-- The class gates and the refusal 387564 are those of the shared Sun Cleric menu 930027.
DELETE FROM `npc_text` WHERE `ID` = 40070;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `VerifiedBuild`) VALUES
(40070, 'I never thought I''d be siding with the undead, after all they did to us. I''ll never forget the Sunwell...but I suppose they hate the Scourge as much as we do.', 'I never thought I''d be siding with the undead, after all they did to us. I''ll never forget the Sunwell...but I suppose they hate the Scourge as much as we do.', 0, 0, 1, 1, 1, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` = 40070;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(40070, 40070),
(40070, 387564);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 40070;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`) VALUES
(40070, 0, 3, 'Train me.', 0, 5, 16, 0, 0, 0, 0, '', 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` = 40070;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 40070, 40070, 0, 0, 15, 0, 67108864, 0, 0, 0, 0, 0, '', 'Lightspeaker Shaylan - Show gossip text if player is a Sun Cleric'),
(14, 40070, 387564, 0, 0, 15, 0, 67108864, 0, 0, 1, 0, 0, '', 'Lightspeaker Shaylan - Show gossip text if player is not a Sun Cleric'),
(15, 40070, 0, 0, 0, 15, 0, 67108864, 0, 0, 0, 0, 0, '', 'Lightspeaker Shaylan - Show gossip option if player is a Sun Cleric'),
(15, 40070, 0, 0, 10, 15, 0, 512, 0, 0, 0, 0, 0, '', 'Wildcard Hero: training option at every class trainer');

UPDATE `creature_template` SET `gossip_menu_id` = 40070 WHERE `entry` = 650327;

-- Alenna Whisperbough's Stay a While option text (frame 072326-235056); its action and conditions are unchanged.
UPDATE `gossip_menu_option` SET `OptionText` = '|cFF0000FF(Quest)|rI meant no intrusion. Who are you?' WHERE `MenuID` = 85162 AND `OptionID` = 0;

-- Path to Ascension: Specialization II offer text (Beginner's Book of Ascension, frames 070926-073056/073058;
-- the clipped first line is from the Exiles export quest 580171 details).
UPDATE `quest_template` SET `QuestDescription` = 'Tome of Specialization II will allow you to roll a completely new build on your same character, while still being able to simultaneously switch between the two.$B$BYou can purchase a Tome of Specialization for Gold off the Auction House, Donation Points or Honor Points by visiting any Honor Commendation Master.$B$BOnce you used the Tome of Specialization II, you can then switch from your specialization by three different ways:$B$B - Clicking the Spell in the General Tab of your spellbook called "Specialization II"$B - Going into the Character Advancement (N keybind) $B - Typing: "/cs #" short for change specialiation, so to switch to specialization II you would type "/cs 2".' WHERE `ID` = 580171;

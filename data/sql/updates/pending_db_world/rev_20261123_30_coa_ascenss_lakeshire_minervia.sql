-- Lakeshire and the Minervia chain as AscenSS screenshots (2026-07-10..13) and videos uGwvq2njrR0 (2025-10-08),
-- y03LWvmfnXM (2026-08-01) show them. New gossip menus and texts use ids 25406700-25406706.

-- Completion texts: frames 071326-101433 (254067), 071326-112658..112742 (254069), 071026-063516 (1660082)
-- and 071326-095625 (255111).
DELETE FROM `quest_offer_reward` WHERE `ID` IN (254067,254069,1660082,255111);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
  `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(254067, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Minervia is it? I usually only hear that name from my daughter.$B$BSolomon seems to have forgotten a bit, my daughter went missing in the attack, yes, we did all fear the worst. She showed up a couple weeks later though, perfectly healthy, raving about how Minervia saved her life.$B$BLittle Alex is off studying at the tower down the road now, if you run into her, tell her I love her, will you?', 0),
(254069, 0, 0, 0, 0, 0, 0, 0, 0, 'It''s beautiful! This is certainly the same staff she held that day.$B$BI...I see. I suppose a part of me always knew. About being related to her, that is, I can''t say I would have guessed on my own that she entered the leylines to change history.$B$B...For me...$B$BI think I need to take some time to think about all this, a lot of time probably, and a visit to Lakeshire. I''ll be fine though, don''t worry, you''ve done a lot. Thank you.$B$BI''ll keep studying here, I think it''s what she would have wanted. Maybe I''ll even find a way to free her, one day.', 0),
(1660082, 0, 0, 0, 0, 0, 0, 0, 0, 'Why?$B$B<The ghost whimpers, as if he were still being beaten. Despite the hush now filling the inquisitorial dungeon, his agony has not lessened in your absence—if anything, the opposite.>$B$BHundreds. There are hundreds of us down here, packed like stable animals. What have we done to deserve this?$B$BOh, Mother...', 0),
(255111, 0, 0, 0, 0, 0, 0, 0, 0, 'That reckless idiot Idelia is crawling back to us for help, is she?$B$BOh? She didn''t even feel the need to explain why she sent you to talk to us instead of going up here herself? Isn''t that rich.', 0);

-- Gossip texts: Luca Tyndall (071326-095144, video y03LWvmfnXM 04:34), Magistrate Solomon's second page
-- (071326-101359), the Eye of Ilgalar's vision (071326-105920), the Gravestone (071326-111420, uGwvq2njrR0 00:09)
-- and Archmage Minervia's four pages (071326-111610..111624, uGwvq2njrR0 01:02-01:13).
DELETE FROM `npc_text` WHERE `ID` IN (60081,25406700,25406701,25406702,25406703,25406704,25406705,25406706);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(60081, 'I got all my recipes from Miss. Boughman over northside. She makes the most delicious stew in Lakeshire, but mine never seems to come out the same.$B$BThere has to be a secret ingredient in her special seasoning blend she isn''t sharing! I''ve tried asking, but she just gets mad and kicks me out.$B$B<Luca sighs>$B$BOne day I''ll find out what it is...', 'I got all my recipes from Miss. Boughman over northside. She makes the most delicious stew in Lakeshire, but mine never seems to come out the same.$B$BThere has to be a secret ingredient in her special seasoning blend she isn''t sharing! I''ve tried asking, but she just gets mad and kicks me out.$B$B<Luca sighs>$B$BOne day I''ll find out what it is...', 1),
(25406700, 'Saved it from that attack at least, now if only she didn''t up and disappear not long after we''d all be a lot better off around here.$B$BThere was a little girl who died in the attack, Minervia seemed to blame herself from what I''ve heard. Maybe that hit her hard enough to make her leave, I couldn''t tell you what mages think, I can''t get too wrapped up in our losses when everyone else''s lives are still at stake. I doubt the type who fancy themselves heroes can think that way though.$B$BThe girl''s father works as the local barkeep now, why don''t you go talk to him?', 'Saved it from that attack at least, now if only she didn''t up and disappear not long after we''d all be a lot better off around here.$B$BThere was a little girl who died in the attack, Minervia seemed to blame herself from what I''ve heard. Maybe that hit her hard enough to make her leave, I couldn''t tell you what mages think, I can''t get too wrapped up in our losses when everyone else''s lives are still at stake. I doubt the type who fancy themselves heroes can think that way though.$B$BThe girl''s father works as the local barkeep now, why don''t you go talk to him?', 1),
(25406701, '<The orb turns its gaze, and for a moment you see fragments of leylines across all of Azeroth. The spell finally settles back in Redridge, a quiet grave under a tree near Lakeshire. The outline of an elderly woman stands beside it.>', '<The orb turns its gaze, and for a moment you see fragments of leylines across all of Azeroth. The spell finally settles back in Redridge, a quiet grave under a tree near Lakeshire. The outline of an elderly woman stands beside it.>', 1),
(25406702, 'Alexandria Rowan$B   598 - 607', 'Alexandria Rowan$B   598 - 607', 1),
(25406703, 'Well met, $N.$B$BYou''ve been looking for me, no?', 'Well met, $N.$B$BYou''ve been looking for me, no?', 1),
(25406704, 'I know many things these days. I am the one you seek, the woman once called Archmage Minervia.$B$BBut let us not waste time on pleasantries, the time that I can appear even in this place is brief. If you wish for my tale, then will you let me tell it?', 'I know many things these days. I am the one you seek, the woman once called Archmage Minervia.$B$BBut let us not waste time on pleasantries, the time that I can appear even in this place is brief. If you wish for my tale, then will you let me tell it?', 1),
(25406705, 'I spent far too little time with my son, Daniels, and later with my granddaughter, Alexandria. In that time, I believed it safer to keep them away from me, that my past mistakes could not reach them as well. I will not ask for forgiveness, but please believe me that my reasons for leaving was out of love for Daniels, and later Alex, not for lack of it.$B$BWhen I caught news of the attack, I thought I might finally take a step towards making amends for my past. I was powerful, but even so, Alex was just a fragile child then, and so she burned to ash before I could finish my spell to save her.', 'I spent far too little time with my son, Daniels, and later with my granddaughter, Alexandria. In that time, I believed it safer to keep them away from me, that my past mistakes could not reach them as well. I will not ask for forgiveness, but please believe me that my reasons for leaving was out of love for Daniels, and later Alex, not for lack of it.$B$BWhen I caught news of the attack, I thought I might finally take a step towards making amends for my past. I was powerful, but even so, Alex was just a fragile child then, and so she burned to ash before I could finish my spell to save her.', 1),
(25406706, 'I never said I did not save her, only that I watched her die that day.$B$BThe leylines spread across all time and space of Azeroth. I had studied them first under Ilgalar''s teachings, and later on my own terms. If my will was infused into the leylines, I could reach across time and pull my granddaughter from the moment of her death.$B$BIt would only be an instant before they correct themselves and I lose that control, but a mere instant was all I needed. Of course, I can never return to Azeroth, not truly. To appear for a time in a place where the leylines converge is the best I can achieve.$B$BStill, while this chance persists, I would make one last request.$B$BMy staff that I used in the spell has also fallen into the leylines, but it remains intact in some form even so, and I believe I can give it to you. Please take it to Alex, besides her life, this is the final gift I can give her.', 'I never said I did not save her, only that I watched her die that day.$B$BThe leylines spread across all time and space of Azeroth. I had studied them first under Ilgalar''s teachings, and later on my own terms. If my will was infused into the leylines, I could reach across time and pull my granddaughter from the moment of her death.$B$BIt would only be an instant before they correct themselves and I lose that control, but a mere instant was all I needed. Of course, I can never return to Azeroth, not truly. To appear for a time in a place where the leylines converge is the best I can achieve.$B$BStill, while this chance persists, I would make one last request.$B$BMy staff that I used in the spell has also fallen into the leylines, but it remains intact in some form even so, and I believe I can give it to you. Please take it to Alex, besides her life, this is the final gift I can give her.', 1);

-- The Eye keeps its cached hum text and shows the vision while Minervia's Past is in the log (071326-105920).
DELETE FROM `gossip_menu` WHERE (`MenuID` = 60064 AND `TextID` = 25406701) OR (`MenuID` = 60071 AND `TextID` = 25406702)
  OR `MenuID` IN (25406700,25406703,25406704,25406705,25406706);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(60064, 25406701),
(60071, 25406702),
(25406700, 25406700),
(25406703, 25406703),
(25406704, 25406704),
(25406705, 25406705),
(25406706, 25406706);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 14 AND `SourceGroup` = 60064 AND `SourceEntry` = 25406701;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 60064, 25406701, 0, 0, 47, 0, 254068, 10, 0, 0, 0, 0, '', 'Eye of Ilgalar - vision text while ''Minervia''s Past'' is incomplete or complete');

-- Options: Solomon's question opens his second page (071326-101359); the Gravestone and Minervia options are the
-- screenshot and video ones.
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (60071,60079,25406700,25406703,25406704,25406705,25406706);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
  `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`,
  `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(60071, 0, 0, 'But Alexandria Rowan is alive...', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(60079, 0, 0, 'I''m looking into an Archmage Minervia, supposedly she''d saved this town some years back?', 0, 1, 1, 25406700, 0, 0, 0, '', 0, 0),
(25406700, 0, 0, 'Thank you, I''ll see if he knows anything.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(25406703, 0, 0, 'How do you know my name?', 0, 1, 1, 25406704, 0, 0, 0, '', 0, 0),
(25406704, 0, 0, 'Yes, please do.', 0, 1, 1, 25406705, 0, 0, 0, '', 0, 0),
(25406705, 0, 0, 'But she''s alive! I met her, she''s the one who asked me to look for you, and she told me you were the one to save her.', 0, 1, 1, 25406706, 0, 0, 0, '', 0, 0),
(25406706, 0, 0, 'Very well. I''ll bring it to her.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);

UPDATE `creature_template` SET `npcflag` = 1, `gossip_menu_id` = 25406703, `AIName` = 'SmartAI' WHERE `entry` = 254971;

-- Credits: Solomon's objective is still 0/1 on his second page (071326-101359), so it moves to its option. The
-- staff and the Minervia's Fate credit come after Minervia's last option, not at the grave (071326-111624 shows
-- 0/1 on her last page; uGwvq2njrR0 01:14 shows both objectives 1/1 after it).
DELETE FROM `smart_scripts` WHERE (`entryorguid` IN (344,254971) AND `source_type` = 0)
  OR (`entryorguid` = 254684 AND `source_type` = 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
  `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
  `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(344, 0, 0, 1, 62, 0, 100, 0, 25406700, 0, 0, 0, 0, 0, 33, 344, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Magistrate Solomon - On Gossip Option 0 Selected - Quest Credit ''Minervia''s Legacy'''),
(344, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Magistrate Solomon - On Link - Close Gossip'),
(254684, 1, 0, 1, 62, 0, 100, 0, 60071, 0, 0, 0, 0, 0, 12, 254971, 3, 60000, 0, 0, 0, 8, 0, 0, 0, 0, -9103.0, -2410.0, 120.21, 3.9, 'Gravestone - On Gossip Option 0 Selected - Summon Creature ''Archmage Minervia'''),
(254684, 1, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gravestone - On Link - Close Gossip'),
(254971, 0, 0, 1, 62, 0, 100, 0, 25406706, 0, 0, 0, 0, 0, 56, 354659, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Minervia - On Gossip Option 0 Selected - Add Item ''Archmage Minervia''s Staff'''),
(254971, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 254971, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Minervia - On Link - Quest Credit ''Minervia''s Fate'''),
(254971, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Archmage Minervia - On Link - Close Gossip');

-- Minervia's last option carries the Gravestone's gate: Minervia's Fate taken and no staff yet.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 25406706 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 25406706, 0, 0, 0, 9, 0, 254069, 0, 0, 0, 0, 0, '', 'Minervia - final option needs Minervia''s Fate taken'),
(15, 25406706, 0, 0, 0, 2, 0, 354659, 1, 1, 1, 0, 0, '', 'Minervia - final option needs no staff yet');

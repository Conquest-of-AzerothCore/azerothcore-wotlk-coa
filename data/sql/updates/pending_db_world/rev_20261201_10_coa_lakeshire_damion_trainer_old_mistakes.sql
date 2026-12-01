-- Damion Tyndall (255201) is a Tailoring Trainer in the realm creature cache, but rev_20261010_98 gave him no trainer.
-- He trains the stock tailoring list (trainer 74) like Eldrin and the other tailors. His greeting is not known, so he
-- opens the trainer window directly (npcflag 80, as Paxton Ganter does for fishing).
UPDATE `creature_template` SET `npcflag` = 80 WHERE `entry` = 255201;
DELETE FROM `creature_default_trainer` WHERE `CreatureId` = 255201;
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(255201, 74);

-- Old Mistakes (255112) turn-in text: the realm English column of HideXs/AscensionES data/Quests.lua (fetched
-- 2026-09-23). The quest only asks to return to Lady Idelia Solomon, so it has no progress text.
DELETE FROM `quest_offer_reward` WHERE `ID` = 255112;
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
  `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(255112, 0, 0, 0, 0, 0, 0, 0, 0, 'Enchanting and spell tracking, but no direct reinforcement? Very well, it''s better than I would have gotten. I''ll let the guards on standby here know to make a trip to the tower as soon as they can.$B$B...I suppose I do owe you an explanation. I was an aspiring mage in my youth; a bit too aspiring, I suppose. I was eager to prove myself, and started delving into spells beyond my means. The first couple were reasonable enough, but eventually it caught up to me, and the rest of the tower around me.$B$BIt was honestly a miracle I survived. Of course, the backlash burned out my ability to use magic, not that I had any future left as an apprentice there regardless, so perhaps it''s just as well I couldn''t turn to some other path.$B$BIt all worked out in the end. I wouldn''t have met my husband otherwise, or have my grandkids.', 0);

-- rev_20261010_98 stored the paragraph breaks of these Redridge quest texts as four spaces, so the client showed one
-- block of text. Each run sits exactly where the realm English text (HideXs/AscensionES) breaks its paragraphs.
UPDATE `quest_template` SET `QuestDescription` = REPLACE(`QuestDescription`, '    ', '$B$B')
WHERE `ID` IN (254067, 254068, 254069, 254070, 254071, 255111, 255112, 255113, 255114, 255116, 255117);

-- Missing progress and turn-in texts of the Redridge restore, from the same realm English column of HideXs/AscensionES.
DELETE FROM `quest_request_items` WHERE `ID` IN (254069, 255113, 255114, 255117);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(254069, 0, 0, 'Have you found anything yet?', 0),
(255113, 0, 0, 'Gnolls are good hunters, that''s the only good thing I can say about them. Hopefully they have some fresh meat laying around.', 0),
(255114, 0, 0, 'The Chalice of Tyrenel has sat in this chapel for generations. We cannot allow it to be lost.', 0),
(255117, 0, 0, 'You best find a good amount, who knows how many more I''ll need before the attacks stop.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (255113, 255114, 255116, 255117);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
  `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(255113, 0, 0, 0, 0, 0, 0, 0, 0, 'That''s what the gnolls...eat?$B$BLet''s see, this is...tarantula, I''m pretty sure. Lovely.$B$BI see some boar in here at least. Maybe I can figure out a way to make the rest of this palatable for us humans. It''s better than starving, so thanks.', 0),
(255114, 0, 0, 0, 0, 0, 0, 0, 0, 'It is still intact! You are truly blessed by the Light!$B$BI shall ensure it is safe here from now on. It should never have been stolen, but I...ah, that is not important.$B$BIn the Light''s name, I thank you, good traveler.', 0),
(255116, 0, 0, 0, 0, 0, 0, 0, 0, 'It''s nice to hear some good news for once.$B$BAlther''s Mill won''t be an easy position to hold, being close to Stonewatch and all, but I''m sure my husband would rather not stay entirely on the defensive.', 0),
(255117, 0, 0, 0, 0, 0, 0, 0, 0, 'Not bad. These are good planks, you have a fine eye.$B$BMaybe they really will manage to take the mill back, but this should be enough for now at least.', 0);

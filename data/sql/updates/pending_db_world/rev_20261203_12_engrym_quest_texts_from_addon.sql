-- #13780 #13782 Engrym (164472) showed empty progress and turn-in windows for A Friend in Hell (175186), Ashenshade
-- (175187) and Ketheric, the Cruel (175188): no world database, live export, SUB, AscensionDB or Descension source
-- holds their texts. These are the realm's English as carried by the AscensionES translation addon (HideXs/AscensionES
-- a85da82fab, 2026-08-19, data/Quests.lua, fields pEN and cEN), the source rev_20261108_9969 used for the other Pale
-- Reach quests. Emotes are unknown and left at 0.
DELETE FROM `quest_request_items` WHERE `ID` IN (175186, 175187, 175188);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(175186, 0, 0, '<The dwarf''s ember-like eyes cast a frightened glance in your direction.>', 0),
(175187, 0, 0, 'Are they dead?', 0),
(175188, 0, 0, 'Do you have the ring?', 0);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (175186, 175187, 175188);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(175186, 0, 0, 0, 0, 0, 0, 0, 0, 'You aren''t... <Engrym''s ember-like eyes fix you with a feverish, paranoid gaze.>$B$BYou aren''t one of the Guild.$B$BMountaineer Captain Farignar sent you, then.$B$BThings have gotten complicated around here.', 0),
(175187, 0, 0, 0, 0, 0, 0, 0, 0, 'Individually, the Ashenshade yetis are formidable foes. But when they fight as a pack, they are nigh unbeatable.$B$BThere is more merit than you realize in having ventured into their den and made it out with your life.', 0),
(175188, 0, 0, 0, 0, 0, 0, 0, 0, 'So, you killed him.$B$B<Engrym''s gaze flares up like embers being stirred in a bonfire.>$B$BAnd you have his ring. Good!', 0);

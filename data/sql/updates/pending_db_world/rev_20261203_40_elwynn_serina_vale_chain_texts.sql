-- CoA Elwynn quests in Agent Serina Vale's mineral chain had empty progress and reward texts, so their enders opened
-- empty windows: 254038 'Start Digging' (Agent Serina Vale 996115), 254095 'Arcane Insight' and 254099 'Test the Mix'
-- (Theocritus 313), 254098 'Mixed Reagents' (Dawn Brightstar 958). No capture of the original lines exists (the
-- quest cache does not store them); these texts are newly written to match the quests' descriptions.
DELETE FROM `quest_request_items` WHERE `ID` IN (254095, 254098);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(254095, 0, 0, 'Agent Vale sent you? Then you must have something for me. Let me see it, $N.', 0),
(254098, 0, 0, 'Theocritus sent you with samples? Careful how you carry them, $N. Some of what we mix in here does not forgive spills.', 0);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (254038, 254095, 254098, 254099);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(254038, 0, 0, 0, 0, 0, 0, 0, 0, 'Good, you came alone. Out here no one listens but the Defias, and they are busy digging.$B$BThey have been hauling something out of the Jasperlode Mine. Not gold, not copper. I need to know what it is, $N.', 0),
(254095, 0, 0, 0, 0, 0, 0, 0, 0, 'Curious. I have never seen a mineral quite like this, and I have seen a great many.$B$BIt hums faintly when I hold it near the wards. Before I say more, I want to see how it behaves when mixed with something living.', 0),
(254098, 0, 0, 0, 0, 0, 0, 0, 0, 'Spider legs and a filled vial... Theocritus does like his little experiments.$B$BThere, mixed and settled. It looks like plain water now. Someone will have to taste it, $N, and I am afraid that someone is standing in front of me.', 0),
(254099, 0, 0, 0, 0, 0, 0, 0, 0, 'Nothing at all? No fever, no visions?$B$BThen in small amounts the mineral is harmless. That is good news for you, $N, and strange news for us. The Defias are not risking their necks for something harmless.', 0);

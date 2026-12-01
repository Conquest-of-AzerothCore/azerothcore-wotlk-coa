-- Demolish Tech (41715): the live realm shipped placeholder text; written in Klenku Wirefield's voice
UPDATE `quest_template` SET
    `QuestDescription` = 'Hello there! Don''t mind the mess. Ithizz and I have our hands full keeping this outpost running.$B$BI''ve seen Dark Iron dwarves sneaking around the big dam at the north end of the loch. Sappers, from the look of them, and sappers carry charges. I''d like to know what they''re planning to blow up, and I''d like it even more if it wasn''t the dam.$B$BBring me the Demolition Tech one of those Dark Iron Sappers is carrying. If I can take it apart, I can work out how to stop it.',
    `LogDescription` = 'Bring the Demolition Tech from a Dark Iron Sapper near the Stonewrought Dam to Klenku Wirefield at Dun Algaz.'
WHERE `ID` = 41715;

DELETE FROM `quest_offer_reward` WHERE `ID` = 41715;
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(41715, 0, 0, 0, 0, 0, 0, 0, 0, '<Klenku pries the casing open with a screwdriver and peers inside.>$B$BWould you look at that. They packed enough blasting powder in here to bring down a wall, with a long fuse so whoever lights it can get clear first.$B$BWell, this one won''t be going off. Thanks, $N! I''ll show it to Ithizz before we take it apart properly.', 0);

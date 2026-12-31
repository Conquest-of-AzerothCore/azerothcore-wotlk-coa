-- Vaults of Inquisition and Road to De Other Side: progress and turn-in texts, the realm's English in the AscensionES
-- addon data (Quests.lua, pEN/cEN); its 1660082 turn-in matches the screenshot text of rev_20261123_30
DELETE FROM `quest_offer_reward` WHERE `ID` IN (1660081, 1660083, 1660084, 1660088);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
  `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(1660081, 0, 0, 0, 0, 0, 0, 0, 0, 'Dead? And… you say I am, too?$B$BBut… no. This must be a joke. Another trick devised to torture us.$B$BHow can you say you killed him… if I can still hear his screams and feel his blows?$B$B<The ghost howls until his voice is spent, then wavers in a thread of strength:>$B$BWhy can’t I escape this torment?', 0),
(1660083, 0, 0, 0, 0, 0, 0, 0, 0, 'Ah, da beast be fallen! I can feel it. One less aberration.$B$BYa done commendable work in dis in-between place. I be satisfied, and so be my master.$B$BNow my work begins… clean dis mess and shake out da mat.', 0),
(1660084, 0, 0, 0, 0, 0, 0, 0, 0, 'Da Sinister Three be rememberin’ dis defeat for a long time—dis humiliation.$B$BYa did good, sendin’ da spirits of their brood back to their parents.', 0),
(1660088, 0, 0, 0, 0, 0, 0, 0, 0, 'You’ve... silenced her voice...$B$B<Clara bursts into manic laughter.>$B$BOf course! The real threat is you. It’s you!$B$BGo. I don’t want you near me—out! Take this and stay away from me!', 0);

DELETE FROM `quest_request_items` WHERE `ID` IN (1660081, 1660082, 1660083, 1660084, 1660088);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(1660081, 0, 0, '<An agonized sigh is the only sound to leave the poor ghost’s spectral lips.>', 0),
(1660082, 0, 0, '<An agonized sigh is the only sound to leave the poor ghost’s spectral lips.>', 0),
(1660083, 0, 0, '<The troll keeps his eyes closed as he traces strange glyphs and patterns with long, taloned fingers. He seems absorbed in some dark ritual.>', 0),
(1660084, 0, 0, '<The troll keeps his eyes closed as he traces strange glyphs and patterns with long, taloned fingers. He seems absorbed in some dark ritual.>', 0),
(1660088, 0, 0, '<Clara the Mad covers her ears with both hands. Her eyes, wide and unblinking, fix upon you.>', 0);

-- The Tortured Ghost (162932) in the Vaults takes Judging the Confessor, whose log says to return to him
DELETE FROM `creature_questender` WHERE `id` = 162932 AND `quest` = 1660081;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(162932, 1660081);

-- The heralds stand wider apart, facing him (spots taken in game, floor heights); he waits in the middle of the three.
UPDATE `creature` SET `position_x` = 4546.58, `position_y` = 298.46, `position_z` = 75.15, `orientation` = 4.315
WHERE `guid` = 9781600 AND `id` = 64606;
UPDATE `creature` SET `position_x` = 4481.08, `position_y` = 282.25, `position_z` = 74.93, `orientation` = 0.284
WHERE `guid` = 9781601 AND `id` = 64607;
UPDATE `creature` SET `position_x` = 4572.64, `position_y` = 220.45, `position_z` = 75.57, `orientation` = 2.272
WHERE `guid` = 9781602 AND `id` = 64608;
UPDATE `creature` SET `position_x` = 4533.4, `position_y` = 267.0, `position_z` = 75.2, `orientation` = 3.1416
WHERE `guid` = 9780102 AND `id` = 64605;

-- The rite: each herald calls out, they chant together, and he answers as he steps out of the rift.
DELETE FROM `creature_text` WHERE `CreatureID` IN (64605, 64606, 64607, 64608);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
  `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(64606, 0, 0, 'The Master''s will cannot be denied!', 14, 0, 100, 0, 0, 0, 0, 0, 'Corla - rite'),
(64606, 1, 0, 'Wake, Lord of the Deep! Wake and drink!', 14, 0, 100, 0, 0, 0, 0, 0, 'Corla - chant'),
(64607, 0, 0, 'Your blood will wake him!', 14, 0, 100, 0, 0, 0, 0, 0, 'Azil - rite'),
(64607, 1, 0, 'Wake, Lord of the Deep! Wake and drink!', 14, 0, 100, 0, 0, 0, 0, 0, 'Azil - chant'),
(64608, 0, 0, 'Burn in the shadow of Ny''alotha!', 14, 0, 100, 0, 0, 0, 0, 0, 'Drahga - rite'),
(64608, 1, 0, 'Wake, Lord of the Deep! Wake and drink!', 14, 0, 100, 0, 0, 0, 0, 0, 'Drahga - chant'),
(64605, 0, 0, 'Who tears me from my dream? Then you will dream no more.', 14, 0, 100, 0, 0, 0, 0, 0,
  'Soggoth - steps out');

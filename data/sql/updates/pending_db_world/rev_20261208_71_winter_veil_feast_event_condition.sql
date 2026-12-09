-- The Feast of Winter Veil (7061 Horde, 7063 Alliance) comes from permanent NPCs and is gated only by the seasonal
-- previous quest, whose record lasts until Winter Veil starts again. Offer it only while event 2 runs.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` IN (7061, 7063) AND `ConditionTypeOrReference` = 12;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(19, 0, 7061, 0, 0, 12, 0, 2, 0, 0, 0, 0, 0, '', 'The Feast of Winter Veil (H) - available only during Winter Veil'),
(19, 0, 7063, 0, 0, 12, 0, 2, 0, 0, 0, 0, 0, '', 'The Feast of Winter Veil (A) - available only during Winter Veil');

-- Theren-Dion Sentinels duel like players: a duel flag drops, a 3 s countdown runs, they yield at 1% health,
-- turn friendly and carry Bested Darnassus (64805) for 60 s, which hides the challenge until it fades
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_coa_theren_dion_sentinel'
WHERE `entry` IN (162856, 162870, 162871, 162872, 162873);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (162856, 162870, 162871, 162872, 162873) AND `source_type` = 0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 932010 AND `SourceEntry` = 0
    AND `ConditionTypeOrReference` = 1 AND `ConditionValue1` = 64805;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 932010, 0, 0, 0, 1, 1, 64805, 0, 0, 1, 0, 0, '', 'Option 0 hidden while the Sentinel is Bested Darnassus');

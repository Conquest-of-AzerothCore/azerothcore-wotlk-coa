-- PvP Call Board challenges and the live Proving Grounds arena dailies
INSERT INTO `creature_template`
(`entry`, `name`, `faction`, `unit_class`, `type`) VALUES
(101002, 'PvP Killing Blow Credit', 35, 1, 10),
(101003, 'PvP Class Credit', 35, 1, 10),
(101004, 'PvP Win Streak Credit', 35, 1, 10),
(101005, 'High-Risk Victim Credit', 35, 1, 10),
(101006, 'High-Risk Streak Credit', 35, 1, 10),
(890002, 'Arena Participation Credit (1v1 Rated)', 35, 1, 10),
(890003, 'Arena Participation Credit (2v2 Rated)', 35, 1, 10),
(80417, 'Arena Participation Credit (2v2 Skirmish)', 35, 1, 10),
(80418, 'Arena Participation Credit (3v3 Skirmish)', 35, 1, 10)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `faction` = VALUES(`faction`), `unit_class` = VALUES(`unit_class`), `type` = VALUES(`type`);

INSERT INTO `quest_template`
(`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `RewardHonor`, `Flags`, `RewardItem1`,
`RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardArenaPoints`, `LogTitle`, `LogDescription`, `QuestDescription`,
`QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`) VALUES
(101100, 2, -1, 60, -381, 41, 12000, 32840, 375250, 1500, 975001, 40, 25, 'Battlefield Reaper', 'Land 50 killing blows on enemy players in battlegrounds or arenas.', 'The war is not won by standing at the gates, hero. Take the field in any battleground or arena and cut down the enemy wherever you find them.', 'Return to the Call Board.', 101002, 50, 'Killing Blows'),
(101101, 2, -1, 60, -381, 41, 12000, 4168, 375250, 1500, 975001, 40, 25, 'Know Your Enemy', 'Land killing blows on enemy players of 5 different classes in battlegrounds or arenas.', 'Every foe fights differently. Learn them all. Defeat enemy players of five different classes in battlegrounds or arenas.', 'Return to the Call Board.', 101003, 5, 'Classes Defeated'),
(101102, 2, -1, 60, -381, 41, 12000, 4168, 375250, 1500, 975001, 40, 25, 'Unbroken Banner', 'Win 3 battlegrounds in a row.', 'One victory is luck. Three in a row is a message. Win three battlegrounds without a loss, and do not leave the field before the battle is decided.', 'Return to the Call Board.', 101004, 1, 'Winning Streak'),
(101103, 2, -1, 60, -381, 62, 12000, 4168, 375250, 1500, 975001, 40, 25, 'High-Risk Hunter', 'Land killing blows on 5 different High-Risk players in the open world.', 'Those who walk the High-Risk path wager everything they carry. Hunt five different High-Risk players in the open world and take their wager.', 'Return to the Call Board.', 101005, 5, 'High-Risk Players Defeated'),
(101104, 2, -1, 60, -381, 62, 12000, 32840, 375250, 1500, 975001, 40, 25, 'High-Risk Rampage', 'Land killing blows on 5 different High-Risk players in the open world without dying.', 'Any fool can win a single fight. Defeat five different High-Risk players in the open world without falling once. If you die, the count starts over.', 'Return to the Call Board.', 101006, 1, 'Rampage'),
(865000, 2, -1, 60, -381, 41, 12000, 4168, 375250, 1500, 975001, 40, 25, 'Proving Grounds: 1v1 Rated', 'Participate in 10 1v1 Arena Matches', 'You there! You look like you\'ve got what it takes. Why don\'t you step into the arena and fight to the death.', 'Return to the Call Board.', 890002, 10, 'Arena Participations'),
(865001, 2, -1, 60, -381, 41, 12000, 4168, 375250, 1500, 975001, 40, 25, 'Proving Grounds: 2v2 Rated', 'Participate in 10 2v2 Arena Matches', 'You there! You look like you\'ve got what it takes. Why don\'t you step into the arena and fight to the death.', 'Return to the Call Board.', 890003, 10, 'Arena Participations'),
(865003, 2, -1, 60, -381, 41, 12000, 4168, 375250, 1500, 975001, 40, 25, 'Proving Grounds: 3v3 Skirmish', 'Participate in 10 3v3 Skirmish Arena Matches', 'Not quite ready to step into rated arenas? Want to prune your fighting toolkit before heading into the big-leagues? Skirmish Arenas will allow you to test your grit!  Skirmishes do not incur any rating loss and allow you to test your build in Arenas!', 'Return to the Call Board.', 80418, 10, 'Arena Participations'),
(866001, 2, -1, 60, -381, 41, 12000, 4168, 375250, 1500, 975001, 40, 25, 'Proving Grounds: 2v2 Skirmish', 'Participate in 10 2v2 Skirmish Arena Matches', 'Not quite ready to step into rated arenas? Want to prune your fighting toolkit before heading into the big-leagues? Skirmish Arenas will allow you to test your grit!  Skirmishes do not incur any rating loss and allow you to test your build in Arenas!', 'Return to the Call Board.', 80417, 10, 'Arena Participations')
ON DUPLICATE KEY UPDATE `QuestType` = VALUES(`QuestType`), `QuestLevel` = VALUES(`QuestLevel`),
    `MinLevel` = VALUES(`MinLevel`), `QuestSortID` = VALUES(`QuestSortID`), `QuestInfoID` = VALUES(`QuestInfoID`),
    `RewardHonor` = VALUES(`RewardHonor`), `Flags` = VALUES(`Flags`), `RewardItem1` = VALUES(`RewardItem1`),
    `RewardAmount1` = VALUES(`RewardAmount1`), `RewardItem2` = VALUES(`RewardItem2`),
    `RewardAmount2` = VALUES(`RewardAmount2`), `RewardArenaPoints` = VALUES(`RewardArenaPoints`),
    `LogTitle` = VALUES(`LogTitle`), `LogDescription` = VALUES(`LogDescription`),
    `QuestDescription` = VALUES(`QuestDescription`), `QuestCompletionLog` = VALUES(`QuestCompletionLog`),
    `RequiredNpcOrGo1` = VALUES(`RequiredNpcOrGo1`), `RequiredNpcOrGoCount1` = VALUES(`RequiredNpcOrGoCount1`),
    `ObjectiveText1` = VALUES(`ObjectiveText1`);

DELETE FROM `gameobject_queststarter` WHERE `id` IN (402000, 402001, 412000, 412001, 422000, 1804480)
    AND `quest` IN (101100, 101101, 101102, 101103, 101104, 865000, 865001, 865003, 866001);
INSERT INTO `gameobject_queststarter` (`id`, `quest`)
SELECT `board`.`id`, `challenge`.`quest`
FROM (SELECT 402000 AS `id` UNION ALL SELECT 402001 UNION ALL SELECT 412000 UNION ALL SELECT 412001 UNION ALL SELECT 422000 UNION ALL SELECT 1804480) AS `board`
CROSS JOIN (SELECT 101100 AS `quest` UNION ALL SELECT 101101 UNION ALL SELECT 101102 UNION ALL SELECT 101103 UNION ALL SELECT 101104 UNION ALL SELECT 865000 UNION ALL SELECT 865001 UNION ALL SELECT 865003 UNION ALL SELECT 866001) AS `challenge`;

DELETE FROM `gameobject_questender` WHERE `id` IN (402000, 402001, 412000, 412001, 422000, 1804480)
    AND `quest` IN (101100, 101101, 101102, 101103, 101104, 865000, 865001, 865003, 866001);
INSERT INTO `gameobject_questender` (`id`, `quest`)
SELECT `id`, `quest` FROM `gameobject_queststarter` WHERE `id` IN (402000, 402001, 412000, 412001, 422000, 1804480)
    AND `quest` IN (101100, 101101, 101102, 101103, 101104, 865000, 865001, 865003, 866001);

DELETE FROM `ascension_callboard_quest_points` WHERE `QuestId` IN (101100, 101101, 101102, 101103, 101104, 865000, 865001, 865003, 866001);
INSERT INTO `ascension_callboard_quest_points` (`QuestId`, `Points`) VALUES
(101100, 20), (101101, 20), (101102, 20), (101103, 20), (101104, 20), (865000, 20), (865001, 20), (865003, 20), (866001, 20);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0
    AND `SourceEntry` IN (101103, 101104) AND `SourceId` = 0 AND `ElseGroup` = 0
    AND `ConditionTypeOrReference` = 1 AND `ConditionTarget` = 0
    AND `ConditionValue1` = 1004019 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(19, 0, 101103, 0, 0, 1, 0, 1004019, 0, 0, 0, 0, 0, '', 'High-Risk quest requires the High-Risk ruleset'),
(19, 0, 101104, 0, 0, 1, 0, 1004019, 0, 0, 0, 0, 0, '', 'High-Risk quest requires the High-Risk ruleset');

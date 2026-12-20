-- Westfall. Retire the Waterlogged Trunk for each player once the map is returned.
-- Keep the existing SmartAI lost-idol recovery route until Karnik takes the idol.
START TRANSACTION;

DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 1 AND `SourceEntry` = 96005 AND `SourceId` = 9001105
  AND ((`ElseGroup` = 0 AND `ConditionTypeOrReference` = 8 AND `ConditionValue1` = 17009)
    OR (`ElseGroup` = 1 AND ((`ConditionTypeOrReference` = 6 AND `ConditionValue1` = 469)
                         OR (`ConditionTypeOrReference` = 8 AND `ConditionValue1` = 17010)
                         OR (`ConditionTypeOrReference` = 2 AND `ConditionValue1` = 157017))));

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(30, 1, 96005, 9001105, 0, 8, 0, 17009, 0, 0, 1, 'Waterlogged Trunk - Map not yet turned in'),
(30, 1, 96005, 9001105, 1, 6, 0, 469, 0, 0, 0, 'Waterlogged Trunk - Alliance can recover the idol'),
(30, 1, 96005, 9001105, 1, 8, 0, 17010, 0, 0, 1, 'Waterlogged Trunk - Karnik has not taken the idol'),
(30, 1, 96005, 9001105, 1, 2, 0, 157017, 1, 1, 1, 'Waterlogged Trunk - No idol in bags or bank');

-- Reapply the trunk's own phase to refresh visibility for nearby players immediately.
-- This never changes a player's phase or despawns the shared questgiver.
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (96005);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(96005, 1, 0, 2, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 56, 157017, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Waterlogged Trunk - Recover a missing Carved Murloc Idol'),
(96005, 1, 1, 0, 20, 0, 100, 0, 17009, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Waterlogged Trunk - Refresh visibility after map hand-in'),
(96005, 1, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Waterlogged Trunk - Refresh visibility after replacing idol');

COMMIT;

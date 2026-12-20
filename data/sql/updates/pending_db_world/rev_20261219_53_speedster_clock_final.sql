-- Salt Flat Speedster. Keep the kart summon and track reservation in sync.
START TRANSACTION;
SET @speedster_clock_ok := ( EXISTS (SELECT 1 FROM `spell_dbc` WHERE `ID` = 2172 AND `EffectMiscValue_1` = 610000 AND `EffectMiscValueB_1` = 181 AND `DurationIndex` = 23) AND EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = 611005 AND `source_type` = 0 AND `id` = 3 AND `action_type` = 67 AND `action_param1` = 1 AND `action_param2` = 90000 AND `action_param3` = 90000) );
UPDATE `spell_dbc` SET `DurationIndex` = 948
WHERE `ID` = 2172 AND `DurationIndex` = 23 AND @speedster_clock_ok;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (611005);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(611005, 0, 0, 1, 62, 0, 100, 0, 45569, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Close the ready menu'),
(611005, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 992674, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Reserve the track'),
(611005, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Keep countdown active during the lap'),
(611005, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 1, 105000, 105000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Reserve one car for 105 seconds'),
(611005, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 2172, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Driver summons their car beneath the flag'),
(611005, 0, 5, 6, 59, 0, 100, 0, 1, 0, 0, 0, 0, 0, 28, 992674, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Reopen the track'),
(611005, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Stop the countdown'),
(611005, 0, 7, 0, 62, 0, 100, 0, 45569, 1, 0, 0, 0, 0, 7, 661105, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Salt Flat Speedster - Offer the timed race first');
COMMIT;

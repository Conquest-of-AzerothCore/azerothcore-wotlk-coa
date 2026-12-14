-- Rite of Vision (772): The Plains Vision set off along its path the moment it was summoned and never used its
-- howl. As in TrinityCore 3.3.5 (2017_11_08_26_world_335), it now waits a second, runs to the first point of its
-- path, stops there for 5 seconds and howls, then leads the way.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 2983 AND `id` IN (0, 2))
    OR (`source_type` = 9 AND `entryorguid` IN (298300, 298301));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2983, 0, 0, 0, 54, 0, 100, 512, 0, 0, 0, 0, 0, 0, 80, 298300, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'The Plains Vision - On Just Summoned - Run Script'),
(2983, 0, 2, 0, 40, 0, 100, 512, 1, 2983, 0, 0, 0, 0, 80, 298301, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'The Plains Vision - On Waypoint 1 Reached - Run Script'),
(298300, 9, 0, 0, 0, 0, 100, 512, 1000, 1000, 0, 0, 0, 0, 53, 1, 2983, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'The Plains Vision - On Script - Start Waypoint'),
(298301, 9, 0, 0, 0, 0, 100, 512, 0, 0, 0, 0, 0, 0, 54, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'The Plains Vision - On Script - Pause Waypoint'),
(298301, 9, 1, 0, 0, 0, 100, 512, 1000, 1000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'The Plains Vision - On Script - Talk 1');

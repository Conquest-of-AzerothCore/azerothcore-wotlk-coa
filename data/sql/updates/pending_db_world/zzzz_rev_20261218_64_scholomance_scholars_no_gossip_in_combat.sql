-- Once the Vectus and Marduk Blackpool fight started, the hostile scholars kept their gossip flag, so a right-click
-- opened their gossip window instead of attacking them (#16037). They drop the flag on aggro. Vectus and Marduk stay
-- neutral and regain it on evade; a Scholomance Student keeps the hostile faction its event gave it after an evade,
-- so it regains the flag only when it respawns.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` IN (10475, 10432) AND `id` IN (7, 8))
    OR (`entryorguid` = 10433 AND `id` IN (9, 10)));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10475, 0, 7, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Scholomance Student - On Aggro - Remove Gossip Flag'),
(10432, 0, 7, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vectus - On Aggro - Remove Gossip Flag'),
(10432, 0, 8, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vectus - On Evade - Add Gossip Flag'),
(10433, 0, 9, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marduk Blackpool - On Aggro - Remove Gossip Flag'),
(10433, 0, 10, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marduk Blackpool - On Evade - Add Gossip Flag');

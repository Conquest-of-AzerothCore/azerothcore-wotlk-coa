-- Mother Smolderweb (#16327): Mother's Milk ends with her. It rooted players and nearby allies with Webplosion for up to
-- 60 seconds after her death. Each row clears one aura from every player within 100 yards.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10596 AND `source_type` = 0 AND `id` IN (9003, 9004, 9005, 9006);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10596, 0, 9003, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 2102217, 0, 0, 0, 0, 0, 18, 100, 0, 0, 0, 0, 0, 0, 0, 'Mother Smolderweb - On Death - Remove Mother''s Milk'),
(10596, 0, 9004, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 2102216, 0, 0, 0, 0, 0, 18, 100, 0, 0, 0, 0, 0, 0, 0, 'Mother Smolderweb - On Death - Remove Mother''s Milk (bloodstream)'),
(10596, 0, 9005, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 2102218, 0, 0, 0, 0, 0, 18, 100, 0, 0, 0, 0, 0, 0, 0, 'Mother Smolderweb - On Death - Remove Webplosion'),
(10596, 0, 9006, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 16468, 0, 0, 0, 0, 0, 18, 100, 0, 0, 0, 0, 0, 0, 0, 'Mother Smolderweb - On Death - Remove Mother''s Milk (Normal)');

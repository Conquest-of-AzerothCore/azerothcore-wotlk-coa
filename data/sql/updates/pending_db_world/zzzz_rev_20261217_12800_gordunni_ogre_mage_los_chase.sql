-- #12800: Gordunni Ogre Mage (5237) disables its combat movement on reset and casts Lightning Bolt (9532). When a wall
-- blocks its line of sight to a victim 15-35 yd away the bolt fails and nothing re-enables movement, so it stands
-- still. SMARTCAST_ENABLE_COMBAT_MOVE_ON_LOS (512) on both Lightning Bolt casts (ids 1 and 3) lets it close in when
-- the cast fails on line of sight. The other rows are unchanged.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 5237 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5237, 0, 0, 0, 25, 0, 100, 512, 0, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - On Reset - Disable Combat Movement'),
(5237, 0, 1, 2, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 9532, 512, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - On Aggro - Cast \'Lightning Bolt\''),
(5237, 0, 2, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 23, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - On Aggro - Increment Phase'),
(5237, 0, 3, 0, 9, 1, 100, 0, 0, 0, 2400, 3800, 0, 40, 11, 9532, 512, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Within 0-40 Range - Cast \'Lightning Bolt\' (Phase 1)'),
(5237, 0, 4, 5, 3, 1, 100, 512, 0, 15, 100, 100, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Between 0-15% Mana - Enable Combat Movement (Phase 1)'),
(5237, 0, 5, 0, 61, 1, 100, 513, 0, 0, 0, 0, 0, 0, 23, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Between 0-15% Mana - Increment Phase (Phase 1) (No Repeat)'),
(5237, 0, 6, 0, 9, 1, 100, 512, 0, 0, 1200, 1200, 35, 80, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Within 35-80 Range - Enable Combat Movement (Phase 1)'),
(5237, 0, 7, 0, 9, 1, 100, 512, 0, 0, 1200, 1200, 5, 15, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Within 5-15 Range - Disable Combat Movement (Phase 1)'),
(5237, 0, 8, 0, 9, 1, 100, 512, 0, 0, 1200, 1200, 0, 5, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Within 0-5 Range - Enable Combat Movement (Phase 1)'),
(5237, 0, 9, 0, 3, 2, 100, 512, 30, 100, 100, 100, 0, 0, 23, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Between 30-100% Mana - Decrement Phase'),
(5237, 0, 10, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 0, 11, 6742, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gordunni Ogre Mage - Between 0-30% Health - Cast \'Bloodlust\' (No Repeat)');

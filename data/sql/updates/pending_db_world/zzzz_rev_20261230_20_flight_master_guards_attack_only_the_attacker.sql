-- Flight masters summon two guards when a player attacks them: Enraged Gryphon (9526), Enraged Wyvern (9297),
-- Enraged Felbat (9521) or Enraged Hippogryph (9527). The gryphon and the wyvern lacked the civilian flag (0x2) that
-- the other two and the Light's Hope Chapel flight masters carry, so they attacked every hostile player in aggro
-- range, also players without PvP enabled who only stood near the fight.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (9297, 9526);

-- The summon rows never told the guards to attack (attackInvoker 0), so civilian guards stood idle until someone hit
-- them. attackInvoker 2 sends each guard at the unit that attacked the flight master.
UPDATE `smart_scripts` SET `action_param4` = 2
WHERE `source_type` = 0 AND `event_type` IN (4, 61) AND `action_type` = 12
    AND `action_param1` IN (9297, 9521, 9526, 9527) AND `action_param4` = 0;

-- Greer Orehammer summoned his two gryphons from an action list, which looks up its target again at every step, so
-- another player using his gossip in between could become the target. He now summons them like the other flight
-- masters, directly from the aggro event. The action list has no other user.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2385900 AND `source_type` = 9;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 23859 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
`event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
`action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
`action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`,
`target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23859, 0, 0, 5, 4, 0, 100, 512, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Greer Orehammer - On Aggro - Say Line 0'),
(23859, 0, 1, 2, 62, 0, 100, 512, 9546, 1, 0, 0, 0, 0, 56, 33634, 10, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Greer Orehammer - On Gossip Select - give player 10 Orehammer\'s Precision Bombs'),
(23859, 0, 2, 4, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 52, 745, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Greer Orehammer - On Gossip Select - Activate Taxi'),
(23859, 0, 3, 4, 62, 0, 100, 0, 9546, 2, 0, 0, 0, 0, 11, 48862, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Greer Orehammer - On Gossip Select - Cast Spell'),
(23859, 0, 4, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Greer Orehammer - Linked - Close Gossip'),
(23859, 0, 5, 6, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 12, 9526, 4, 30000, 2, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Greer Orehammer - On Aggro - Summon Creature \'Enraged Gryphon\''),
(23859, 0, 6, 0, 61, 0, 100, 512, 0, 0, 0, 0, 0, 0, 12, 9526, 4, 30000, 2, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Greer Orehammer - On Aggro - Summon Creature \'Enraged Gryphon\'');

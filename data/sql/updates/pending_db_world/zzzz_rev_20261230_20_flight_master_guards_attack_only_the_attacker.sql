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

-- Greer Orehammer summons his two gryphons from an action list whose target is the attacker; attackInvoker 1 sends them
-- at that target.
UPDATE `smart_scripts` SET `action_param4` = 1
WHERE `entryorguid` = 2385900 AND `source_type` = 9 AND `action_type` = 12 AND `action_param1` = 9526
    AND `target_type` = 7 AND `action_param4` = 0;

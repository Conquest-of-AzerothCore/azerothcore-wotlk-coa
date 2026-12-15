-- Grumpus (499455) cast Knock Away (10101) with SMART_ACTION_CAST. Its 10 yard range counts as ranged there, so
-- when his own Frost Nova held the victim rooted in melee range he backed away about 13 yards and kept that chase
-- distance for the rest of the fight, without a melee swing. SMART_ACTION_CROSS_CAST with himself as the caster
-- casts the same spell on the same victim and timers without that repositioning.
UPDATE `smart_scripts` SET `action_type` = 86, `action_param3` = 1
WHERE `entryorguid` = 499455 AND `source_type` = 0 AND `id` = 1 AND `action_param1` = 10101;

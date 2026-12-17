-- Marduk Blackpool backed away from a rooted target in melee range to cast Shadow Bolt Volley and kept that distance
-- for the rest of the fight (#14384). SMART_ACTION_CROSS_CAST with himself as the caster does not reposition him.
UPDATE `smart_scripts` SET `action_type` = 86, `action_param3` = 1
WHERE `entryorguid` = 10433 AND `source_type` = 0 AND `id` = 9000 AND `action_param1` = 2100054;

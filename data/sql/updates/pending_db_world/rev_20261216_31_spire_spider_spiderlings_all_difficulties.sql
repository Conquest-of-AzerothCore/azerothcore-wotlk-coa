-- Spire Spiders summoned their Spiderlings on death on Normal only (#14740).
UPDATE `smart_scripts` SET `event_flags` = 512
WHERE `entryorguid` = 10374 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 6 AND `action_param1` = 16103;

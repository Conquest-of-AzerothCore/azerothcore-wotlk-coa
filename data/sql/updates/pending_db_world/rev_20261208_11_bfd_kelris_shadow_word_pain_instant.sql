-- Blackfathom Deeps: every cast of Twilight Lord Kelris (4832) had a cast time, so a group interrupted all of them and
-- the fight became tank and spank. His Ascension kit row for Shadow Word: Pain (2102724) casts it triggered now: no
-- cast bar, no interrupt, the DoT still lands every 10 s. Mind Blast and Sleep keep their casts.
UPDATE `smart_scripts` SET `action_param2` = 2,
    `comment` = 'Twilight Lord Kelris - Ascension kit - In Combat (first 6-8 s, then every 10-10 s) - Cast ''Shadow Word: Pain'' (triggered, no cast time)'
WHERE `entryorguid` = 4832 AND `source_type` = 0 AND `id` = 9010 AND `action_type` = 11 AND `action_param1` = 2102724;

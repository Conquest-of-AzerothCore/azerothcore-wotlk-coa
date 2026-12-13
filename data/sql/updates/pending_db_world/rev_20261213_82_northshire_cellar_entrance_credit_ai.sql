-- Northshire cellar entrance credit marker (161714, #15351): the rev_20260930_99 template upsert blanked its
-- AIName, so its 12-yard line-of-sight credit (smart_scripts 161714/0/0) never ran.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 161714 AND `AIName` = '';

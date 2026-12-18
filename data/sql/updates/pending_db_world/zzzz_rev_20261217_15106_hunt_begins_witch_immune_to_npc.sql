-- The Hunt Begins: the summoned Witch fights only her summoner, not the Anvilmar guards (#15106)
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 512 WHERE `entry` = 299333 AND `unit_flags` = 0;

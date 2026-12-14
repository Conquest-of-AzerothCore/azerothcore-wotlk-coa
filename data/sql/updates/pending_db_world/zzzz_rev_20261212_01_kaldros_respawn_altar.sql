UPDATE `creature` SET `spawntimesecs` = 600 WHERE `guid` = 9780920 AND `id` = 978080;
UPDATE `gameobject_template` SET `size` = 1.5 WHERE `entry` IN (978080, 978082);

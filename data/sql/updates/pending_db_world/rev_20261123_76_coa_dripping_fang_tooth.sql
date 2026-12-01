-- Dripping Fang (1345040): a fang (the shark tooth model) instead of a hanging necklace, laid flat on the Shadowthread
-- Cave floor's 18 degree slope. No live object was captured; on CoA beta the item dropped from Webwood Spiders
-- (y-vVgqrsw4M 00:20:32).
UPDATE `gameobject_template` SET `displayId` = 1020417, `size` = 0.7 WHERE `entry` = 1345040;
UPDATE `gameobject` SET `position_z` = 1340.701, `rotation0` = 0.074938, `rotation1` = -0.143556,
    `rotation2` = -0.819296, `rotation3` = 0.550028
WHERE `guid` = 6941651 AND `id` = 1345040;

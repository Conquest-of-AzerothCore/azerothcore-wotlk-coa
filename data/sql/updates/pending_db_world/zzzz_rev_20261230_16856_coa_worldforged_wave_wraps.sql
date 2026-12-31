-- #16856: Worldforged Shallow Grave (515830, holds Wave Wraps) stood on a steep slope in Tanaris at (-7853, -4910,
-- 30.252) and hung in the air on one side. It now lies in the sand beside the rocks below, with its whole edge
-- covered, 0.5 yd from the position recorded for it (AscensionDB archive, world-object record 515830, snapshot
-- 2026-12-17).
UPDATE `gameobject` SET `position_x` = -7842.4203, `position_y` = -4929.5964, `position_z` = 11.4109,
    `orientation` = 1.7701, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.773947,
    `rotation3` = 0.63325
WHERE `guid` = 6942414 AND `id` = 515830 AND `map` = 1;

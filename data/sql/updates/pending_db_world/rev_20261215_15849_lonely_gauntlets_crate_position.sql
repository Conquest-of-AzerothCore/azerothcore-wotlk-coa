-- Worldforged Night Elf Crate (object 518566, guid 6941919, holds Lonely Gauntlets), the barrow den under Starfall
-- Village, Winterspring (#15849): the realm-map pass put the crate at (7099.400, -3817.700), and
-- 2026_09_23_06_worldforged_recorded_heights then gave it the height the client recorded for it (735.169) at a
-- sighting 2.2 yd away. The den floor at the map spot is lower (Grum Redbeard stands 2.4 yd away at 734.583, the
-- reporter 1.8 yd away at 734.232), so the crate floats in front of Grum. Restore the XY of that sighting,
-- first-pass row 6900706 (2026_09_16_00), where the recorded height belongs.
UPDATE `gameobject` SET `position_x` = 7097.170, `position_y` = -3817.950, `position_z` = 735.169
WHERE `guid` = 6941919 AND `id` = 518566 AND `map` = 1
    AND `position_x` BETWEEN 7099.35 AND 7099.45
    AND `position_y` BETWEEN -3817.75 AND -3817.65
    AND `position_z` BETWEEN 735.16 AND 735.18;

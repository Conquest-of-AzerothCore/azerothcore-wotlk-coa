-- #13810: Black Lotus spawn guid 201040 (entry 176589, pool 20048) stands at z 81.65, 1.27 yd under the floor of the
-- Darrowshire chapel that the client's patch-WB1 builds over it. Remove it as #14803 removed guid 201055; pool 20048
-- keeps its other members.
DELETE FROM `pool_gameobject` WHERE `guid` = 201040 AND `pool_entry` = 20048;
DELETE FROM `gameobject` WHERE `guid` = 201040 AND `id` = 176589;

-- Hemet Nesingwary Jr. (532) and Barnil Stonepot (531) move to their spots in the rebuilt Nesingwary's Camp
-- (patch-WB1.MPQ): the client's QuestSuperTrack turn-in points (patch-M.MPQ) SuperTrack 695 (quests 194-197, 208,
-- 583, 5762, 5763) and 1260 (quests 338-342). Orientations are kept.
UPDATE `creature` SET `position_x` = -11646.30, `position_y` = -44.67, `position_z` = 11.02
WHERE `guid` = 532 AND `id` = 715 AND `position_x` BETWEEN -11629.1 AND -11628.1 AND `position_y` BETWEEN -55.1 AND -54.0;
UPDATE `creature` SET `position_x` = -11637.20, `position_y` = -67.17, `position_z` = 11.26
WHERE `guid` = 531 AND `id` = 716 AND `position_x` BETWEEN -11617.2 AND -11616.2 AND `position_y` BETWEEN -55.4 AND -54.3;

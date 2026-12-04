-- The client patch (patch-WB1.MPQ, ADT Azeroth_41_27 and Azeroth_42_27) rebuilt Light's Hope Chapel. Duke Nicholas
-- Zverenhoff and Dispatch Commander Metz move to their client quest turn-in points (SuperTrack 1686 and 1962,
-- QuestSuperTrack.dbc in patch-M.MPQ): the Duke inside the new two-story house, Metz out of the new blacksmith. The
-- Loded Ring pickup lay 2.575 yd under that house's floor; it rises to the floor (server vmap, group 727).
UPDATE `creature` SET `position_x` = 2240.39, `position_y` = -5333.97, `position_z` = 87.13
  WHERE `guid` = 54754 AND `id` = 11039;
UPDATE `creature` SET `position_x` = 2319.09, `position_y` = -5306.53, `position_z` = 82.0
  WHERE `guid` = 54768 AND `id` = 16212;
UPDATE `gameobject` SET `position_z` = 87.285 WHERE `guid` = 6975012 AND `id` = 1345087;

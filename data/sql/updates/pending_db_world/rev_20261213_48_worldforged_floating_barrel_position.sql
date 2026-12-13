-- Worldforged Floating Barrel (Kul Tiras Handwraps) (object 90594, guid 6941896), Durotar (#14096): 2026_09_23_05
-- moved it 15.1 yd from the water onto the beach and kept its water height, under the sand. Restore the first-pass
-- realm-dump spot in the water (6901000).
UPDATE `gameobject` SET `position_x` = -1657.370, `position_y` = -5306.610
WHERE `guid` = 6941896 AND `id` = 90594 AND `map` = 1
  AND `position_x` BETWEEN -1647.650 AND -1647.550
  AND `position_y` BETWEEN -5295.050 AND -5294.950
  AND `position_z` BETWEEN -0.269 AND -0.259;

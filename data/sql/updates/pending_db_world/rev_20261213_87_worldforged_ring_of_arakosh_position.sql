-- Worldforged Ring of Arakosh (1345114, guid 6942089), Desolace (#15329): 2026_09_23_05 put it on the cliff top.
-- Restore the realm's Hidden Stash spot at the foot of the cliff (first pass 6900100, 4 catalogue sightings).
UPDATE `gameobject` SET `position_x` = -705.863, `position_y` = 577.941, `position_z` = 153.199
WHERE `guid` = 6942089 AND `id` = 1345114 AND `map` = 1
  AND `position_x` BETWEEN -717.3 AND -716.3 AND `position_y` BETWEEN 591.5 AND 592.5
  AND ABS(`position_z` - 222.529) < 0.01;

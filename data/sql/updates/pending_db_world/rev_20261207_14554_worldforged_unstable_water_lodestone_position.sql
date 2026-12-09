-- Worldforged Unstable Water Lodestone (object 95735, guid 6940356), The Savage Coast (#14554): 2026_09_23_05
-- moved it 8.7 yd off the sunken anchor onto a realm-map marker over the sea and 2026_09_23_06 gave it the
-- anchor height, so it floated in midair. Restore the first-pass observed spot inside the anchor chain.
UPDATE `gameobject` SET `position_x` = -12227.520, `position_y` = 824.097, `position_z` = 5.430
WHERE `guid` = 6940356 AND `id` = 95735 AND `map` = 0
  AND `position_x` BETWEEN -12231.55 AND -12231.45
  AND `position_y` BETWEEN 816.35 AND 816.45
  AND `position_z` BETWEEN 5.42 AND 5.44;

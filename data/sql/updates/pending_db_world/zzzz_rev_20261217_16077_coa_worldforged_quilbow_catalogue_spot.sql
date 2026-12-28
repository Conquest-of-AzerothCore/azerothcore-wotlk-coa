-- Quilbow pickup off the crate and back to its first-pass and AscensionDB catalogue spot (6 sightings) (#16077)
UPDATE `gameobject`
SET `position_x` = 93.508, `position_y` = -4548.590, `position_z` = 57.451
WHERE `guid` = 6942054 AND `id` = 95625 AND `map` = 1
  AND `position_x` BETWEEN 88.5 AND 89.5 AND `position_y` BETWEEN -4544.6 AND -4543.6
  AND `position_z` BETWEEN 59.365 AND 59.385;

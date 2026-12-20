-- The Lone Hunter, under the bridge. Fit both pickups to the slope on opposite sides of the hunter.
START TRANSACTION;

-- Jungle Defender
UPDATE `gameobject`
SET `position_x` = -11764.8, `position_y` = -142.56, `position_z` = 3.590398,
    `orientation` = 3.92,
    `rotation0` = -0.292107047, `rotation1` = 0.645489987, `rotation2` = 0.662149381, `rotation3` = -0.244078569
WHERE `guid` = 6940672 AND `id` = 254353 AND `map` = 0
  AND ABS(`position_x` + 11764.4) < 0.001 AND ABS(`position_y` + 143.8) < 0.001
  AND ABS(`position_z` - 4.366) < 0.001;

-- Crumpled Note
UPDATE `gameobject`
SET `position_x` = -11762.9, `position_y` = -143.44, `position_z` = 3.699963,
    `orientation` = 5.99,
    `rotation0` = 0.00104554, `rotation1` = 0.063217407, `rotation2` = 0.145266354, `rotation3` = -0.987370322
WHERE `guid` = 12823002 AND `id` = 254691 AND `map` = 0
  AND ABS(`position_x` + 11762.5) < 0.001 AND ABS(`position_y` + 142.718) < 0.001
  AND ABS(`position_z` - 3.784) < 0.001;

-- Fallen Hunter
UPDATE `creature`
SET `position_x` = -11763.7, `position_y` = -141.82, `position_z` = 3.674
WHERE `guid` = 12823008 AND `id` = 1842302 AND `map` = 0
  AND ABS(`position_x` + 11762.84) < 0.001 AND ABS(`position_y` + 141.91) < 0.001
  AND ABS(`position_z` - 3.688) < 0.001;

COMMIT;

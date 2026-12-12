-- Aldia Crayon 162802: the Gilneas noble coat's textures are DXT-compressed and the client draws them solid green
-- on a composited body. Black worgen robe, belt and gloves with the noble boots use palettized textures.
UPDATE `creature_display_preset`
SET `item_body` = 0, `item_chest` = 54839, `item_waist` = 54820, `item_legs` = 0, `item_feet` = 54689,
    `item_hands` = 54823
WHERE `entry` = 162802 AND `display_id` = 49;

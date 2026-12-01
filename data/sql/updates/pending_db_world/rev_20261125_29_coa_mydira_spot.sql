-- Mydira (50248): own spot on the druid tower's ground floor (north-west wall, clear of the doorway and Danlyia's
-- table), facing into the room, so she no longer crowds Laurna Morninglight at the basin
UPDATE `creature` SET `position_x` = 9945.5, `position_y` = 899.5, `position_z` = 1316.62, `orientation` = 5.683
WHERE `guid` = 9007722 AND `id` = 50248;

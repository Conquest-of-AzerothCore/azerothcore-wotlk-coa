-- Novice Esdareth (256391) spot and Priestess Elirynn (255173) robe set in game with World Edit
UPDATE `creature` SET `position_x` = 6417.86, `position_y` = 466.063, `position_z` = 9.403, `orientation` = 3.1785 WHERE `guid` = 12140138 AND `id` = 256391;

UPDATE `creature_display_preset` SET `item_chest` = 20758 WHERE `entry` = 255173 AND `display_id` = 56;

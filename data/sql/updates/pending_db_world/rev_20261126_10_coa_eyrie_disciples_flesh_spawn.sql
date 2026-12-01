-- The Eyrie: remove the two Carrion Disciples added at the Gilgaen camp (rev_20261125_11) and move a Rotting Flesh
-- Spawn, set in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` IN (9007720, 9007721);
DELETE FROM `creature` WHERE `guid` IN (9007720, 9007721) AND `id` = 161788;

UPDATE `creature` SET `position_x` = 10628.319, `position_y` = 431.492, `position_z` = 1389.588, `orientation` = 0.5576 WHERE `guid` = 9007085 AND `id` = 161832;

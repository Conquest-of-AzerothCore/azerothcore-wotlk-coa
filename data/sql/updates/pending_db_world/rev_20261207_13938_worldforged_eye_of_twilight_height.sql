-- Worldforged Eye of Twilight (object 158333, guid 6940452), Searing Gorge (#13938): rev_20261028_01 put the object
-- at terrain height, but the 8bl_cultist_eye01 model is centred on its origin (display box z -0.713 .. 0.715), so its
-- lower half sank into the hilltop. Lift it by the half-height above the highest terrain under its footprint
-- (287.185), keeping it within reach as #7704 requires.
UPDATE `gameobject` SET `position_z` = 287.900
WHERE `guid` = 6940452 AND `id` = 158333 AND `map` = 0
  AND `position_z` BETWEEN 287.09 AND 287.10;

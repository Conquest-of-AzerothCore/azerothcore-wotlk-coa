-- #16252: Worldforged Well Kept Hatchet (95946, holds Ray's Farmhand, level 20) stood in Plaguewood as well as in
-- Hillsbrad Fields. Remove the Plaguewood copy.
DELETE FROM `gameobject` WHERE `guid` = 6960024 AND `id` = 95946 AND `map` = 0;

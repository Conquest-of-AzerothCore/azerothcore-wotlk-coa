-- #14797: remove the level 60 Worldforged String of Ears (1345143, holds item 1388738) from Ratchet. The level 7
-- pickup 6942256 on the Echo Isles (item 450788) stays.
DELETE FROM `gameobject` WHERE `guid` = 6975031 AND `id` = 1345143 AND `map` = 1;

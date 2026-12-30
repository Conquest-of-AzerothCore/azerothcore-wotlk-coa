-- #16861: Worldforged Prancefin (735924, holds Prancefin Ring) stood twice in Un'Goro Crater. Remove spawn 6942039 at
-- (-8006.9, -1364.2, -273.17). Spawn 6942038 stays.
DELETE FROM `gameobject` WHERE `guid` = 6942039 AND `id` = 735924 AND `map` = 1;

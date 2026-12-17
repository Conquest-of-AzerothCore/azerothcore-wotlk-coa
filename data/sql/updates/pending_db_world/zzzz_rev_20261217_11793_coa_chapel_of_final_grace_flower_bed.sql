-- #11793: Chapel of Final Grace, Tirisfal. The pink flower clump (guid 7916275, entry 97490, display 1009366) placed on
-- the grave frame by rev_20260926_12 is a 21 x 24 yd flower bed model, so flowers grow out of the whole nave floor.
DELETE FROM `gameobject` WHERE `guid` = 7916275 AND `id` = 97490;
